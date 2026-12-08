#include "GOAPMonster.h"

#include "GOAP_AttackAction.h"
#include "GOAP_FirstAttackAction.h"
#include "GOAP_MoveToTargetAction.h"
#include "GOAP_PickUpWeaponAction.h"
#include "Kismet/GameplayStatics.h"


AGOAPMonster::AGOAPMonster()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ActionStateMachine = new StateMachine<EMONSTER_STATES, AGOAPMonster>(this, STATE_NOTHING);
	ActionStateMachine->RegisterState(STATE_IDLE, &AGOAPMonster::OnIdleEnter, &AGOAPMonster::OnIdleTick, &AGOAPMonster::OnIdleExit);
	ActionStateMachine->RegisterState(STATE_MOVE, &AGOAPMonster::OnMoveEnter, &AGOAPMonster::OnMoveTick, &AGOAPMonster::OnMoveExit);
	ActionStateMachine->RegisterState(STATE_ACTION, &AGOAPMonster::OnActionEnter, &AGOAPMonster::OnActionTick, &AGOAPMonster::OnActionExit);
	
	// 开局切换到Idle状态
	ActionStateMachine->ChangeState(STATE_IDLE);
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
}

void AGOAPMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	ActionStateMachine->Tick(DeltaTime);
}

TArray<TTuple<STATE_KEY, int, char>> AGOAPMonster::PickGoal()
{
	TArray<TTuple<STATE_KEY, int, char>> Goals;
	// Goals.Add(MakeTuple(STATE_KEY::IsTargetInAttackRange, 1, '='));
	Goals.Add(MakeTuple(STATE_KEY::IsTargetDead, 1, '='));
	return Goals;
}

TMap<STATE_KEY, int> AGOAPMonster::GetWorldState()
{
	TMap<STATE_KEY, int> WorldState;
	
	int hasTarget = TargetActor != nullptr;
	WorldState.Add(STATE_KEY::HasTarget, hasTarget);
	
	int inAttackRange = hasTarget ? FVector::Dist(GetActorLocation(), TargetActor->GetActorLocation()) <= InAttackRange : 0;
	WorldState.Add(STATE_KEY::IsTargetInAttackRange, inAttackRange);
	
	int isDead = hasTarget ? false : true;
	WorldState.Add(STATE_KEY::IsTargetDead, isDead);
	
	WorldState.Add(STATE_KEY::IsHungry, 0);
	WorldState.Add(STATE_KEY::HealthLow, 0);
	WorldState.Add(STATE_KEY::HasWeapon, bHasWeapon);
	
	return WorldState;
}

void AGOAPMonster::OnMoveEnter()
{
	if (PlannedActions.IsEmpty())
	{
		ActionStateMachine->ChangeState(EMONSTER_STATES::STATE_IDLE);
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction && CurrentAction->RequiresInRange())
	{
		CurrentAction->SetTarget(this);
		
		if (CurrentAction->Target == nullptr)
		{
			PlannedActions.Empty();
			ActionStateMachine->ChangeState(EMONSTER_STATES::STATE_IDLE);
			return;
		}
		
		if (MonsterAIController != nullptr)
		{
			float AcceptanceRadius = 50.0f;
			MonsterAIController->MoveToActor(CurrentAction->Target, AcceptanceRadius);
		}
	}
}

void AGOAPMonster::OnMoveTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty())
	{
		ActionStateMachine->ChangeState(STATE_IDLE);
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction->Target)
	{
		float Dist = FVector::Dist(GetActorLocation(), CurrentAction->Target->GetActorLocation());
		if (Dist <= 150.0f)
		{
			CurrentAction->bInRange = true;
			ActionStateMachine->ChangeState(STATE_ACTION);
		}
	}
}

void AGOAPMonster::OnMoveExit()
{
}

void AGOAPMonster::OnActionEnter()
{
}

void AGOAPMonster::OnActionTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty())
	{
		ActionStateMachine->ChangeState(EMONSTER_STATES::STATE_IDLE);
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
		
		// 是否需要靠近
		bool bInRange = CurrentAction->RequiresInRange() ? CurrentAction->bInRange : true;
		
		if (bInRange)
		{
			bool bSuccess = CurrentAction->Tick(this, DeltaTime);
			if (!bSuccess)
			{
				PlannedActions.Empty();
				ActionStateMachine->ChangeState(STATE_IDLE);
			}
		}
		else
		{
			ActionStateMachine->ChangeState(STATE_MOVE);
		}
	}
	else
	{
		ActionStateMachine->ChangeState(STATE_IDLE);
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
	if (!TargetActor)
		return;
	
	if (PlannedActions.IsEmpty())
	{
		bool bSuccess = GOAPPlanner::Plan(this, false);
		if (!bSuccess)
			return;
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
}

