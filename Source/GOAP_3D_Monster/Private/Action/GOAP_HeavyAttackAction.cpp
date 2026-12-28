// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_HeavyAttackAction.h"

#include "GOAPAgentComponent.h"


void GOAP_HeavyAttackAction::Reset()
{
	GOAPAction::Reset();
	
	WindupTime = 0.0f;
}

bool GOAP_HeavyAttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_HeavyAttackAction::SetupAction(UGOAPAgentComponent* Agent)
{
	return Agent && Agent->GetCombatTarget() != nullptr;
}

bool GOAP_HeavyAttackAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_HeavyAttackAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_HeavyAttackAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (WindupTime < 0.5f)
	{
		WindupTime += DeltaTime;
		return true;
	}
	
	if (!Target.IsValid())
		return false;
	
	UHealthComponent* hpComp = Target->FindComponentByClass<UHealthComponent>();
	if (!hpComp)
		return false;
	
	hpComp->TakeDamage(60.0f, Agent ? Agent->GetOwner() : nullptr);
	
	StartCooldown(Agent);
	bIsDone = true;
	return true;
}

bool GOAP_HeavyAttackAction::RequiresInRange()
{
	return true;
}

void GOAP_HeavyAttackAction::SetTarget(UGOAPAgentComponent* Agent)
{
	Target = Agent ? Agent->GetCombatTarget() : nullptr;
}

int GOAP_HeavyAttackAction::RequiredRange()
{
	return 180;
}

float GOAP_HeavyAttackAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	return GOAPAction::GetCost(AgentComponent);
}

bool GOAP_HeavyAttackAction::HasValidTarget() const
{
	return GOAPAction::HasValidTarget();
}

FString GOAP_HeavyAttackAction::GetActionName() const
{
	return TEXT("HeavyAttack");
}

void GOAP_HeavyAttackAction::AbortAction(UGOAPAgentComponent* AgentComponent)
{
	GOAPAction::AbortAction(AgentComponent);
	WindupTime = 0.0f;
}

GOAP_HeavyAttackAction::GOAP_HeavyAttackAction()
{
	ActionCost = 2.0f;
	Cooldown = 6.0f;
}

GOAP_HeavyAttackAction::~GOAP_HeavyAttackAction()
{
}
