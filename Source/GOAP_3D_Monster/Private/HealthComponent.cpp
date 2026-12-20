// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "Perception/AISense_Damage.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	MaxHealth = FMath::Max(0.0f, MaxHealth);
	CurrentHealth = MaxHealth;
}


void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UHealthComponent::TakeDamage(float Amount, AActor* DamageInstigator)
{
	if (Amount <= 0.0f || IsDead())
		return;
	
	CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.0f, MaxHealth);
	AActor* OwnerActor = GetOwner();
	if (DamageInstigator && OwnerActor)
	{
		UAISense_Damage::ReportDamageEvent(GetWorld(), OwnerActor, DamageInstigator, Amount, DamageInstigator->GetActorLocation(), OwnerActor->GetActorLocation());
	}
	GEngine->AddOnScreenDebugMessage(-1, 5.0, FColor::Blue, FString::Printf(TEXT("TakeDamage: Damage: %f, CurrentHealth: %f."), Amount, CurrentHealth));
}

void UHealthComponent::Heal(float Amount)
{
	if (Amount <= 0.0f || IsDead())
		return;
	
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
}

bool UHealthComponent::IsDead() const
{
	return CurrentHealth <= 0.0f;
}

bool UHealthComponent::IsHealthLow() const
{
	return !IsDead() && CurrentHealth <= MaxHealth * LowHealthRatio;
}

