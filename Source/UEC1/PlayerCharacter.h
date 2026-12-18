// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "HudWidget.h"


#include "PlayerCharacter.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, NewStamina, float, MaxStamina);

/**
 * 
 */
UCLASS()
class UEC1_API APlayerCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	UPROPERTY(BlueprintAssignable)
	FOnStaminaChanged OnStaminaChanged;
	UPROPERTY(EditDefaultsOnly)
	float MaxStamina = 100.f;
	UPROPERTY(VisibleInstanceOnly)
	float Stamina = 0.f;
	UPROPERTY(EditDefaultsOnly)
	float StaminaLoss = 3.f;
	UPROPERTY(EditDefaultsOnly)
	float StaminaGain = 2.f;











protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	virtual void NotifyControllerChanged() override;

	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	void StartSprint();

	void StopSprint();

	UPROPERTY(EditDefaultsOnly)
	UInputMappingContext* Context;
	UPROPERTY(EditDefaultsOnly)
	UInputAction* MoveAction;
	UPROPERTY(EditDefaultsOnly)
	UInputAction* LookAction;
	UPROPERTY(EditDefaultsOnly)
	UInputAction* JumpAction;
	UPROPERTY(EditDefaultsOnly)
	UInputAction* SprintAction;
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UHudWidget> HUDClass;
	UPROPERTY()
	UHudWidget* HUD;

	virtual void BeginPlay() override;
	void UpdateStamina();
	FTimerHandle StaminaTimer;
	bool bSprint = false;

	virtual void Death(AActor* Killer) override;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> DeathClass;




};
