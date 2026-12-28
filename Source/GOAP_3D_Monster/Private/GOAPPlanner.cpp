// Fill out your copyright notice in the Description page of Project Settings.

#include "GOAPPlanner.h"
#include "GOAPAgentComponent.h"
#include "GOAPAction.h"
#include "GOAPAgentInterface.h"

bool GOAPPlanner::Plan(UGOAPAgentComponent* Agent, bool bForwardSearch, TArray<GOAPAction*>& OutActions,
	float& OutTotalCost, bool bResetActions)
{
	if (!Agent)
		return false;
	
	OutActions.Empty();
	OutTotalCost = 0.0f;
	
	TArray<TUniquePtr<GOAPNode>> NodePool;
	auto AllocNode = [&NodePool]() -> GOAPNode*
	{
		NodePool.Add(MakeUnique<GOAPNode>());
		return NodePool.Last().Get();
	};
	
	IGOAPAgentInterface* AgentInterface = Agent->GetAgentInterface();
	TArray<TTuple<STATE_KEY, int, char>> GoalConditions;
	if (!AgentInterface || !AgentInterface->PickRoleGoals(GoalConditions))
		return false;
	
	if (bResetActions)
	{
		for(int i = 0; i < Agent->AvailableActions.Num(); i++)
		{
			Agent->AvailableActions[i]->Reset();
		}
	}

	GOAPNode* GoalNode = AllocNode();
	TMap<STATE_KEY, int> GoalState;
	for(TTuple<STATE_KEY, int, char> Condition : GoalConditions)
	{
		GoalState.Add(Condition.Get<0>(), Condition.Get<1>());
	}
	GoalNode->State = GoalState;
	GoalNode->Action = nullptr;
	GoalNode->RunningCost = 0;
	GoalNode->Parent = nullptr;
	
	GOAPNode* StartNode = AllocNode();
	AgentInterface->FillWorldState(StartNode->State);
	StartNode->Action = nullptr;
	StartNode->RunningCost = 0;
	StartNode->Parent = nullptr;
	
	TArray<GOAPNode*> Open;
	TArray<GOAPNode*> Closed;

	if(bForwardSearch)
	{
		Open.Push(StartNode);
	}
	else
	{
		Open.Push(GoalNode);
	}

	int MaxRunningCost = 20;

	while (Open.Num() > 0)
	{
		float SmallestF = Open[0]->RunningCost + NodeHeuristic(StartNode->State, Open[0]->State, GoalConditions);
		int SmallestFIndex = 0;
		
		for(int i = 1; i < Open.Num(); i++)
		{
			float CurrentF = Open[i]->RunningCost + NodeHeuristic(StartNode->State, Open[i]->State, GoalConditions);
			if(CurrentF < SmallestF)
			{
				SmallestF = CurrentF;
				SmallestFIndex = i;
			}
		}
		
		GOAPNode* CurrentNode = Open[SmallestFIndex];
		Open.RemoveAt(SmallestFIndex);
		Closed.Add(CurrentNode);

		if(CurrentNode->RunningCost > MaxRunningCost)
		{
			return false;
		}

		
		if(IsGoal(StartNode->State, CurrentNode->State,GoalConditions))
		{
			TArray<GOAPAction*> ActionsToTake;
			
			OutTotalCost = CurrentNode->RunningCost;
			
			while(CurrentNode->Parent)
			{
				ActionsToTake.Add(CurrentNode->Action);
				CurrentNode = CurrentNode->Parent;
			}
			
			for(int i = 0; i < ActionsToTake.Num(); i++)
			{
				OutActions.Add(ActionsToTake[i]);
			}
			
			return true;
		}

		TArray<GOAPNode*> ConnectedNodes = Expand(CurrentNode, Agent, NodePool);

		for(int i = 0; i < ConnectedNodes.Num(); i++)
		{
			// 检查node是否已经在close中, 有的话则表示已经处理过了跳过
			bool bInClosed = false;
			for (int j = 0; j < Closed.Num(); j++)
			{
				if(SameState(Closed[j]->State, ConnectedNodes[i]->State))
				{
					bInClosed = true;
					break;
				}
			}
			
			if (bInClosed)
			{
				continue;
			}
			
			// 检查是否有相同状态的节点
			GOAPNode* ExistingOpenNode = nullptr;
			for (int j = 0; j < Open.Num(); j++)
			{
				if(SameState(Open[j]->State, ConnectedNodes[i]->State))
				{
					ExistingOpenNode = Open[j];
					break;
				}
			}
			
			float PossibleG = CurrentNode->RunningCost + ConnectedNodes[i]->Action->GetCost(Agent);
			if (ExistingOpenNode == nullptr)
			{
				// 添加新节点
				Open.Add(ConnectedNodes[i]);

				ConnectedNodes[i]->Parent = CurrentNode;
				ConnectedNodes[i]->RunningCost = PossibleG;
			}
			else if (ExistingOpenNode->RunningCost > PossibleG)
			{
				// 如果是已经处于激活状态的node, 则比较是否更省
				// 更省则更新
				ExistingOpenNode->Parent = CurrentNode;
				ExistingOpenNode->RunningCost = PossibleG;
				ExistingOpenNode->Action = ConnectedNodes[i]->Action;
			}
		}
	}
	
	return false;
}

bool GOAPPlanner::IsGoal(TMap<STATE_KEY, int>& StartState, TMap<STATE_KEY, int>& CurrentState, TArray<TTuple<STATE_KEY, int, char>>& GoalConditions)
{
	if(GoalConditions.IsEmpty())
	{
		return false;
	}
	
	TSet<STATE_KEY> CheckKeys;
	for(TTuple<STATE_KEY, int, char> GoalCondition : GoalConditions)
	{
		CheckKeys.Add(GoalCondition.Get<0>());
		if(CurrentState.Contains(GoalCondition.Get<0>()) && StartState.Contains(GoalCondition.Get<0>()))
		{
			if(GoalCondition.Get<2>() == '<')
			{
				if(*CurrentState.Find(GoalCondition.Get<0>()) < *StartState.Find(GoalCondition.Get<0>()))
				{
					return false;
				}
			}
			else if(GoalCondition.Get<2>() == '>')
			{
				if(*CurrentState.Find(GoalCondition.Get<0>()) > *StartState.Find(GoalCondition.Get<0>()))
				{
					return false;
				}
			}
			else if(GoalCondition.Get<2>() == '=')
			{
				if(*CurrentState.Find(GoalCondition.Get<0>()) != *StartState.Find(GoalCondition.Get<0>()))
				{
					return false;
				}
			}
		}
	}
	
	for (auto& Pair : CurrentState)
	{
		int* CurrentValue = &Pair.Value;
		if (CheckKeys.Contains(Pair.Key) || !CurrentValue)
			continue;
		
		if (int* val = StartState.Find(Pair.Key))
		{
			if (*CurrentValue != *val)
				return false;
		}
		else if (*CurrentValue > 0)
		{
			return false;
		}
	}
	
	return true;
}

bool GOAPPlanner::SameState(TMap<STATE_KEY, int>& Conditions, TMap<STATE_KEY, int>& State)
{
	if (Conditions.Num() != State.Num())
		return false;
		
	for(TTuple<STATE_KEY, int> Condition : Conditions)
	{
		int* CurrentStateCondition = State.Find(Condition.Key);

		if(CurrentStateCondition)
		{
			if(Condition.Value != *CurrentStateCondition)
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	return true;
}

int GOAPPlanner::NodeHeuristic(TMap<STATE_KEY, int>& StartState, TMap<STATE_KEY, int>& State, TArray<TTuple<STATE_KEY, int, char>>& GoalConditions)
{
	int Heuristic = 0;
	for(TTuple<STATE_KEY, int, char> GoalCondition : GoalConditions)
	{
		if(StartState.Contains(GoalCondition.Get<0>()) && State.Contains(GoalCondition.Get<0>()))
		{
			if(GoalCondition.Get<2>() == '<')
			{
				if(*State.Find(GoalCondition.Get<0>()) < *StartState.Find(GoalCondition.Get<0>()))
				{
					Heuristic++;
				}
			}
			else if(GoalCondition.Get<2>() == '>')
			{
				if(*State.Find(GoalCondition.Get<0>()) > *StartState.Find(GoalCondition.Get<0>()))
				{
					Heuristic++;
				}
			}
			else if(GoalCondition.Get<2>() == '=')
			{
				if(*State.Find(GoalCondition.Get<0>()) != *StartState.Find(GoalCondition.Get<0>()))
				{
					Heuristic++;
				}
			}
		}
	}
	return Heuristic;
}

//---------------------------------------------- YOUR CODE HERE ----------------------------------------------//
TArray<GOAPNode*> GOAPPlanner::Expand(GOAPNode* Node, UGOAPAgentComponent* Agent, TArray<TUniquePtr<GOAPNode>>& NodePool)
{
	TArray<GOAPNode*> ConnectedNodes;

	for (auto* Action: Agent->AvailableActions) {
		if (Action->IsOnCooldown(Agent) || !Action->SetupAction(Agent))
			continue;
	
		if (Action->CheckPreconditions(Agent, Node->State)) 
		{
			NodePool.Add(MakeUnique<GOAPNode>());
			GOAPNode* Neighbor = NodePool.Last().Get();
			
			Neighbor->Action = Action;
			Neighbor->State = Node->State;
			Action->ApplyEffects(Agent, Neighbor->State);
			ConnectedNodes.Add(Neighbor);
		}
	}
	
	return ConnectedNodes;
}