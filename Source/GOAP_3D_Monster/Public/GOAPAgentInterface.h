// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPPlanner.h"
#include "UObject/Interface.h"
#include "GOAPAgentInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UGOAPAgentInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GOAP_3D_MONSTER_API IGOAPAgentInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void SetCombatTarget(AActor* NewTarget);
	// 返回当前敌对目标
	virtual AActor* GetCombatTarget() const;
	// 返回武器位置
	virtual AActor* GetWeaponTarget() const;
	virtual bool HasWeapon() const;
	virtual void SetHasWeapon(bool bNewHasWeapon);
	virtual void FillWorldState(TMap<STATE_KEY,int>& OutState);
	virtual bool PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals);
	virtual FVector GetLastKnownLocation() const;
	virtual bool HasLastKnownLocation() const;
	virtual void SetLastKnownLocation(const FVector& NewLocation);
	virtual void ClearLastKnownLocation();
};
