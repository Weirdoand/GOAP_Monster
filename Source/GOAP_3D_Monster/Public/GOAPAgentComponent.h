// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GOAPAction.h"
#include "HealthComponent.h"
#include "StateMachine.h"
#include "GOAPAgentInterface.h"
#include "Components/ActorComponent.h"
#include "GOAPAgentComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GOAP_3D_MONSTER_API UGOAPAgentComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UGOAPAgentComponent();
	~UGOAPAgentComponent();
	
	// AI控制器
	UPROPERTY(VisibleAnywhere)
	AAIController* AgentAIController;
	// 血量组件
	UPROPERTY(VisibleAnywhere)
	UHealthComponent* SelfHealthComponent;
	UPROPERTY()
	AActor* CombatTarget = nullptr;
	UPROPERTY()
	FVector LastKnownTargetLocation = FVector::ZeroVector;
	UPROPERTY()
	bool bHasLastKnownTargetLocation = false;
	UPROPERTY(EditAnywhere, Category = "GOAP|Replan", meta = (ClampMin = "0.0"))
	float ReplanInterval = 0.3f;
	UPROPERTY(EditAnywhere, Category = "GOAP|Replan", meta = (ClampMin = "0.0"))
	float ReplanCostThreshold = 0.5f;
	float ReplanTimer = 0.0f;
	
	// 定义状态枚举
	enum EAGENT_STATES
	{
		STATE_NOTHING,
		STATE_IDLE,
		STATE_MOVE,
		STATE_ACTION,
	};
	
	// 状态机指针
	StateMachine<EAGENT_STATES, UGOAPAgentComponent>* ActionStateMachine;
	
	// GOAP动作列表
	TArray<GOAPAction*> AvailableActions;
	TArray<GOAPAction*> PlannedActions;
	// 记录当前的目标计划
	TArray<TTuple<STATE_KEY, int, char>> CurrentPlanGoals;

	// 状态机
#pragma region FSM 
	void OnIdleEnter();
	void OnIdleTick(float DeltaTime);
	void OnIdleExit();
	
	void OnMoveEnter();
	void OnMoveTick(float DeltaTime);
	void OnMoveExit();
	
	void OnActionEnter();
	void OnActionTick(float DeltaTime);
	void OnActionExit();
#pragma endregion
	
#pragma region 对象信息
	// 对象
	void SetCombatTarget(AActor* Actor);
	// 获取角色
	AActor* GetCombatTarget() const;
	// 获取对象接口
	IGOAPAgentInterface* GetAgentInterface() const;
	
	// 属性
	// 目标是否死亡
	bool IsTargetDead() const;
	// 自己是否死亡
	bool IsSelfDead() const;
	// 自己是否处于低血量
	bool IsSelfLowHealth() const;
	
	// 获取武器
	AActor* GetWeaponTarget() const;
	void SetHasWeapon(bool bNewWeapon);
#pragma endregion
	
	void ResetClear();
	// 检查目标是否需要变更
	bool CheckAndHandleInterrupt();
	void DoMoveActor(GOAPAction* CurrentAction);
	bool CheckTargetInRange(GOAPAction* CurrentAction);
	void AddAction(GOAPAction* Action);
	void ClearActions();
	bool ShouldReplanForBetterPath(float DeltaTime);

#pragma region 记忆相关
	FVector GetLastKnownLocation() const;
	bool HasLastKnownLocation() const;
	void SetLastKnownLocation(const FVector& NewLocation);
	void ClearLastKnownLocation();
#pragma endregion
	
#pragma region 调试开关
	UPROPERTY(EditAnywhere, Category = "GOAP|Debug")
	bool bShowGOAPDebug = true;
	
	FString StateToString(EAGENT_STATES State);
	FString StateKeyToString(STATE_KEY State);
	void DrawDebugInfo();
#pragma endregion

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
