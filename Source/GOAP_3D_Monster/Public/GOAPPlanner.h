// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class UGOAPAgentComponent;
class GOAPAction;

/**
 * 
 */

enum STATE_KEY
{	
	HasTarget,
	IsTargetInAttackRange,
	IsHungry,
	IsTargetDead,
	HealthLow,
	HasWeapon,
	IsPatrolling,
	NeedInvestigate,
	IsSafe,
};

//This is a search node in the entire state space
struct GOAPNode
{
	GOAPNode* Parent;

	float RunningCost;

	TMap<STATE_KEY, int> State;

	GOAPAction* Action;
};

class GOAP_3D_MONSTER_API GOAPPlanner
{
public:
	
	static bool Plan(UGOAPAgentComponent* Agent, bool bForwardSearch, TArray<GOAPAction*>& OutActions, float& OutTotalCost, bool bResetActions = true);
	
	static bool IsGoal(TMap<STATE_KEY, int>& StartState, TMap<STATE_KEY, int>& CurrentState, TArray<TTuple<STATE_KEY, int, char>>& GoalConditions);

	static TArray<GOAPNode*> Expand(GOAPNode* Node, UGOAPAgentComponent* Agent, TArray<TUniquePtr<GOAPNode>>& NodePool);

	static bool SameState(TMap<STATE_KEY, int>& Conditions, TMap<STATE_KEY, int>& State);

	static int NodeHeuristic(TMap<STATE_KEY, int>& StartState, TMap<STATE_KEY, int>& State, TArray<TTuple<STATE_KEY, int, char>>& GoalConditions);
};
