// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_HealAction.h"

#include "GOAPMonster.h"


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

bool GOAP_HealAction::SetupAction(AGOAPMonster* Monster)
{
	UHealthComponent* healthCom = Monster->SelfHealthComponent; 
	if (!healthCom || healthCom->IsDead())
		return false;
	
	return true;
}

bool GOAP_HealAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::HealthLow))
		return *val == 0;
	
	return false;
}

void GOAP_HealAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::HealthLow, 1);
}

bool GOAP_HealAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	if (!Monster->SelfHealthComponent)
		return false;
	
	if (HealTimer < 1.5f)
	{
		HealTimer += DeltaTime;
		return true;
	}
	
	Monster->SelfHealthComponent->Heal(Monster->SelfHealthComponent->MaxHealth);
	bIsDone = true;
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("Monster Hp: %f"), Monster->SelfHealthComponent->CurrentHealth));
	return true;
}

bool GOAP_HealAction::RequiresInRange()
{
	return false;
}

void GOAP_HealAction::SetTarget(AGOAPMonster* Monster)
{
}

int GOAP_HealAction::RequiredRange()
{
	return 0;
}

GOAP_HealAction::GOAP_HealAction()
{
	ActionCost = 1.0f;
}
