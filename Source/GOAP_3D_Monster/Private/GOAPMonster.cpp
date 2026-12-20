#include "GOAPMonster.h"

#include "GOAPAgentComponent.h"
#include "GOAPAIController.h"
#include "GOAP_AttackAction.h"
#include "GOAP_FirstAttackAction.h"
#include "GOAP_HealAction.h"
#include "GOAP_InvestigateAction.h"
#include "GOAP_PatrolAction.h"
#include "GOAP_PickUpWeaponAction.h"


FVector AGOAPMonster::GetLastKnownLocation() const
{
	return bHasLastKnownTargetLocation ? LastKnownTargetLocation : FVector::ZeroVector;
}

bool AGOAPMonster::HasLastKnownLocation() const
{
	return bHasLastKnownTargetLocation;
}

void AGOAPMonster::SetLastKnownLocation(const FVector& NewLocation)
{
	LastKnownTargetLocation = NewLocation;
	bHasLastKnownTargetLocation = true;
}

void AGOAPMonster::ClearLastKnownLocation()
{
	bHasLastKnownTargetLocation = false;
	LastKnownTargetLocation = FVector::ZeroVector;
}

AActor* AGOAPMonster::GetCombatTarget() const
{
	return TargetActor;
}

AActor* AGOAPMonster::GetWeaponTarget() const
{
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

void AGOAPMonster::SetCombatTarget(AActor* NewTarget)
{
	TargetActor = NewTarget;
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
	TargetActor = nullptr;
	
	if (!bActionAdded)
	{
		AddActions();
		bActionAdded = true;
	}
	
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
	if (IsSelfLowHealth())
	{
		Goals.Add(MakeTuple(STATE_KEY::HealthLow, 0, '='));
		return Goals;
	}
	
	// 无效对象, 不用获取计划
	if (!TargetActor || IsTargetDead())
	{
		// 存在感激刺激的位置
		if (bHasLastKnownTargetLocation)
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
	
	int hasTarget = TargetActor != nullptr;
	WorldState.Add(STATE_KEY::HasTarget, hasTarget);
	
	int inAttackRange = hasTarget ? FVector::Dist2D(GetActorLocation(), TargetActor->GetActorLocation()) <= InAttackRange : 0;
	WorldState.Add(STATE_KEY::IsTargetInAttackRange, inAttackRange);
	
	int isDead = IsTargetDead();
	WorldState.Add(STATE_KEY::IsTargetDead, isDead);
	
	WorldState.Add(STATE_KEY::IsHungry, 0);
	
	bool isHealthLow = IsSelfLowHealth();
	WorldState.Add(STATE_KEY::HealthLow, isHealthLow);
	
	WorldState.Add(STATE_KEY::HasWeapon, bHasWeapon);
	
	WorldState.Add(STATE_KEY::IsPatrolling, 0);
	
	WorldState.Add(STATE_KEY::NeedInvestigate, bHasLastKnownTargetLocation ? 1 : 0);
	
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
}

bool AGOAPMonster::IsTargetDead() const
{
	if (!TargetActor)
		return true;
	
	const UHealthComponent* TargetHealth = TargetActor->FindComponentByClass<UHealthComponent>();
	// 找不到组件或血量归零表示死亡
	return !TargetHealth || TargetHealth->IsDead();
}

bool AGOAPMonster::IsSelfLowHealth() const
{
	if (!SelfHealthComponent)
		return false;
	
	return SelfHealthComponent->IsHealthLow();
}

bool AGOAPMonster::IsSelfDead() const
{
	if (!SelfHealthComponent)
		return true;
	
	return SelfHealthComponent->IsDead();
}
