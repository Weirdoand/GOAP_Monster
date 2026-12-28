// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_HealAction.h"

#include "GOAPAgentComponent.h"
#include "HealthComponent.h"


void GOAP_HealAction::Reset()
{
	GOAPAction::Reset();
	
	HealTimer = 0.0f;
	bIsDone = false;
}

bool GOAP_HealAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_HealAction::SetupAction(UGOAPAgentComponent* Agent)
{
	if (!Agent)
		return false;
	
	UHealthComponent* healthCom = Agent->SelfHealthComponent;
	
	if (!healthCom || healthCom->IsDead())
		return false;
	
	return true;
}

bool GOAP_HealAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::HealthLow))
		return *val == 0;
	
	return false;
}

void GOAP_HealAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::HealthLow, 1);
}

bool GOAP_HealAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (!Agent || !Agent->SelfHealthComponent)
		return false;
	
	if (HealTimer < 1.5f)
	{
		HealTimer += DeltaTime;
		return true;
	}
	
	Agent->SelfHealthComponent->Heal(Agent->SelfHealthComponent->MaxHealth);
	bIsDone = true;
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("Agent Hp: %f"), Agent->SelfHealthComponent->CurrentHealth));
	return true;
}

bool GOAP_HealAction::RequiresInRange()
{
	return false;
}

void GOAP_HealAction::SetTarget(UGOAPAgentComponent* Agent)
{
}

int GOAP_HealAction::RequiredRange()
{
	return 0;
}

FString GOAP_HealAction::GetActionName() const
{
	return TEXT("Heal");
}

GOAP_HealAction::GOAP_HealAction()
{
	ActionCost = 1.0f;
}
