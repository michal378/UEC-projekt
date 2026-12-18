// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "EnemyCharacter.h"
#include "PlayerCharacter.h"

AEnemyAIController::AEnemyAIController() {
	BrainComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviorTreeComp"));
	Blackboard = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComp"));
	Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SighConfig"));
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 2000.f;
	SightConfig->PeripheralVisionAngleDegrees = 60.f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	Perception->ConfigureSense(*SightConfig);
	Perception->SetDominantSense(SightConfig->GetSenseImplementation());
	SetPerceptionComponent(*Perception);
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

}


void AEnemyAIController::BeginPlay() {
	Super::BeginPlay();
	Perception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceived);
}
void AEnemyAIController::OnPossess(APawn* InPawn) {
	Super::OnPossess(InPawn);
	RunBehaviorTree(BehaviorTree);
	SetState(EEnemyState::Patrol);
}

void AEnemyAIController::OnTargetPerceived(AActor* Actor, FAIStimulus Stimulus) {
	if (!Cast<APlayerCharacter>(Actor))
		return;
	if (Stimulus.WasSuccessfullySensed())
	{
		GetBlackboardComponent()->SetValueAsObject(TEXT("TargetActor"), Actor);
		SetState(EEnemyState::Combat);
		GetWorldTimerManager().ClearTimer(SearchTimer);
	
	}
	else
	{
		GetBlackboardComponent()->ClearValue(TEXT("TargetActor"));
		GetBlackboardComponent()->SetValueAsVector(TEXT("LastKnownLocation"), Stimulus.StimulusLocation);
		SetState(EEnemyState::Search);
		GetWorldTimerManager().SetTimer(SearchTimer, this, &AEnemyAIController::EndSearch, SearchTime, false);
	}


}



void AEnemyAIController::EndSearch() {
	SetState(EEnemyState::Patrol);
}

void AEnemyAIController::SetState(EEnemyState NewState) {
	GetBlackboardComponent()->SetValueAsEnum(TEXT("CurrentState"), (uint8)NewState);
	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());
	if (NewState == EEnemyState::Combat)
		Enemy->SetSprinting(true);
	else
		Enemy->SetSprinting(false);
}
