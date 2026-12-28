#include "GOAPMonster.h"

#include "GOAPAgentComponent.h"
#include "GOAPAIController.h"
#include "Action/GOAP_AttackAction.h"
#include "Action/GOAP_DashAttackAction.h"
#include "Action/GOAP_FirstAttackAction.h"
#include "Action/GOAP_HealAction.h"
#include "Action/GOAP_HeavyAttackAction.h"
#include "Action/GOAP_InvestigateAction.h"
#include "Action/GOAP_PatrolAction.h"
#include "Action/GOAP_PickUpWeaponAction.h"

AActor* AGOAPMonster::GetWeaponTarget() const
{
	if (!IsValid(WeaponActor) || 
		WeaponActor->IsHidden() || 
		WeaponActor->GetAttachParentActor() != nullptr)
	{
		return nullptr;
	}
	
	return WeaponActor;
}

bool AGOAPMonster::HasWeapon() const
{
	return bHasWeapon;
}

void AGOAPMonster::SetHasWeapon(bool bNewHasWeapon)
{
	bHasWeapon = bNewHasWeapon;
	if (bHasWeapon)
	{
		InAttackRange = 150.0f;
	}
}

void AGOAPMonster::FillWorldState(TMap<STATE_KEY, int>& OutState)
{
	OutState = GetWorldState();
}

bool AGOAPMonster::PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals)
{
	OutGoals = PickGoal();
	return OutGoals.Num() > 0;
}

AGOAPMonster::AGOAPMonster()
{
	PrimaryActorTick.bCanEverTick = true;
	
	GOAPAgentComponent = CreateDefaultSubobject<UGOAPAgentComponent>(TEXT("GOAPAgentComponent"));
	SelfHealthComponent = nullptr;
	AIControllerClass = AGOAPAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

AGOAPMonster::~AGOAPMonster()
{
}

void AGOAPMonster::BeginPlay()
{
	Super::BeginPlay();
	
	InAttackRange = 150.0f;
	GOAPAgentComponent->CombatTarget = nullptr;
	
	AddActions();
	
	SelfHealthComponent = FindComponentByClass<UHealthComponent>();
}

void AGOAPMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

TArray<TTuple<STATE_KEY, int, char>> AGOAPMonster::PickGoal()
{
	TArray<TTuple<STATE_KEY, int, char>> Goals;
	
	// 如果血量少, 优先回血
	if (GOAPAgentComponent->IsSelfLowHealth())
	{
		Goals.Add(MakeTuple(STATE_KEY::HealthLow, 0, '='));
		return Goals;
	}
	
	// 无效对象, 不用获取计划
	if (!GOAPAgentComponent->CombatTarget || GOAPAgentComponent->IsTargetDead())
	{
		// 存在感激刺激的位置
		if (GOAPAgentComponent->bHasLastKnownTargetLocation)
		{
			Goals.Add(MakeTuple(STATE_KEY::NeedInvestigate, 0, '='));
		}
		else
		{
			Goals.Add(MakeTuple(STATE_KEY::IsPatrolling, 1, '='));
		}
		
		return Goals;
	}
	
	// Goals.Add(MakeTuple(STATE_KEY::IsTargetInAttackRange, 1, '='));
	Goals.Add(MakeTuple(STATE_KEY::IsTargetDead, 1, '='));
	return Goals;
}

TMap<STATE_KEY, int> AGOAPMonster::GetWorldState()
{
	TMap<STATE_KEY, int> WorldState;
	
	int hasTarget = GOAPAgentComponent->GetCombatTarget() != nullptr;
	WorldState.Add(STATE_KEY::HasTarget, hasTarget);
	
	int inAttackRange = hasTarget ? FVector::Dist2D(GetActorLocation(), GOAPAgentComponent->CombatTarget->GetActorLocation()) <= InAttackRange : 0;
	WorldState.Add(STATE_KEY::IsTargetInAttackRange, inAttackRange);
	
	int isDead = GOAPAgentComponent->IsTargetDead();
	WorldState.Add(STATE_KEY::IsTargetDead, isDead);
	
	WorldState.Add(STATE_KEY::IsHungry, 0);
	
	bool isHealthLow = GOAPAgentComponent->IsSelfLowHealth();
	WorldState.Add(STATE_KEY::HealthLow, isHealthLow);
	
	WorldState.Add(STATE_KEY::HasWeapon, bHasWeapon);
	
	WorldState.Add(STATE_KEY::IsPatrolling, 0);
	
	WorldState.Add(STATE_KEY::NeedInvestigate, GOAPAgentComponent->bHasLastKnownTargetLocation ? 1 : 0);
	
	return WorldState;
}

void AGOAPMonster::AddActions()
{
	if (!GOAPAgentComponent)
		return;
	
	GOAPAgentComponent->AddAction(new GOAP_AttackAction());
	GOAPAgentComponent->AddAction(new GOAP_PickUpWeaponAction());
	GOAPAgentComponent->AddAction(new GOAP_FirstAttackAction());
	GOAPAgentComponent->AddAction(new GOAP_HealAction());
	GOAPAgentComponent->AddAction(new GOAP_PatrolAction());
	GOAPAgentComponent->AddAction(new GOAP_InvestigateAction);
	GOAPAgentComponent->AddAction(new GOAP_HeavyAttackAction());
	GOAPAgentComponent->AddAction(new GOAP_DashAttackAction());
}
