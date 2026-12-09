// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_AttackAction.h"

#include "GOAPMonster.h"
#include "Kismet/GameplayStatics.h"

int GOAP_AttackAction::RequiredRange()
{
	return 150;
}

bool GOAP_AttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_AttackAction::SetupAction(AGOAPMonster* Monster)
{
	return true;
}

bool GOAP_AttackAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	return false;
}

void GOAP_AttackAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasWeapon, 1);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_AttackAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("GOAP_ATTACKACTION"));
	bIsDone = true;
	Monster->TargetActor = nullptr;
	return true;
}

bool GOAP_AttackAction::RequiresInRange()
{
	return true;
}

void GOAP_AttackAction::SetTarget(AGOAPMonster* Monster)
{
	Target = Cast<AActor>(UGameplayStatics::GetPlayerCharacter(Monster->GetWorld(), 0));
}

void GOAP_AttackAction::Reset()
{
	GOAPAction::Reset();
}

GOAP_AttackAction::GOAP_AttackAction()
{
	ActionCost = 1.0f;
}
