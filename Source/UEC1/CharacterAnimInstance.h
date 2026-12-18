// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "CharacterAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class UEC1_API UCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(Transient)
	UCharacterMovementComponent* Movement;
	UPROPERTY (BlueprintReadOnly)
	float Speed = 0.f;
	UPROPERTY(BlueprintReadOnly)
	float Direction = 0.f;
	UPROPERTY(BlueprintReadOnly)
	bool bIsFalling = false;



















};
