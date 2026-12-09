// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_FirstAttackAction.h"
#include "GOAPMonster.h"
#include "Kismet/GameplayStatics.h"


int GOAP_FirstAttackAction::RequiredRange()
{
	return 100;
}

void GOAP_FirstAttackAction::Reset()
{
	GOAPAction::Reset();
}

bool GOAP_FirstAttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_FirstAttackAction::SetupAction(AGOAPMonster* Monster)
{
	return true;
}

bool GOAP_FirstAttackAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_FirstAttackAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasWeapon, 0);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_FirstAttackAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("GOAP_FirstAttackAction"));
	
	Monster->TargetActor = nullptr;
	bIsDone = true;
	
	return true;
}

bool GOAP_FirstAttackAction::RequiresInRange()
{
	return true;
}

void GOAP_FirstAttackAction::SetTarget(AGOAPMonster* Monster)
{
	Target = Cast<AActor>(UGameplayStatics::GetPlayerCharacter(Monster->GetWorld(), 0));
}

GOAP_FirstAttackAction::GOAP_FirstAttackAction()
{
	ActionCost = 4;
}
