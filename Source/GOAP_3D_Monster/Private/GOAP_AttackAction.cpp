// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAP_AttackAction.h"

#include "GOAPMonster.h"
#include "Kismet/GameplayStatics.h"

int GOAP_AttackAction::RequiredRange()
{
	return 150;
}

bool GOAP_AttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_AttackAction::SetupAction(AGOAPMonster* Monster)
{
	return Monster->TargetActor != nullptr;
}

bool GOAP_AttackAction::CheckPreconditions(AGOAPMonster* Monster, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	return false;
}

void GOAP_AttackAction::ApplyEffects(AGOAPMonster* Monster, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasWeapon, 1);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_AttackAction::Tick(AGOAPMonster* Monster, float DeltaTime)
{
	if (AttackInterval < 1.0f)
	{
		AttackInterval += DeltaTime;
		return true;
	}
	else if (!Target)
	{
		return false;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("GOAP_ATTACKACTION"));
	
	UHealthComponent* hp = Target->FindComponentByClass<UHealthComponent>();
	if (!hp)
	{
		return false;
	}
	
	hp->TakeDamage(30);
	
	AttackInterval = 0;
	if (hp->IsDead())
	{
		bIsDone = true;
	}
	
	return true;
}

bool GOAP_AttackAction::RequiresInRange()
{
	return true;
}

void GOAP_AttackAction::SetTarget(AGOAPMonster* Monster)
{
	Target = Cast<AActor>(UGameplayStatics::GetPlayerCharacter(Monster->GetWorld(), 0));
}

void GOAP_AttackAction::Reset()
{
	GOAPAction::Reset();
	AttackInterval = 1.0f;
}

GOAP_AttackAction::GOAP_AttackAction()
{
	ActionCost = 1.0f;
}
