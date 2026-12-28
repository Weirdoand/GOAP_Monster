// Fill out your copyright notice in the Description page of Project Settings.


#include "Action/GOAP_DashAttackAction.h"

#include "GOAPAgentComponent.h"


void GOAP_DashAttackAction::Reset()
{
	GOAPAction::Reset();
	
	bIsDashing = false;
	DashTimer = 0.0f;
}

bool GOAP_DashAttackAction::IsActionDone()
{
	return bIsDone;
}

bool GOAP_DashAttackAction::SetupAction(UGOAPAgentComponent* Agent)
{
	if (!Agent || !Agent->GetOwner())
		return false;
	
	AActor* CombatTarget = Agent->GetCombatTarget();
	if (!CombatTarget)
		return false;
	
	int Dist = FVector::Dist2D(CombatTarget->GetActorLocation(), Agent->GetOwner()->GetActorLocation());
	if (Dist < 280.0f)
		return false;
	
	return true;
}

bool GOAP_DashAttackAction::CheckPreconditions(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int> CurrentState)
{
	if (int* val = CurrentState.Find(STATE_KEY::IsTargetDead))
	{
		return *val > 0;
	}
	
	return false;
}

void GOAP_DashAttackAction::ApplyEffects(UGOAPAgentComponent* Agent, TMap<STATE_KEY, int>& SuccessorState)
{
	SuccessorState.Add(STATE_KEY::IsTargetDead, 0);
	SuccessorState.Add(STATE_KEY::HasTarget, 1);
}

bool GOAP_DashAttackAction::Tick(UGOAPAgentComponent* Agent, float DeltaTime)
{
	if (!Target.IsValid() || !Agent)
		return false;
	
	AActor* Owner = Agent->GetOwner();
	if (!Owner)
		return false;
	
	bIsDashing = true;
	DashTimer += DeltaTime;
	
	const FVector OwnerLoc = Agent->GetOwner()->GetActorLocation();
	FVector TargetLoc = Target->GetActorLocation();
	TargetLoc.Z = OwnerLoc.Z;// 只在水平面插值
	
	const float Dist = FVector::Dist2D(OwnerLoc, TargetLoc);
	const float DashSpeed = 1500.0f;
	const float MaxDashTime = 1.0f;
	
	FHitResult Hit;
	if (Dist > 120.0f && DashTimer < MaxDashTime)
	{
		const FVector NextLoc = FMath::VInterpConstantTo(OwnerLoc, TargetLoc, DeltaTime, DashSpeed);
		Owner->SetActorLocation(NextLoc, true, &Hit);// 开启 bSweep 防止穿墙
	}
	
	const float NewDist = FVector::Dist2D(Owner->GetActorLocation(), TargetLoc);
	const bool bHitTarget = (NewDist <= 120.0f) || (Hit.bBlockingHit && Hit.GetActor() == Target.Get());
	
	if (bHitTarget)
	{
		if (UHealthComponent* HpComp = Target->FindComponentByClass<UHealthComponent>())
		{
			HpComp->TakeDamage(40.0f, Owner);
		}
		
		StartCooldown(Agent);
		bIsDashing = false;
		bIsDone = true;
		return true;
	}
	
	if (DashTimer >= MaxDashTime)
	{
		bIsDashing = false;
		bIsDone = true;
		StartCooldown(Agent);
		return true;
	}
	
	return true;
}

bool GOAP_DashAttackAction::RequiresInRange()
{
	return true;
}

void GOAP_DashAttackAction::SetTarget(UGOAPAgentComponent* Agent)
{
	Target = Agent ? Agent->GetCombatTarget() : nullptr;
}

int GOAP_DashAttackAction::RequiredRange()
{
	return 700;
}

float GOAP_DashAttackAction::GetCost(UGOAPAgentComponent* Agent) const
{
	if (!Agent || !Agent->GetOwner() || !Agent->GetCombatTarget())
		return ActionCost;
	
	FVector OwnerLoc = Agent->GetOwner()->GetActorLocation();
	FVector TargetLoc = Agent->GetCombatTarget()->GetActorLocation();
	float Dist = FVector::Dist2D(OwnerLoc, TargetLoc);
	return FMath::Clamp(4.0f - (Dist - 200.0f) / 100.0f, 0.5f, 5.0f);
}

bool GOAP_DashAttackAction::HasValidTarget() const
{
	return GOAPAction::HasValidTarget();
}

FString GOAP_DashAttackAction::GetActionName() const
{
	return TEXT("DashAttack");
}

void GOAP_DashAttackAction::AbortAction(UGOAPAgentComponent* AgentComponent)
{
	GOAPAction::AbortAction(AgentComponent);
	
	bIsDashing = false;
	DashTimer = 0.0f;
}

GOAP_DashAttackAction::GOAP_DashAttackAction()
{
	ActionCost = 2.0f;
	Cooldown = 3.0f;
}

GOAP_DashAttackAction::~GOAP_DashAttackAction()
{
}

bool GOAP_DashAttackAction::CanBeInterrupted() const
{
	return !bIsDashing;
}
