// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "HudWidget.generated.h"



class APlayerCharacter;
/**
 * 
 */
UCLASS()
class UEC1_API UHudWidget : public UUserWidget
{
	GENERATED_BODY()


public:
	void Watch(APlayerCharacter* Player);
protected:
	UFUNCTION()
	void HandleHealthChanged(float NewHealth, float MaxHealth);

	UFUNCTION()
	void HandleStaminaChanged(float NewStamina, float MaxStamina);

	UPROPERTY(meta=(BindWidget))
	UProgressBar* HealthBar;
	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;
	
};
