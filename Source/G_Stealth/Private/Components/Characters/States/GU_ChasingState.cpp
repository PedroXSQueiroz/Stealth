// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/States/GU_ChasingState.h"

#include <Kismet/KismetMathLibrary.h>
#include <Components/SkeletalMeshComponent.h>
#include <GameFramework/Character.h>
#include <GameFramework/CharacterMovementComponent.h>

#include <Components/AnimInstance/BaseAnimInstance.h>
#include <Entities/Characters/BaseCharacters.h>
#include <AIController.h>

bool UGU_ChasingState::CharacterInit(ABaseCharacters* charac)
{
	if (Super::CharacterInit(charac)) 
	{
		return true;
	}
	
	return false;
}

bool UGU_ChasingState::CharacterExit(ABaseCharacters* charac)
{
	if (Super::CharacterExit(charac)) 
	{
		UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(charac->GetMesh()->GetAnimInstance());
		animInstance->DesableDesiredForwardRotation();
		
		return true;
	}
	
	return false;
}

void UGU_ChasingState::StatefullTick(AActor* actor, float DeltaTime)
{
	AActor* player = this->GetWorld()->GetFirstPlayerController()->GetPawn();
	
	ACharacter* guardCharac = Cast<ACharacter>(actor);
	//guardCharac->GetCharacterMovement()->bOrientRotationToMovement = false;
	UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(guardCharac->GetMesh()->GetAnimInstance());
	
	
	FVector directionToPlayer = UKismetMathLibrary::GetDirectionUnitVector(actor->GetActorLocation(), player->GetActorLocation());
	directionToPlayer.Normalize();
	FRotator directionToPlayerRot = directionToPlayer.Rotation();
	animInstance->SetDesiredForwardRotation(directionToPlayerRot);
	

	AAIController* controller = Cast<AAIController>(guardCharac->GetController());
	controller->SetFocalPoint(player->GetActorLocation());

	//guardCharac->AddControllerYawInput(directionToPlayerRot.Yaw);
	
	//Super::StatefullTick(actor, DeltaTime);
}

void UGU_ChasingState::StatefullFixedTick(AActor* actor, float DeltaTime)
{
	//Super::StatefullFixedTick(actor, DeltaTime);
}
