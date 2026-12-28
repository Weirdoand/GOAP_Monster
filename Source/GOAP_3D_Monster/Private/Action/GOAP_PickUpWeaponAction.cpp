// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_PickUpWeaponAction.h"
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
    return Agent && Agent->GetWeaponTarget() != nullptr;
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
	
	AActor* Weapon = Agent->GetWeaponTarget();
	if (!Weapon || Weapon != Target.Get())
	{
		// 武器被抢走, 回到Idle
		return false;
	}
	
	// 设置武器状态
	Weapon->SetActorHiddenInGame(true);
	Weapon->SetActorEnableCollision(false);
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

float GOAP_PickUpWeaponAction::GetCost(UGOAPAgentComponent* AgentComponent) const
{
	if (!AgentComponent || !AgentComponent->GetOwner())
		return ActionCost;
	
	AActor* WeaponActor = AgentComponent->GetWeaponTarget();
	if (!WeaponActor)
	{
		return ActionCost;
	}
	
	FVector playerPos = AgentComponent->GetOwner()->GetActorLocation();
	FVector targetPos = WeaponActor->GetActorLocation();
	float dist = FVector::Dist2D(playerPos, targetPos);
	return ActionCost + dist / 500.0f;
}

FString GOAP_PickUpWeaponAction::GetActionName() const
{
	return TEXT("PickUp");
}

GOAP_PickUpWeaponAction::GOAP_PickUpWeaponAction()
{
	ActionCost = 1.0f;
}
