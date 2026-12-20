// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPAction.h"

GOAPAction::GOAPAction()
{
	
}

GOAPAction::~GOAPAction()
{
	
}

void GOAPAction::Reset()
{
	bInRange = false;
	Target = nullptr;
	bIsDone = false;
	bHasTargetLocation = false;
	TargetLocation = FVector::ZeroVector;
}

float GOAPAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	return ActionCost;
}

bool GOAPAction::HasValidTarget() const
{
	return Target != nullptr || bHasTargetLocation;
}
