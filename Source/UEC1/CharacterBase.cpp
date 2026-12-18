// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
ACharacterBase::ACharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));

}

// Called when the game starts or when spawned
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	HealthComponent->OnDied.AddDynamic(this, &ACharacterBase::Death);

	SetSprinting(false);
	
}

void ACharacterBase::ReceiveDamage_Implementation(float Amount, AActor* Killer) {
	HealthComponent->ApplyDamage(Amount, Killer);
}
void ACharacterBase::Death(AActor* Killer) {
	GetCharacterMovement()->DisableMovement();
}

void ACharacterBase::SetSprinting(bool bSprint) {
	GetCharacterMovement()->MaxWalkSpeed = bSprint ? SprintSpeed : WalkSpeed;
}
