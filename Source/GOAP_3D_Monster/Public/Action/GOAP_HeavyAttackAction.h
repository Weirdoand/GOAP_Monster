// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPAction.h"

/**
 * 
 */
class GOAP_3D_MONSTER_API GOAP_HeavyAttackAction : public GOAPAction
{
public:
	virtual void Reset() override;
	virtual bool IsActionDone() override;
	virtual bool SetupAction(UGOAPAgentComponent* Agent) override;
	virtual bool CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState) override;
	virtual void ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState) override;
	virtual bool Tick(UGOAPAgentComponent* Agent, float DeltaTime) override;
	virtual bool RequiresInRange() override;
	virtual void SetTarget(UGOAPAgentComponent* Agent) override;
	virtual int RequiredRange() override;
	virtual float GetCost(UGOAPAgentComponent* AgentComponent) const override;
	virtual bool HasValidTarget() const override;
	virtual FString GetActionName() const override;
	virtual void AbortAction(UGOAPAgentComponent* AgentComponent) override;

	GOAP_HeavyAttackAction();
	~GOAP_HeavyAttackAction();
	
	float WindupTime = 0.0f;
};
