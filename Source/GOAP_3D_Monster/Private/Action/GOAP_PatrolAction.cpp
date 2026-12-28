// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_PatrolAction.h"

#include "GOAPAgentComponent.h"
#include "NavigationSystem.h"

GOAP_PatrolAction::GOAP_PatrolAction()
{
	ActionCost = 1.0f;
}

GOAP_PatrolAction::~GOAP_PatrolAction()
{
}


void GOAP_PatrolAction::Reset()
{
	GOAPAction::Reset();
	
	DurationStopTimer = 0.0f;
}

bool GOAP_PatrolAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_PatrolAction::SetupAction(UGOAPAgentComponent* Agent)
{
	return Agent && Agent->GetOwner();
}

bool GOAP_PatrolAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsPatrolling))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_PatrolAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsPatrolling, 0);
}

bool GOAP_PatrolAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (!Agent)
		return false;
	
	if (this->DurationStopTimer < 1.5f)
	{
		DurationStopTimer += DeltaTime;
	}
	else
	{
		bIsDone = true;
	}
	
	return true;
}

bool GOAP_PatrolAction::RequiresInRange()
{
	return true;
}

void GOAP_PatrolAction::SetTarget(UGOAPAgentComponent* Agent)
{
	AActor* OwnerActor = Agent ? Agent->GetOwner() : nullptr;
	if (!OwnerActor)
	{
		return;
	}
	
	
	FVector ResLocation;
	if (UNavigationSystemV1::K2_GetRandomReachablePointInRadius(OwnerActor, 
		OwnerActor->GetActorLocation(), ResLocation, 600))
	{
		this->TargetLocation = ResLocation;
		this->bHasTargetLocation = true;
	}
	else
	{
		this->bHasTargetLocation = false;
	}
}

int GOAP_PatrolAction::RequiredRange()
{
	return 100;
}

float GOAP_PatrolAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	return GOAPAction::GetCost(AgentComponent);
}

bool GOAP_PatrolAction::HasValidTarget() const
{
	return GOAPAction::HasValidTarget();
}

FString GOAP_PatrolAction::GetActionName() const
{
	return TEXT("Patrol");
}
