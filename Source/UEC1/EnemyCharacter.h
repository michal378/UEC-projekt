// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "Components/SphereComponent.h"

#include "EnemyCharacter.generated.h"

/**
 * 
 */
UCLASS()
class UEC1_API AEnemyCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	AEnemyCharacter();
	UPROPERTY(EditInstanceOnly)
	TArray<AActor*> PatrolPoints;
	int32 PatrolIndex = 0;

protected:
	virtual void NotifyActorBeginOverlap(AActor* Other) override;
	virtual void NotifyActorEndOverlap(AActor* Other) override;
	void DealDamage();

	UPROPERTY(VisibleAnywhere)
	USphereComponent* DamageSphere;
	UPROPERTY(EditDefaultsOnly)
	float Damage = 10.f;
	UPROPERTY(EditDefaultsOnly)
	float DamageDelay = 2.f;
	FTimerHandle DamageTimer;
	UPROPERTY()
	AActor* Target;
};
