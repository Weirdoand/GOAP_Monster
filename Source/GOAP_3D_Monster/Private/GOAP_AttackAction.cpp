// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_AttackAction.h"
#include "GOAPAgentComponent.h"

int GOAP_AttackAction::RequiredRange()
{
	return 150;
}

bool GOAP_AttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_AttackAction::SetupAction(UGOAPAgentComponent* Agent)
{
	return Agent && Agent->GetCombatTarget() != nullptr;
}

bool GOAP_AttackAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	return false;
}

void GOAP_AttackAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasWeapon, 1);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_AttackAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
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
	
	UE_LOG(LogTemp, Warning, TEXT("GOAP_ATTACKACTION"));
	
	UHealthComponent* hp = Target->FindComponentByClass<UHealthComponent>();
	if (!hp)
	{
		return false;
	}
	
	hp->TakeDamage(30, Agent ? Agent->GetOwner() : nullptr);
	
	AttackInterval = 0;
	if (hp->IsDead())
	{
		bIsDone = true;
	}
	
	return true;
}

bool GOAP_AttackAction::RequiresInRange()
{
	return true;
}

void GOAP_AttackAction::SetTarget(UGOAPAgentComponent* Agent)
{
	Target = Agent ? Agent->GetCombatTarget() : nullptr;
}

void GOAP_AttackAction::Reset()
{
	GOAPAction::Reset();
	AttackInterval = 1.0f;
}

FString GOAP_AttackAction::GetActionName() const
{
	return TEXT("Attack");
}

GOAP_AttackAction::GOAP_AttackAction()
{
	ActionCost = 1.0f;
}
