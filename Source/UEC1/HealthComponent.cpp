// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"



// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	// ...
	
}

void UHealthComponent::ApplyDamage(float Amount, AActor* Killer)
{
	if (Health <= 0.f)
		return;

	Health -= Amount;
	if (Health < 0.f)
		Health = 0;

	OnDamaged.Broadcast(Health, MaxHealth);

	if (Health <= 0.f)
		OnDied.Broadcast(Killer);
	
}


