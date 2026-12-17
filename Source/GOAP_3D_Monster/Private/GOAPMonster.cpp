#include "GOAPMonster.h"

#include "GOAPAgentComponent.h"
#include "GOAP_AttackAction.h"
#include "GOAP_FirstAttackAction.h"
#include "GOAP_HealAction.h"
#include "GOAP_PickUpWeaponAction.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"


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

AGOAPMonster::AGOAPMonster()
{
	PrimaryActorTick.bCanEverTick = true;
	
	GOAPAgentComponent = CreateDefaultSubobject<UGOAPAgentComponent>(TEXT("GOAPAgentComponent"));
	SelfHealthComponent = nullptr;
}

AGOAPMonster::~AGOAPMonster()
{
}

void AGOAPMonster::BeginPlay()
{
	Super::BeginPlay();
	
	InAttackRange = 150.0f;
	TargetActor = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	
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
	
	// 无效对象, 不用获取计划
	if (!IsSelfLowHealth() && (!TargetActor || IsTargetDead()))
		return Goals;
	
	// 如果血量少, 优先回血
	if (IsSelfLowHealth())
	{
		Goals.Add(MakeTuple(STATE_KEY::HealthLow, 0, '='));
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



