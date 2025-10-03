// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/States/LabCharacterWithLocomotionState.h"
#include "GU_DefaultState.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class G_STEALTH_API UGU_DefaultState : public ULabCharacterState
{
	GENERATED_BODY()

public:

	virtual void StatefullTick(AActor* actor, float DeltaTime) override;

	virtual void StatefullFixedTick(AActor* actor, float DeltaTime) override;
	
};
