// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_MoveToTargetAction.h"

#include "GOAPMonster.h"
#include "Kismet/GameplayStatics.h"

GOAP_MoveToTargetAction::GOAP_MoveToTargetAction()
{
	ActionCost = 1.0f;
}

void GOAP_MoveToTargetAction::Reset()
{
	GOAPAction::Reset();
}

bool GOAP_MoveToTargetAction::IsActionDone()
{
	return false;
}

bool GOAP_MoveToTargetAction::SetupAction(AGOAPMonster* Monster)
{
	return true;
}

// 反向: 检查 "效果" 是否在当前子目标状态里(相关性检查)
bool GOAP_MoveToTargetAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	// IsTargetInAttackRange = 1, 它在当前目标状态里吗?
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetInAttackRange))
		return *val > 0;
	
	return false;
}

// 反向: 把"前提"写入回归后的子目标状态(替换掉效果)
void GOAP_MoveToTargetAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	// 移除我能满足的效果, 加入我的前提作为新子目标
	SuccessorState.Add(STATE_KEY::IsTargetInAttackRange, 0);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_MoveToTargetAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	return true;
}

bool GOAP_MoveToTargetAction::RequiresInRange()
{
	return true;
}

void GOAP_MoveToTargetAction::SetTarget(AGOAPMonster* Monster)
{
	// 找场景中的 PlayerCharacter 作为目标
	Target = Cast<AActor>(UGameplayStatics::GetPlayerCharacter(Monster->GetWorld(), 0));
	
}
