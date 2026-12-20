// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GOAPAction.h"
#include "GOAPAgentInterface.h"
#include "HealthComponent.h"
#include "StateMachine.h"
#include "GameFramework/Character.h"
#include "GOAPMonster.generated.h"

UCLASS()
class GOAP_3D_MONSTER_API AGOAPMonster : public ACharacter, public IGOAPAgentInterface
{
public:
	virtual FVector GetLastKnownLocation() const override;
	virtual bool HasLastKnownLocation() const override;
	virtual void SetLastKnownLocation(const FVector& NewLocation) override;
	virtual void ClearLastKnownLocation() override;

	virtual AActor* GetCombatTarget() const override;
	virtual AActor* GetWeaponTarget() const override;
	virtual bool HasWeapon() const override;
	virtual void SetHasWeapon(bool bNewHasWeapon) override;
	virtual void FillWorldState(TMap<STATE_KEY, int>& OutState) override;
	virtual bool PickRoleGoals(TArray<TTuple<STATE_KEY, int, char>>& OutGoals) override;
	virtual void SetCombatTarget(AActor* NewTarget) override;

private:
	GENERATED_BODY()

public:	
	AGOAPMonster();
	~AGOAPMonster();

	virtual void BeginPlay() override;
	
	// 目标对象
	UPROPERTY()
	AActor* TargetActor;
	// 攻击距离
	UPROPERTY()
	int32 InAttackRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* WeaponActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasWeapon = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GOAP")
	UGOAPAgentComponent* GOAPAgentComponent;
	// 血量组件
	UPROPERTY()
	UHealthComponent* SelfHealthComponent;
	UPROPERTY()
	FVector LastKnownTargetLocation = FVector::ZeroVector;
	UPROPERTY()
	bool bHasLastKnownTargetLocation = false;
	
	virtual void Tick(float DeltaTime) override;
	
	TArray<TTuple<STATE_KEY, int, char>> PickGoal();
	TMap<STATE_KEY, int> GetWorldState();

	// 初始化怪物可用动作集
	void AddActions();
	bool bActionAdded = false;
	
	// 目标是否死亡
	bool IsTargetDead() const;
	// 自己是否处于低血量
	bool IsSelfLowHealth() const;
	// 自己是否死亡
	bool IsSelfDead() const;
};
