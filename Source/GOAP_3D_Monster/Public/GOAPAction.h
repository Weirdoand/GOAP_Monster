// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPPlanner.h"

/**
 * 
 */

class UGOAPAgentComponent;

class GOAP_3D_MONSTER_API GOAPAction
{
public:
	GOAPAction();
	virtual ~GOAPAction();

	TWeakObjectPtr<AActor> Target;
	bool bInRange;
	float ActionCost;
	bool bIsDone;
	FVector TargetLocation = FVector::ZeroVector;
	bool bHasTargetLocation = false;
	
	// cd
	float LastUseTime = -9999.0f;
	float Cooldown = 0.0f;

	//Called by GOAPPlanner
	//As Actions are objects, they need to be reinitialised every time GOAPPlanner::Plan is called
	virtual void Reset();

	//Called by the FSM when executing a planned action
	//Returns true if the action has finished executing, false otherwise
	virtual bool IsActionDone() = 0;
	
	// 判断是否需要这个Action(拾取武器举例子, 如果场景内没有武器则直接无需执行这个Action了)
	// 这个函数就是判断场景内是否存在武器的
	virtual bool SetupAction(UGOAPAgentComponent* Agent) = 0;
	
	// 判断是否需要执行这个Action(反向索引中直接判断Action执行后的效果)
	virtual bool CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState) = 0;
	
	// 处理原状态的逻辑, 例如拾取武器那么需要在这里将武器设置为未拾取的状态
	// 还原原始状态
	virtual void ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState) = 0;

	//This is called by the FSM to execute a planned action
	virtual bool Tick(UGOAPAgentComponent* Agent, float DeltaTime) = 0;
	
	// 判断是否需要在范围内
	virtual bool RequiresInRange() = 0;

	virtual void SetTarget(UGOAPAgentComponent* Agent) = 0;
	
	// 获取触发范围
	virtual int RequiredRange() = 0;
	
	virtual float GetCost(UGOAPAgentComponent* AgentComponent) const;
	
	virtual bool HasValidTarget() const;
	
	virtual FString GetActionName() const;
	
	virtual void AbortAction(UGOAPAgentComponent* AgentComponent);
	
	bool IsOnCooldown(const UGOAPAgentComponent* AgentComponent) const;
	
	void StartCooldown(const UGOAPAgentComponent* AgentComponent);
	
	virtual bool CanBeInterrupted() const;
};
