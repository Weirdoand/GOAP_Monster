// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GOAPAction.h"
#include "HealthComponent.h"
#include "StateMachine.h"
#include "GameFramework/Character.h"
#include "GOAPMonster.generated.h"

UCLASS()
class GOAP_3D_MONSTER_API AGOAPMonster : public ACharacter
{
	GENERATED_BODY()
	
public:	
	AGOAPMonster();
	~AGOAPMonster();

	// 定义状态枚举
	enum EMONSTER_STATES
	{
		STATE_NOTHING,
		STATE_IDLE,
		STATE_MOVE,
		STATE_ACTION,
	};

	virtual void BeginPlay() override;
	
	// 目标对象
	UPROPERTY()
	ACharacter* TargetActor;
	// 攻击距离
	UPROPERTY()
	int32 InAttackRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* WeaponActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasWeapon = false;
	
	virtual void Tick(float DeltaTime) override;
	
	// AI控制器
	UPROPERTY()
	AAIController* MonsterAIController;
	
	// 血量组件
	UPROPERTY()
	UHealthComponent* SelfHealthComponent;
	
	// 状态机指针
	StateMachine<EMONSTER_STATES, AGOAPMonster>* ActionStateMachine;
	
	// GOAP动作列表
	TArray<GOAPAction*> AvailableActions;
	TQueue<GOAPAction*> PlannedActions;
	// 记录当前的目标计划
	TArray<TTuple<STATE_KEY, int, char>> CurrentPlanGoals;
	
	TArray<TTuple<STATE_KEY, int, char>> PickGoal();
	TMap<STATE_KEY, int> GetWorldState();
	void DoMoveActor(GOAPAction* CurrentAction);

	// 状态机
	void OnIdleEnter();
	void OnIdleTick(float DeltaTime);
	void OnIdleExit();
	
	void OnMoveEnter();
	void ResetClear();
	void OnMoveTick(float DeltaTime);
	void OnMoveExit();
	
	void OnActionEnter();
	bool CheckTargetInRange(GOAPAction* CurrentAction);
	void OnActionTick(float DeltaTime);
	void OnActionExit();
	
	// 初始化怪物可用动作集
	void AddActions();
	bool bActionAdded = false;
	
	// 目标是否死亡
	bool IsTargetDead() const;
	// 检查目标是否需要变更
	bool CheckAndHandleInterrupt();
	// 自己是否处于低血量
	bool IsSelfLowHealth() const;
	// 自己是否死亡
	bool IsSelfDead() const;
};
