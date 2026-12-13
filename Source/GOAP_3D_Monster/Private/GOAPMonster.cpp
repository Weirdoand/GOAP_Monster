#include "GOAPMonster.h"

#include "GOAP_AttackAction.h"
#include "GOAP_FirstAttackAction.h"
#include "GOAP_HealAction.h"
#include "GOAP_PickUpWeaponAction.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"


AGOAPMonster::AGOAPMonster()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ActionStateMachine = new StateMachine<EMONSTER_STATES, AGOAPMonster>(this, STATE_NOTHING);
	ActionStateMachine->RegisterState(STATE_IDLE, &AGOAPMonster::OnIdleEnter, &AGOAPMonster::OnIdleTick, &AGOAPMonster::OnIdleExit);
	ActionStateMachine->RegisterState(STATE_MOVE, &AGOAPMonster::OnMoveEnter, &AGOAPMonster::OnMoveTick, &AGOAPMonster::OnMoveExit);
	ActionStateMachine->RegisterState(STATE_ACTION, &AGOAPMonster::OnActionEnter, &AGOAPMonster::OnActionTick, &AGOAPMonster::OnActionExit);
	
	// 开局切换到Idle状态
	ActionStateMachine->ChangeState(STATE_IDLE);
	SelfHealthComponent = nullptr;
}

AGOAPMonster::~AGOAPMonster()
{
	if (ActionStateMachine != nullptr)
	{
		delete ActionStateMachine;
		ActionStateMachine = nullptr;
	}
}

void AGOAPMonster::BeginPlay()
{
	Super::BeginPlay();
	
	MonsterAIController = Cast<AAIController>(GetController());
	
	InAttackRange = 150.0f;
	TargetActor = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	
	if (!bActionAdded)
	{
		AddActions();
		bActionAdded = true;
	}
	
	SelfHealthComponent = FindComponentByClass<UHealthComponent>();
}

void AGOAPMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	ActionStateMachine->Tick(DeltaTime);
}

TArray<TTuple<STATE_KEY, int, char>> AGOAPMonster::PickGoal()
{
	TArray<TTuple<STATE_KEY, int, char>> Goals;
	
	// 如果血量少, 优先回血
	if (IsSelfLowHealth())
	{
		Goals.Add(MakeTuple(STATE_KEY::HealthLow, 0, '='));
		return Goals;
	}
	
	// Goals.Add(MakeTuple(STATE_KEY::IsTargetInAttackRange, 1, '='));
	Goals.Add(MakeTuple(STATE_KEY::IsTargetDead, 1, '='));
	return Goals;
}

TMap<STATE_KEY, int> AGOAPMonster::GetWorldState()
{
	TMap<STATE_KEY, int> WorldState;
	
	int hasTarget = TargetActor != nullptr;
	WorldState.Add(STATE_KEY::HasTarget, hasTarget);
	
	int inAttackRange = hasTarget ? FVector::Dist2D(GetActorLocation(), TargetActor->GetActorLocation()) <= InAttackRange : 0;
	WorldState.Add(STATE_KEY::IsTargetInAttackRange, inAttackRange);
	
	int isDead = IsTargetDead();
	WorldState.Add(STATE_KEY::IsTargetDead, isDead);
	
	WorldState.Add(STATE_KEY::IsHungry, 0);
	
	bool isHealthLow = IsSelfLowHealth();
	WorldState.Add(STATE_KEY::HealthLow, isHealthLow);
	
	WorldState.Add(STATE_KEY::HasWeapon, bHasWeapon);
	
	return WorldState;
}

void AGOAPMonster::DoMoveActor(GOAPAction* CurrentAction)
{
	if (!CurrentAction || !MonsterAIController || !CurrentAction->Target)
		return;
	
	float TargetRadius = 0.0f;
	if (CurrentAction->Target->IsA<APawn>())
	{
		float DummyHalfHeight = 0.0f;
		CurrentAction->Target->GetSimpleCollisionCylinder(TargetRadius, DummyHalfHeight);
	}

	// MoveToActor 即使传 false 也会默认加上 Pawn 目标的碰撞半径，这里提前扣除目标半径和缓冲
	float AcceptanceRadius = FMath::Max(0.0f, CurrentAction->RequiredRange() - TargetRadius - 15.0f);
	MonsterAIController->MoveToActor(CurrentAction->Target, AcceptanceRadius, false);
}

void AGOAPMonster::OnMoveEnter()
{
	if (PlannedActions.IsEmpty())
	{
		ResetClear();
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction && CurrentAction->RequiresInRange())
	{
		CurrentAction->SetTarget(this);
		
		if (CurrentAction->Target == nullptr)
		{
			ResetClear();
			return;
		}
		
		if (MonsterAIController != nullptr)
		{
			DoMoveActor(CurrentAction);
		}
	}
}

void AGOAPMonster::ResetClear()
{
	PlannedActions.Empty();
	CurrentPlanGoals.Empty();
	ActionStateMachine->ChangeState(EMONSTER_STATES::STATE_IDLE);
}

void AGOAPMonster::OnMoveTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty() || 
		(IsTargetDead() && !IsSelfLowHealth()) || 
		IsSelfDead() || 
		CheckAndHandleInterrupt())
	{
		ResetClear();
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction->Target)
	{
		if (CheckTargetInRange(CurrentAction))
		{
			CurrentAction->bInRange = true;
			ActionStateMachine->ChangeState(STATE_ACTION);
		}
		else if (MonsterAIController && 
			MonsterAIController->GetMoveStatus() == EPathFollowingStatus::Idle)
		{
			DoMoveActor(CurrentAction);
		}
	}
	else
	{
		ResetClear();
	}
}

void AGOAPMonster::OnMoveExit()
{
	if (MonsterAIController) 
		MonsterAIController->StopMovement();
}

void AGOAPMonster::OnActionEnter()
{
}

bool AGOAPMonster::CheckTargetInRange(GOAPAction* CurrentAction)
{
	if (CurrentAction->Target)
	{
		float Dist = FVector::Dist2D(GetActorLocation(), CurrentAction->Target->GetActorLocation());
		if (Dist > CurrentAction->RequiredRange())
		{
			return false;
		}
	}
	
	return true;
}

void AGOAPMonster::OnActionTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty() || 
		(IsTargetDead() && !IsSelfLowHealth()) || 
		IsSelfDead() || 
		CheckAndHandleInterrupt())
	{
		ResetClear();
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction->IsActionDone())
	{
		PlannedActions.Dequeue(CurrentAction);
	}
	
	if (!PlannedActions.IsEmpty())
	{
		CurrentAction = *PlannedActions.Peek();
		
		// 判断目标是否逃出攻击范围, 逃出的话则切换Move追击
		if (!CheckTargetInRange(CurrentAction))
		{
			CurrentAction->bInRange = false;
		}
		
		// 是否需要靠近
		bool bInRange = CurrentAction->RequiresInRange() ? CurrentAction->bInRange : true;
		if (bInRange)
		{
			bool bSuccess = CurrentAction->Tick(this, DeltaTime);
			if (!bSuccess)
			{
				ResetClear();
			}
		}
		else
		{
			ActionStateMachine->ChangeState(STATE_MOVE);
		}
	}
	else
	{
		ResetClear();
	}
}

void AGOAPMonster::OnActionExit()
{
}

void AGOAPMonster::OnIdleEnter()
{
}

void AGOAPMonster::OnIdleTick(float DeltaTime)
{
	// 给 Target Actor 赋值(测试时可以在 BeginPlay 里 FindActor 拿玩家)
	if (!TargetActor || 
		(IsTargetDead() && !IsSelfLowHealth()) || 
		IsSelfDead())
	{
		ResetClear();
		return;
	}
	
	if (PlannedActions.IsEmpty())
	{
		bool bSuccess = GOAPPlanner::Plan(this, false);
		if (!bSuccess)
			return;
		
		CurrentPlanGoals = PickGoal();
	}
	
	if (!PlannedActions.IsEmpty())
	{
		ActionStateMachine->ChangeState(EMONSTER_STATES::STATE_ACTION);
	}
}

void AGOAPMonster::OnIdleExit()
{
}

void AGOAPMonster::AddActions()
{
	//AvailableActions.Add(new GOAP_MoveToTargetAction());
	AvailableActions.Add(new GOAP_AttackAction());
	AvailableActions.Add(new GOAP_PickUpWeaponAction());
	AvailableActions.Add(new GOAP_FirstAttackAction());
	AvailableActions.Add(new GOAP_HealAction());
}

bool AGOAPMonster::IsTargetDead() const
{
	if (!TargetActor)
		return true;
	
	const UHealthComponent* TargetHealth = TargetActor->FindComponentByClass<UHealthComponent>();
	// 找不到组件或血量归零表示死亡
	return !TargetHealth || TargetHealth->IsDead();
}

bool AGOAPMonster::CheckAndHandleInterrupt()
{
	TArray<TTuple<STATE_KEY, int, char>> DesiredGoals = PickGoal();
	
	if (DesiredGoals.Num() != CurrentPlanGoals.Num())
		return true;
	
	int size = DesiredGoals.Num();
	for (int i = 0; i < size; i++)
	{
		if (DesiredGoals[i] != CurrentPlanGoals[i])
			return true;
	}
	
	return false;
}

bool AGOAPMonster::IsSelfLowHealth() const
{
	if (!SelfHealthComponent)
		return false;
	
	return SelfHealthComponent->IsHealthLow();
}

bool AGOAPMonster::IsSelfDead() const
{
	if (!SelfHealthComponent)
		return true;
	
	return SelfHealthComponent->IsDead();
}



