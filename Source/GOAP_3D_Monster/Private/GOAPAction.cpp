// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPAction.h"

#include "GOAPAgentComponent.h"

GOAPAction::GOAPAction()
{
	
}

GOAPAction::~GOAPAction()
{
	
}

void GOAPAction::Reset()
{
	bInRange = false;
	Target.Reset();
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
	return Target.IsValid() || bHasTargetLocation;
}

FString GOAPAction::GetActionName() const
{
	return TEXT("GOAPAction");
}

void GOAPAction::AbortAction(UGOAPAgentComponent* AgentComponent)
{
}

bool GOAPAction::IsOnCooldown(const UGOAPAgentComponent* AgentComponent) const
{
	if (Cooldown <= 0)
		return false;
	
	if (!AgentComponent || !AgentComponent->GetWorld())
		return false;
	
	return (AgentComponent->GetWorld()->GetTimeSeconds() - LastUseTime) < Cooldown;
}

void GOAPAction::StartCooldown(const UGOAPAgentComponent* AgentComponent)
{
	if (Cooldown <= 0)
		return;
	
	if (!AgentComponent || !AgentComponent->GetWorld())
		return;
	
	LastUseTime = AgentComponent->GetWorld()->GetTimeSeconds();
}

bool GOAPAction::CanBeInterrupted() const
{
	return true;
}
