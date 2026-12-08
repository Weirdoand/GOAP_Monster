// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPPlanner.h"

/**
 * 
 */

class AGOAPMonster;

class GOAP_3D_MONSTER_API GOAPAction
{
public:
	GOAPAction();
	virtual ~GOAPAction();

	AActor* Target;
	
	bool bInRange;

	float ActionCost;
	
	bool bIsDone;

	//Called by GOAPPlanner
	//As Actions are objects, they need to be reinitialised every time GOAPPlanner::Plan is called
	virtual void Reset();

	//Called by the FSM when executing a planned action
	//Returns true if the action has finished executing, false otherwise
	virtual bool IsActionDone() = 0;
	
	// 判断是否需要这个Action(拾取武器举例子, 如果场景内没有武器则直接无需执行这个Action了)
	// 这个函数就是判断场景内是否存在武器的
	virtual bool SetupAction(AGOAPMonster* Monster) = 0;
	
	// 判断是否需要执行这个Action(反向索引中直接判断Action执行后的效果)
	virtual bool CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState) = 0;
	
	// 处理原状态的逻辑, 例如拾取武器那么需要在这里将武器设置为未拾取的状态
	// 还原原始状态
	virtual void ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState) = 0;

	//This is called by the FSM to execute a planned action
	virtual bool Tick(AGOAPMonster* Monster, float DeltaTime) = 0;

	//Called by the FSM when executing a planned action
	//Some Actions can only be executing when within Range of a location in the world (GOAPAction::Target)
	//Returns true if ship is at the GOAPAction::Target, false otherwise
	virtual bool RequiresInRange() = 0;

	virtual void SetTarget(AGOAPMonster* Monster) = 0;
	
};
