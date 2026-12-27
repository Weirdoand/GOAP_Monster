// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPAIController.h"

#include "GOAPAgentComponent.h"
#include "GOAPMonster.h"
#include "Perception/AIPerceptionComponent.h"


// Sets default values
AGOAPAIController::AGOAPAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	
	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("DamageConfig"));
	
	// 视觉发现半径
	SightConfig->SightRadius = 1200.0f;
	// 视觉丢失半径
	SightConfig->LoseSightRadius = 1500.0f;
	// 视觉扇形的半角
	SightConfig->PeripheralVisionAngleDegrees = 70.0f;
	// 视觉刺激记忆时长
	SightConfig->SetMaxAge(3.0f);
	// 伤害刺激记忆时长
	DamageConfig->SetMaxAge(5.0f);
	
	// 设置阵营, 0: 敌人, 1: 友军, 255: 无阵营/中立
	SetGenericTeamId(FGenericTeamId(1));
	
	// 友军阵营, 过滤
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	// 阵营过滤, 检测敌人
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	// 阵营过滤, 检测中立
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	
	
	// 将视觉感知配置注册进感知组件
	AIPerceptionComponent->ConfigureSense(*SightConfig);
	// 将伤害感知配置注册进感知组件
	AIPerceptionComponent->ConfigureSense(*DamageConfig);
	// 设置"主导感官"为视觉
	AIPerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	// 将创建的感官设置到AAIController自带的PerceptionComponent槽位上
	SetPerceptionComponent(*AIPerceptionComponent);
}

// Called when the game starts or when spawned
void AGOAPAIController::BeginPlay()
{
	Super::BeginPlay();
	
	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AGOAPAIController::OnTargetPerceptionUpdated);
}

// Called every frame
void AGOAPAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

ETeamAttitude::Type AGOAPAIController::GetTeamAttitudeTowards(const AActor& Other) const
{
	const IGenericTeamAgentInterface* TeamInterface = Cast<const IGenericTeamAgentInterface>(&Other);
	if (!TeamInterface)
	{
		if (const APawn* OtherPawn = Cast<const APawn>(&Other))
		{
			TeamInterface = Cast<const IGenericTeamAgentInterface>(OtherPawn->GetController());
		}
	}
	
	if (!TeamInterface)
		return ETeamAttitude::Neutral;
	
	const FGenericTeamId TeamId = TeamInterface->GetGenericTeamId();
	if (TeamId == FGenericTeamId::NoTeam)
		return ETeamAttitude::Neutral;
	
	return TeamId == GetGenericTeamId() ? ETeamAttitude::Friendly : ETeamAttitude::Hostile;
}

bool AGOAPAIController::IsCheckActor(AActor* Actor)
{
	return !IsValid(Actor) || Actor == GetPawn() || Actor->Implements<UGOAPAgentInterface>();
}

void AGOAPAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (IsCheckActor(Actor) || !GetPawn())
		return;
	
	if (UGOAPAgentComponent* AgentComp = GetPawn()->FindComponentByClass<UGOAPAgentComponent>())
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			GetWorldTimerManager().ClearTimer(LoseTargetTimerHandle);
			AgentComp->SetCombatTarget(Actor);
			AgentComp->ClearLastKnownLocation();
		}
		else
		{
			if (AgentComp->GetCombatTarget() != Actor)
				return;
			
			PendingLastKnownLocation = Stimulus.StimulusLocation;
			GetWorldTimerManager().SetTimer
			(
				LoseTargetTimerHandle,
				this,
				&AGOAPAIController::OnLoseTargetTimeout,
				1.5f,
				false
			);
		}
	}
}

void AGOAPAIController::OnLoseTargetTimeout()
{
	if (!GetPawn())
		return;
	
	if (UGOAPAgentComponent* AgentComponent = GetPawn()->FindComponentByClass<UGOAPAgentComponent>())
	{
		TArray<AActor*> Actors;
		AIPerceptionComponent->GetCurrentlyPerceivedActors(nullptr, Actors);
			
		float dist = FLT_MAX;
		AActor* Target = nullptr;
		for (auto& Candidate : Actors)
		{	
			if (IsCheckActor(Candidate))
				continue;
				
			FVector ActorLocation = Candidate->GetActorLocation();
			FVector AILocation = GetPawn()->GetActorLocation();
			float curDis = FVector::Distance(ActorLocation, AILocation); 
			if (dist > curDis)
			{
				dist = curDis;
				Target = Candidate;
			}
		}
			
		if (!Target)
		{
			AgentComponent->SetLastKnownLocation(PendingLastKnownLocation);
		}
		else
			AgentComponent->ClearLastKnownLocation();
			
		AgentComponent->SetCombatTarget(Target);
	}
}

