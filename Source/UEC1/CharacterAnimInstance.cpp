// Fill out your copyright notice in the Description page of Project Settings.



#include "GameFramework/Character.h"
#include "KismetAnimationLibrary.h"

#include "CharacterAnimInstance.h"


void UCharacterAnimInstance::NativeInitializeAnimation() {
	Super::NativeInitializeAnimation();
	ACharacter* Character = Cast<ACharacter>(TryGetPawnOwner());
	if (Character)
		Movement = Character->GetCharacterMovement();
}

void UCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds) {
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (!Movement)
		return;
	FVector Velocity = Movement->Velocity;
	FRotator Rotation = Movement->GetOwner()->GetActorRotation();
	Speed = Velocity.Size2D();
	Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, Rotation);
	bIsFalling = Movement->IsFalling();
}