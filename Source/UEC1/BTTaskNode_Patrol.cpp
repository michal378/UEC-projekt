// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_Patrol.h"
#include "EnemyAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyCharacter.h"

EBTNodeResult::Type UBTTaskNode_Patrol::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(OwnerComp.GetAIOwner()->GetPawn());

	if (!Enemy || Enemy->PatrolPoints.Num() == 0)
		return EBTNodeResult::Failed;

	AActor* Point = Enemy->PatrolPoints[Enemy->PatrolIndex];
	if (!Point)
		return EBTNodeResult::Failed;

	OwnerComp.GetBlackboardComponent()->SetValueAsVector(TEXT("PatrolLocation"), Point->GetActorLocation());
	Enemy->PatrolIndex++;
	if (Enemy->PatrolIndex >= Enemy->PatrolPoints.Num())
		Enemy->PatrolIndex = 0;
	return EBTNodeResult::Succeeded;



}

