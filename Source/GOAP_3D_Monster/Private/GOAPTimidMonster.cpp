// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPTimidMonster.h"

#include "GOAPAgentComponent.h"
#include "GOAPAIController.h"
#include "Action/GOAP_FirstAttackAction.h"
#include "Action/GOAP_FleeAction.h"
#include "Action/GOAP_InvestigateAction.h"
#include "Action/GOAP_PatrolAction.h"


// Sets default values
AGOAPTimidMonster::AGOAPTimidMonster()
{
	PrimaryActorTick.bCanEverTick = true;
	
	AIControllerClass = AGOAPAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	GOAPAgentComponent = CreateDefaultSubobject<UGOAPAgentComponent>(TEXT("GOAPAgentComponent")); 
	
	SelfHealthComponent = nullptr;
}

// Called when the game starts or when spawned
void AGOAPTimidMonster::BeginPlay()
{
	Super::BeginPlay();
	
	SelfHealthComponent = FindComponentByClass<UHealthComponent>();
	InAttackRange = 150.0f;
	
	AddActions();
}

// Called every frame
void AGOAPTimidMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AGOAPTimidMonster::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AGOAPTimidMonster::FillWorldState(TMap<STATE_KEY, int>& OutState)
{
	int hasTarget = GOAPAgentComponent->GetCombatTarget() != nullptr;
	OutState.Add(STATE_KEY::HasTarget, hasTarget);
	
	int inAttackRange = hasTarget ? FVector::Dist2D(GetActorLocation(), GOAPAgentComponent->CombatTarget->GetActorLocation()) <= InAttackRange : 0;
	OutState.Add(STATE_KEY::IsTargetInAttackRange, inAttackRange);
	
	OutState.Add(STATE_KEY::IsTargetDead, GOAPAgentComponent->IsTargetDead());
	OutState.Add(STATE_KEY::HealthLow, GOAPAgentComponent->IsSelfLowHealth());
	OutState.Add(STATE_KEY::HasWeapon, 0);
	OutState.Add(STATE_KEY::IsPatrolling, 0);
	OutState.Add(STATE_KEY::NeedInvestigate, GOAPAgentComponent->bHasLastKnownTargetLocation ? 1 : 0);
	OutState.Add(STATE_KEY::IsSafe, 0);
}

bool AGOAPTimidMonster::PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals)
{
	const bool bHasAliveTarget = IsValid(GOAPAgentComponent->CombatTarget) && 
		!GOAPAgentComponent->IsTargetDead();
	
	// 如果血量少, 优先回血
	if (GOAPAgentComponent->IsSelfLowHealth() && bHasAliveTarget)
	{
		OutGoals.Add(MakeTuple(STATE_KEY::IsSafe, 1, '='));
	}
	else if (!bHasAliveTarget)
	{
		// 存在感激刺激的位置
		if (GOAPAgentComponent->bHasLastKnownTargetLocation && 
			!GOAPAgentComponent->IsSelfLowHealth())
		{
			OutGoals.Add(MakeTuple(STATE_KEY::NeedInvestigate, 0, '='));
		}
		else
		{
			OutGoals.Add(MakeTuple(STATE_KEY::IsPatrolling, 1, '='));
		}
	}
	else
	{
		OutGoals.Add(MakeTuple(STATE_KEY::IsTargetDead, 1, '='));
	}
	
	return true;
}

void AGOAPTimidMonster::AddActions()
{
	GOAPAgentComponent->AddAction(new GOAP_PatrolAction());
	GOAPAgentComponent->AddAction(new GOAP_InvestigateAction());
	GOAPAgentComponent->AddAction(new GOAP_FirstAttackAction());
	GOAPAgentComponent->AddAction(new GOAP_FleeAction());
}

