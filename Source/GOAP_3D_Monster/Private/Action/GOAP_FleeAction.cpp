// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_FleeAction.h"

#include "GOAPAgentComponent.h"
#include "NavigationSystem.h"


void GOAP_FleeAction::Reset()
{
	GOAPAction::Reset();
}

bool GOAP_FleeAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_FleeAction::SetupAction(UGOAPAgentComponent* Agent)
{
	return Agent && IsValid(Agent->GetCombatTarget());
}

bool GOAP_FleeAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsSafe))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_FleeAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsSafe, 0);
}

bool GOAP_FleeAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	bIsDone = true;
	return true;
}

bool GOAP_FleeAction::RequiresInRange()
{
	return true;
}

void GOAP_FleeAction::SetTarget(UGOAPAgentComponent* Agent)
{
	bHasTargetLocation = false;
	AActor* OwnerActor = Agent ? Agent->GetOwner() : nullptr;
	AActor* CombatTarget = Agent ? Agent->GetCombatTarget() : nullptr;
	
	if (!IsValid(CombatTarget) || !IsValid(OwnerActor))
		return;
	
	const FVector OwnerLoc = OwnerActor->GetActorLocation();
	const FVector CombatLoc = CombatTarget->GetActorLocation();
	float BestDistSq = -1;
	FVector BestLocation = FVector::ZeroVector;
	
	for (int i = 0; i < 8; ++i)
	{
		FVector Candidate;
		if (UNavigationSystemV1::K2_GetRandomReachablePointInRadius(
			OwnerActor, 
			OwnerLoc, 
			Candidate,
			800.0f))
		{
			const float DistSq = FVector::DistSquared(Candidate, CombatLoc);
			if (DistSq > BestDistSq)
			{
				BestDistSq = DistSq;
				BestLocation = Candidate;
			}
		}
	}
	
	if (BestDistSq >= 0.0f)
	{
		TargetLocation = BestLocation;
		bHasTargetLocation = true;
	}
}

int GOAP_FleeAction::RequiredRange()
{
	return 100;
}

float GOAP_FleeAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	return GOAPAction::GetCost(AgentComponent);
}

bool GOAP_FleeAction::HasValidTarget() const
{
	return GOAPAction::HasValidTarget();
}

FString GOAP_FleeAction::GetActionName() const
{
	return TEXT("FleeAction");
}

GOAP_FleeAction::GOAP_FleeAction()
{
	ActionCost = 1.0f;
}

GOAP_FleeAction::~GOAP_FleeAction()
{
}
