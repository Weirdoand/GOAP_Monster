// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPAgentInterface.h"

// Add default functionality here for any IGOAPAgentInterface functions that are not pure virtual.
AActor* IGOAPAgentInterface::GetCombatTarget() const
{
	return nullptr;
}

void IGOAPAgentInterface::SetCombatTarget(AActor* NewTarget)
{
}

AActor* IGOAPAgentInterface::GetWeaponTarget() const
{
	return nullptr;
}

bool IGOAPAgentInterface::HasWeapon() const
{
	return false;
}

void IGOAPAgentInterface::SetHasWeapon(bool bNewHasWeapon)
{
}

void IGOAPAgentInterface::FillWorldState(TMap<STATE_KEY, int>& OutState)
{
}

bool IGOAPAgentInterface::PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals)
{
	return false;
}

FVector IGOAPAgentInterface::GetLastKnownLocation() const
{
	return FVector::ZeroVector;
}

bool IGOAPAgentInterface::HasLastKnownLocation() const
{
	return false;
}

void IGOAPAgentInterface::SetLastKnownLocation(const FVector& NewLocation)
{
}

void IGOAPAgentInterface::ClearLastKnownLocation()
{
}
