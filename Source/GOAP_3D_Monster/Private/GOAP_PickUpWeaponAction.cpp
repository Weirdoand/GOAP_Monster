// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_PickUpWeaponAction.h"


void GOAP_PickUpWeaponAction::Reset()
{
	GOAPAction::Reset();
}

bool GOAP_PickUpWeaponAction::IsActionDone()
{
	return false;
}

bool GOAP_PickUpWeaponAction::SetupAction(AGOAPMonster* Monster)
{
	return false;
}

bool GOAP_PickUpWeaponAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	
	return false;
}

void GOAP_PickUpWeaponAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
}

bool GOAP_PickUpWeaponAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	return true;
}

bool GOAP_PickUpWeaponAction::RequiresInRange()
{
	return true;
}

void GOAP_PickUpWeaponAction::SetTarget(AGOAPMonster* Monster)
{
}

GOAP_PickUpWeaponAction::GOAP_PickUpWeaponAction()
{
}
