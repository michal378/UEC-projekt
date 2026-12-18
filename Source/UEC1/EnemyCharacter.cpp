// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemyAIController.h"
#include "PlayerCharacter.h"
#include "EnemyCharacter.h"

AEnemyCharacter::AEnemyCharacter() {
	AIControllerClass = AEnemyAIController::StaticClass();
	DamageSphere = CreateDefaultSubobject<USphereComponent>(TEXT("DamageSphere"));
	DamageSphere->SetupAttachment(RootComponent);
	DamageSphere->SetSphereRadius(100.f);
	DamageSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}


void AEnemyCharacter::NotifyActorBeginOverlap(AActor* Other) {
	Super::NotifyActorBeginOverlap(Other);
	if (!Cast<APlayerCharacter>(Other))
		return;
	Target = Other;
	GetWorldTimerManager().SetTimer(DamageTimer, this, &AEnemyCharacter::DealDamage, DamageDelay, true);

}

void AEnemyCharacter::NotifyActorEndOverlap(AActor* Other) {
	Super::NotifyActorEndOverlap(Other);
	if (Other != Target)
		return;

	GetWorldTimerManager().ClearTimer(DamageTimer);
}


void AEnemyCharacter::DealDamage() {
	if (Target && Target->Implements<UDamageable>())
		IDamageable::Execute_ReceiveDamage(Target, Damage, this);
}