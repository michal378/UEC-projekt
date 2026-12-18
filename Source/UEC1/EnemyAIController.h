// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

#include "EnemyAIController.generated.h"


UENUM(BlueprintType)
enum class EEnemyState : uint8 {
	Patrol,Combat,Search
};


UCLASS()
class UEC1_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UFUNCTION()
	void OnTargetPerceived(AActor* Actor, FAIStimulus Stimulus);
	void SetState(EEnemyState NewState);
	void EndSearch();

	UPROPERTY(EditDefaultsOnly)
	UBehaviorTree* BehaviorTree;

	
	UPROPERTY(VisibleAnywhere)
	UAIPerceptionComponent* Perception;
	UPROPERTY(VisibleAnywhere)
	UAISenseConfig_Sight* SightConfig;
	UPROPERTY(EditDefaultsOnly)
	float SearchTime = 5.f;
	FTimerHandle SearchTimer;





	
};
