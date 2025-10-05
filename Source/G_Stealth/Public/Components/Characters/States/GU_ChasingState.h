// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/States/LabCharacterWithLocomotionState.h"
#include "GU_ChasingState.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class G_STEALTH_API UGU_ChasingState : public ULabCharacterState
{
	GENERATED_BODY()

public:

	virtual bool CharacterInit(ABaseCharacters* charac) override;

	virtual bool CharacterExit(ABaseCharacters* charac) override;

	virtual void StatefullTick(AActor* actor, float DeltaTime) override;

	virtual void StatefullFixedTick(AActor* actor, float DeltaTime) override;
	
};
