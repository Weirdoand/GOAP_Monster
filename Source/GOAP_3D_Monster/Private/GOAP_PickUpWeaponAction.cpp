// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_PickUpWeaponAction.h"
#include "GOAPMonster.h"


int GOAP_PickUpWeaponAction::RequiredRange()
{
	return 100;
}

void GOAP_PickUpWeaponAction::Reset()
{
	GOAPAction::Reset();
}
    
    bool GOAP_PickUpWeaponAction::IsActionDone()
    {
    	return bIsDone;
    }
    
    bool GOAP_PickUpWeaponAction::SetupAction(AGOAPMonster* Monster)
    {
    	return Monster->WeaponActor != nullptr;
    }
    
    bool GOAP_PickUpWeaponAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
    {
    	if (int* val = CurrentState.Find(STATE_KEY::HasWeapon))
    	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_PickUpWeaponAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::HasWeapon, 0);
}

bool GOAP_PickUpWeaponAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("GOAP_PickUpWeaponAction"));
	
	Monster->InAttackRange = 150;
	Monster->bHasWeapon = true;
	
	bIsDone = true;
	return true;
}

bool GOAP_PickUpWeaponAction::RequiresInRange()
{
	return true;
}

void GOAP_PickUpWeaponAction::SetTarget(AGOAPMonster* Monster)
{
	Target = Cast<AActor>(Monster->WeaponActor);
}

GOAP_PickUpWeaponAction::GOAP_PickUpWeaponAction()
{
	ActionCost = 1.0f;
}
