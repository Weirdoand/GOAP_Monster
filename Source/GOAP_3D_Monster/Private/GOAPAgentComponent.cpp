// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPAgentComponent.h"

#include "GOAPPlanner.h"
#include "Navigation/PathFollowingComponent.h"

// Sets default values for this component's properties
UGOAPAgentComponent::UGOAPAgentComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	AgentAIController = nullptr;
	SelfHealthComponent = nullptr;
	
	ActionStateMachine = new StateMachine<EAGENT_STATES, UGOAPAgentComponent>(this, STATE_NOTHING);
	ActionStateMachine->RegisterState(STATE_IDLE, &UGOAPAgentComponent::OnIdleEnter, 
	&UGOAPAgentComponent::OnIdleTick, &UGOAPAgentComponent::OnIdleExit);
	ActionStateMachine->RegisterState(STATE_MOVE, &UGOAPAgentComponent::OnMoveEnter, 
	&UGOAPAgentComponent::OnMoveTick, &UGOAPAgentComponent::OnMoveExit);
	ActionStateMachine->RegisterState(STATE_ACTION, &UGOAPAgentComponent::OnActionEnter, 
		&UGOAPAgentComponent::OnActionTick, &UGOAPAgentComponent::OnActionExit);
	ActionStateMachine->ChangeState(STATE_IDLE);
}

UGOAPAgentComponent::~UGOAPAgentComponent()
{
	if (ActionStateMachine)
	{
		delete ActionStateMachine;
		ActionStateMachine = nullptr;
	}
	
	ClearActions();
}

#pragma region State Fsm

void UGOAPAgentComponent::OnIdleEnter()
{
}

void UGOAPAgentComponent::OnIdleTick(float DeltaTime)
{
	if (IsSelfDead())
	{
		ResetClear();
		return;
	}
	
	if (PlannedActions.IsEmpty())
	{
		bool bSuccess = GOAPPlanner::Plan(this, false);
		if (!bSuccess)
			return;
		
		IGOAPAgentInterface* AgentInterface = GetAgentInterface();
		if (!AgentInterface)
			return;
		AgentInterface->PickRoleGoals(CurrentPlanGoals);
	}
	
	if (!PlannedActions.IsEmpty())
	{
		ActionStateMachine->ChangeState(EAGENT_STATES::STATE_ACTION);
	}
}

void UGOAPAgentComponent::OnIdleExit()
{
}

void UGOAPAgentComponent::OnMoveEnter()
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
		
		if (!CurrentAction->HasValidTarget())
		{
			ResetClear();
			return;
		}
		
		if (AgentAIController != nullptr)
		{
			DoMoveActor(CurrentAction);
		}
	}
}

void UGOAPAgentComponent::OnMoveTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty() || 
		IsSelfDead() || 
		CheckAndHandleInterrupt())
	{
		ResetClear();
		return;
	}
	
	GOAPAction* CurrentAction = *PlannedActions.Peek();
	
	if (CurrentAction->HasValidTarget() && CurrentAction->SetupAction(this))
	{
		if (CheckTargetInRange(CurrentAction))
		{
			CurrentAction->bInRange = true;
			ActionStateMachine->ChangeState(STATE_ACTION);
		}
		else if (AgentAIController && 
			AgentAIController->GetMoveStatus() == EPathFollowingStatus::Idle)
		{
			DoMoveActor(CurrentAction);
		}
	}
	else
	{
		ResetClear();
	}
}

void UGOAPAgentComponent::OnMoveExit()
{
	if (AgentAIController) 
		AgentAIController->StopMovement();
}

void UGOAPAgentComponent::OnActionEnter()
{
}

void UGOAPAgentComponent::OnActionTick(float DeltaTime)
{
	if (PlannedActions.IsEmpty() || 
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

void UGOAPAgentComponent::OnActionExit()
{
}

#pragma endregion

void UGOAPAgentComponent::ResetClear()
{
	PlannedActions.Empty();
	CurrentPlanGoals.Empty();
	ActionStateMachine->ChangeState(EAGENT_STATES::STATE_IDLE);
}

bool UGOAPAgentComponent::CheckAndHandleInterrupt()
{
	if (IGOAPAgentInterface* AgentInterface = GetAgentInterface())
	{
		TArray<TTuple<STATE_KEY, int, char>> DesiredGoals;
		if (!AgentInterface->PickRoleGoals(DesiredGoals))
			return true;
		
		if (DesiredGoals.Num() != CurrentPlanGoals.Num())
			return true;
		
		int size = DesiredGoals.Num();
		for (int i = 0; i < size; i++)
		{
			if (DesiredGoals[i] != CurrentPlanGoals[i])
				return true;
		}
	}
	
	return false;
}

void UGOAPAgentComponent::DoMoveActor(GOAPAction* CurrentAction)
{
	if (!CurrentAction || !AgentAIController || !CurrentAction->HasValidTarget())
		return;
	
	if (CurrentAction->Target.IsValid())
	{
		float TargetRadius = 0.0f;
		
		// 存在对象
		if (CurrentAction->Target->IsA<APawn>())
		{
			float DummyHalfHeight = 0.0f;
			CurrentAction->Target->GetSimpleCollisionCylinder(TargetRadius, DummyHalfHeight);
		}
		
		float AcceptanceRadius = FMath::Max(0.0f, CurrentAction->RequiredRange() - TargetRadius - 15.0f);
		// MoveToActor 即使传 false 也会默认加上 Pawn 目标的碰撞半径，这里提前扣除目标半径和缓冲
		AgentAIController->MoveToActor(CurrentAction->Target.Get(), AcceptanceRadius, false);
	}
	else if (CurrentAction->bHasTargetLocation)// 不存在对象, 但是存在之前遗留的对象位置
	{
		float AcceptanceRadius = FMath::Max(0.0f, CurrentAction->RequiredRange() - 15.0f);
		AgentAIController->MoveToLocation(CurrentAction->TargetLocation, AcceptanceRadius, false);
	}
}

bool UGOAPAgentComponent::CheckTargetInRange(GOAPAction* CurrentAction)
{
	if (!CurrentAction || !GetOwner())
		return false;
	
	if (!CurrentAction->RequiresInRange())
		return true;
	
	const FVector OwnerLocation = GetOwner()->GetActorLocation();
	
	if (CurrentAction->Target.IsValid())
	{
		const float Dist = FVector::Dist2D(OwnerLocation, CurrentAction->Target->GetActorLocation());
		return Dist <= CurrentAction->RequiredRange();
	}
	
	if (CurrentAction->bHasTargetLocation)
	{
		const float Dist = FVector::Dist2D(OwnerLocation, CurrentAction->TargetLocation);
		return Dist <= CurrentAction->RequiredRange();
	}
	
	return false;
}

bool UGOAPAgentComponent::IsTargetDead() const
{
	if (AActor* Actor = GetCombatTarget())
	{
		UHealthComponent* TargetHealth = Actor->FindComponentByClass<UHealthComponent>();
		// 找不到组件或血量归零表示死亡
		return !TargetHealth || TargetHealth->IsDead();
	}
	
	return true;
}

bool UGOAPAgentComponent::IsSelfLowHealth() const
{
	if (!SelfHealthComponent)
		return false;
	
	return SelfHealthComponent->IsHealthLow();
}

bool UGOAPAgentComponent::IsSelfDead() const
{
	if (!SelfHealthComponent)
		return false;
	
	return SelfHealthComponent->IsDead();
}

AActor* UGOAPAgentComponent::GetCombatTarget() const
{
	return CombatTarget;
}

AActor* UGOAPAgentComponent::GetWeaponTarget() const
{
	if (IGOAPAgentInterface* AgentInterface = GetAgentInterface())
	{
		return AgentInterface->GetWeaponTarget();
	}
	return nullptr;
}

IGOAPAgentInterface* UGOAPAgentComponent::GetAgentInterface() const
{
	return Cast<IGOAPAgentInterface>(GetOwner());
}

void UGOAPAgentComponent::SetHasWeapon(bool bNewWeapon)
{
	if (IGOAPAgentInterface* AgentInterface = GetAgentInterface())
	{
		AgentInterface->SetHasWeapon(bNewWeapon);
	}
}

void UGOAPAgentComponent::AddAction(GOAPAction* Action)
{
	if (!Action)
		return;
	
	AvailableActions.Add(Action);
}

void UGOAPAgentComponent::ClearActions()
{
	for (auto& val : AvailableActions)
	{
		delete val;
	}
	
	AvailableActions.Empty();
	CurrentPlanGoals.Empty();
}

void UGOAPAgentComponent::SetCombatTarget(AActor* Actor)
{
	CombatTarget = Actor;
}

FVector UGOAPAgentComponent::GetLastKnownLocation() const
{
	return LastKnownTargetLocation;
}

bool UGOAPAgentComponent::HasLastKnownLocation() const
{
	return bHasLastKnownTargetLocation;
}

void UGOAPAgentComponent::SetLastKnownLocation(const FVector& NewLocation)
{
	LastKnownTargetLocation = NewLocation;
	bHasLastKnownTargetLocation = true;
}

void UGOAPAgentComponent::ClearLastKnownLocation()
{
	bHasLastKnownTargetLocation = false;
	LastKnownTargetLocation = FVector::ZeroVector;
}

// Called when the game starts
void UGOAPAgentComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	if (AActor* Actor = GetOwner())
	{
		if (APawn* Pawn = Cast<APawn>(Actor))
		{
			AgentAIController = Pawn->GetController<AAIController>();
		}
		
		SelfHealthComponent = Actor->GetComponentByClass<UHealthComponent>();
	}
}


// Called every frame
void UGOAPAgentComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!AgentAIController)
	{
		if (APawn* Pawn = Cast<APawn>(GetOwner()))
			AgentAIController = Pawn->GetController<AAIController>();
	}
	
	// ...
	if (ActionStateMachine)
	{
		ActionStateMachine->Tick(DeltaTime);
	}
}

