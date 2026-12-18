// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

APlayerCharacter::APlayerCharacter() {

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraBoom);
	bUseControllerRotationYaw = true;
}

	void APlayerCharacter::NotifyControllerChanged() {
		Super::NotifyControllerChanged();
		auto* PC = Cast<APlayerController>(GetController());
		auto* Input = PC ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()):nullptr;
		if (Input)
			Input->AddMappingContext(Context, 0);
		
		if (PC) {
			PC->bShowMouseCursor = false;
			PC->SetInputMode(FInputModeGameOnly());
		}
	}

	void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
		Super::SetupPlayerInputComponent(PlayerInputComponent);
		auto* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
		EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::Jump);
		EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopJumping);
		EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &APlayerCharacter::StartSprint);
		EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopSprint);
	}

	void APlayerCharacter::Move(const FInputActionValue& Value) {
		const FVector2D Axis = Value.Get<FVector2D>();
		AddMovementInput(GetActorForwardVector(), Axis.Y);
		AddMovementInput(GetActorRightVector(), Axis.X);
	}

	void APlayerCharacter::Look(const FInputActionValue& Value) {
		const FVector2D Axis = Value.Get<FVector2D>();
		AddControllerYawInput (Axis.X);
		AddControllerPitchInput(Axis.Y);
	}


	void APlayerCharacter::StartSprint() {
		if (Stamina < 0)
			Stamina = 0;
		if (Stamina <= 0)
			return;
		bSprint = true;
		SetSprinting(true);
	}

	void APlayerCharacter::StopSprint() {
		bSprint = false;
		SetSprinting(false);
	}


	void APlayerCharacter::BeginPlay() {
		Super::BeginPlay();
		Stamina = MaxStamina;
		GetWorldTimerManager().SetTimer(StaminaTimer, this, &APlayerCharacter::UpdateStamina, 0.1f, true);

	
			HUD = CreateWidget<UHudWidget>(GetWorld(), HUDClass);
			HUD->AddToViewport();
			HUD->Watch(this);
		

	}

	void APlayerCharacter::UpdateStamina() {
		if (!bSprint) {
			Stamina += StaminaGain;
			if (Stamina >= 100.f)
				Stamina = 100.f;

		}
		if (bSprint) {
			Stamina -= StaminaLoss;
			if (Stamina <= 0.f) {
				Stamina = 0.f;
				StopSprint();
			}
		}
		OnStaminaChanged.Broadcast(Stamina, MaxStamina);
	}

	void APlayerCharacter::Death(AActor* Killer) {
		Super::Death(Killer);
		HUD->RemoveFromParent();
		UUserWidget* Screen = CreateWidget<UUserWidget>(GetWorld(), DeathClass);
		Screen->AddToViewport();
		APlayerController* PC = Cast<APlayerController>(GetController());
		PC->bShowMouseCursor = true;
		PC->SetInputMode(FInputModeUIOnly());
	}