// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/States/SG_EndGameState.h"

#include "GameFramework/Character.h"

bool USG_EndGameState::Init(AActor* actor, bool first)
{
	if (Super::Init(actor, first)) 
	{
		ACharacter* character = Cast<ACharacter>(actor);
		UAnimInstance* characAnimInstance = character->GetMesh()->GetAnimInstance();
		characAnimInstance->LinkAnimClassLayers(this->BustedAnimIdle);

	}
	
	return false;
}
