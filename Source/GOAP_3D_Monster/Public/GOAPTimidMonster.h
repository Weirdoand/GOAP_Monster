// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GOAPAgentInterface.h"
#include "HealthComponent.h"
#include "GameFramework/Character.h"
#include "GOAPTimidMonster.generated.h"

UCLASS()
class GOAP_3D_MONSTER_API AGOAPTimidMonster : public ACharacter, public IGOAPAgentInterface
{
private:
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGOAPTimidMonster();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
public:
	// 攻击距离
	UPROPERTY()
	int32 InAttackRange;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GOAP")
	UGOAPAgentComponent* GOAPAgentComponent;
	// 血量组件
	UPROPERTY()
	UHealthComponent* SelfHealthComponent;
	bool bActionAdded;

	virtual void FillWorldState(TMap<STATE_KEY, int>& OutState) override;
	virtual bool PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals) override;
	
	void AddActions();
};
