// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "Damageable.h"
#include "HealthComponent.h"
#include "CharacterBase.generated.h"

UCLASS()
class UEC1_API ACharacterBase : public ACharacter, public IDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

	virtual void ReceiveDamage_Implementation(float Amount, AActor* Killer) override;

	UPROPERTY(VisibleAnywhere)
	UHealthComponent* HealthComponent;

	void SetSprinting(bool bSprint);

	UPROPERTY(EditDefaultsOnly)
	float WalkSpeed = 300.f;
	UPROPERTY(EditDefaultsOnly)
	float SprintSpeed = 600.f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void Death(AActor* Killer);


};
