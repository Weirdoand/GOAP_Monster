// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISenseConfig_Sight.h"
#include "GOAPAIController.generated.h"

UCLASS()
class GOAP_3D_MONSTER_API AGOAPAIController : public AAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGOAPAIController();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;
	bool IsCheckActor(AActor* Actor);

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	UPROPERTY()
	UAIPerceptionComponent* AIPerceptionComponent;
	UPROPERTY()
	UAISenseConfig_Sight* SightConfig;
	UPROPERTY()
	UAISenseConfig_Damage* DamageConfig;
	
	void OnLoseTargetTimeout();
	FTimerHandle LoseTargetTimerHandle;
	FVector PendingLastKnownLocation = FVector::ZeroVector;
};
