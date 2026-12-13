// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPAction.h"

/**
 * 
 */
class GOAP_3D_MONSTER_API GOAP_HealAction : public GOAPAction
{
public:
	virtual void Reset() override;
	virtual bool IsActionDone() override;
	virtual bool SetupAction(AGOAPMonster* Monster) override;
	virtual bool CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState) override;
	virtual void ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState) override;
	virtual bool Tick(AGOAPMonster* Monster, float DeltaTime) override;
	virtual bool RequiresInRange() override;
	virtual void SetTarget(AGOAPMonster* Monster) override;
	virtual int RequiredRange() override;

	GOAP_HealAction();
	
	float HealTimer = 0.0f;
};
