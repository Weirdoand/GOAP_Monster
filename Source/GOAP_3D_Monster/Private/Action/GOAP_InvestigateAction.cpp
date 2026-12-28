// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_InvestigateAction.h"

#include "GOAPAgentComponent.h"
#include "GOAPAgentInterface.h"

GOAP_InvestigateAction::GOAP_InvestigateAction()
{
	ActionCost = 1;
}

void GOAP_InvestigateAction::Reset()
{
	GOAPAction::Reset();
	InvestigateTimer = 0.0f;
}

bool GOAP_InvestigateAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_InvestigateAction::SetupAction(UGOAPAgentComponent* Agent)
{
	if (!Agent)
		return false;
	
	return Agent->HasLastKnownLocation();
}

bool GOAP_InvestigateAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::NeedInvestigate))
	{
		return *val == 0;
	}
	
	return false;
}

void GOAP_InvestigateAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::NeedInvestigate, 1);
}

bool GOAP_InvestigateAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (!Agent)
		return false;
	
	if (InvestigateTimer < 2.0f)
	{
		InvestigateTimer += DeltaTime;
		return true;
	}
	
	bIsDone = true;
	Agent->ClearLastKnownLocation();
	
	return true;
}

bool GOAP_InvestigateAction::RequiresInRange()
{
	return true;
}

void GOAP_InvestigateAction::SetTarget(UGOAPAgentComponent* Agent)
{
	if (!Agent)
	{
		bHasTargetLocation = false;
		return;
	}
	
	TargetLocation = Agent->GetLastKnownLocation();
	bHasTargetLocation = true;
}

int GOAP_InvestigateAction::RequiredRange()
{
	return 100;
}

float GOAP_InvestigateAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	return GOAPAction::GetCost(AgentComponent);
}

bool GOAP_InvestigateAction::HasValidTarget() const
{
	return GOAPAction::HasValidTarget();
}

FString GOAP_InvestigateAction::GetActionName() const
{
	return TEXT("Investigate");
}
