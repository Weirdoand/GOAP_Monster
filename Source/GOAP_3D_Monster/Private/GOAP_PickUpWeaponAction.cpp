// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_PickUpWeaponAction.h"
#include "GOAPAgentComponent.h"


int GOAP_PickUpWeaponAction::RequiredRange()
{
	return 100;
}

void GOAP_PickUpWeaponAction::Reset()
{
	GOAPAction::Reset();
	bIsDone = false;
}
    
bool GOAP_PickUpWeaponAction::IsActionDone()
{
    return bIsDone;
}

bool GOAP_PickUpWeaponAction::SetupAction(UGOAPAgentComponent* Agent)
{
    return Agent->GetWeaponTarget() != nullptr;
}

bool GOAP_PickUpWeaponAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
    if (int* val = CurrentState.Find(STATE_KEY::HasWeapon))
    {
		return *val > 0;
	}
	
	return false;
}

void GOAP_PickUpWeaponAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::HasWeapon, 0);
}

bool GOAP_PickUpWeaponAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("GOAP_PickUpWeaponAction"));
	
	Agent->SetHasWeapon(true);
	
	bIsDone = true;
	return true;
}

bool GOAP_PickUpWeaponAction::RequiresInRange()
{
	return true;
}

void GOAP_PickUpWeaponAction::SetTarget(UGOAPAgentComponent* Agent)
{
	Target = Cast<AActor>(Agent->GetWeaponTarget());
}

GOAP_PickUpWeaponAction::GOAP_PickUpWeaponAction()
{
	ActionCost = 1.0f;
}
