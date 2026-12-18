// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamaged, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDied, AActor*, Killer);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UEC1_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category ="Health")
	void ApplyDamage(float Amount, AActor* Killer);

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100.f;

	UPROPERTY(VisibleInstanceOnly, Category = "Health")
	float Health = 0.f;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDied OnDied;

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDamaged OnDamaged;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	
};
