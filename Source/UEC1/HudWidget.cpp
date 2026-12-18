// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacter.h"

#include "HudWidget.h"




void UHudWidget::Watch(APlayerCharacter* Player) {
	Player->HealthComponent->OnDamaged.AddDynamic(this, &UHudWidget::HandleHealthChanged);
	Player->OnStaminaChanged.AddDynamic(this, &UHudWidget::HandleStaminaChanged);
	HandleHealthChanged(Player->HealthComponent->Health, Player->HealthComponent->MaxHealth);
	HandleStaminaChanged(Player->Stamina, Player -> MaxStamina);
}

void UHudWidget::HandleHealthChanged(float NewHealth, float MaxHealth) {
	HealthBar->SetPercent(NewHealth / MaxHealth);
}

void UHudWidget::HandleStaminaChanged(float NewStamina, float MaxStamina) {
	StaminaBar->SetPercent(NewStamina / MaxStamina);
}