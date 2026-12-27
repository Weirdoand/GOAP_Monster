// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_FirstAttackAction.h"

#include "GOAPAgentComponent.h"


int GOAP_FirstAttackAction::RequiredRange()
{
	return 100;
}

void GOAP_FirstAttackAction::Reset()
{
	GOAPAction::Reset();
	AttackInterval = 1.0f;
	bIsDone = false;
}

bool GOAP_FirstAttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_FirstAttackAction::SetupAction(UGOAPAgentComponent* Agent)
{
	return Agent && Agent->GetCombatTarget() != nullptr;
}

bool GOAP_FirstAttackAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_FirstAttackAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasWeapon, 0);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_FirstAttackAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (AttackInterval < 1.0f)
	{
		AttackInterval += DeltaTime;
		return true;
	}
	else if (!Target.IsValid())
	{
		return false;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("GOAP_FirstAttackAction"));
	
	UHealthComponent* hp = Target->FindComponentByClass<UHealthComponent>();
	if (!hp)
	{
		return false;
	}
	
	hp->TakeDamage(10.0f, Agent ? Agent->GetOwner() : nullptr);
	
	AttackInterval = 0;
	if (hp->IsDead())
	{
		bIsDone = true;
	}
	
	return true;
}

bool GOAP_FirstAttackAction::RequiresInRange()
{
	return true;
}

void GOAP_FirstAttackAction::SetTarget(UGOAPAgentComponent* Agent)
{
	Target = Agent ? Agent->GetCombatTarget() : nullptr;
}

FString GOAP_FirstAttackAction::GetActionName() const
{
	return TEXT("FirstAttackAction");
}

GOAP_FirstAttackAction::GOAP_FirstAttackAction()
{
	ActionCost = 4;
}
