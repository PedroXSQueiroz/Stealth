// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/States/LabCharacterState.h"
#include "SG_EndGameState.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class G_STEALTH_API USG_EndGameState : public ULabCharacterState
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> BustedAnimIdle;

	virtual bool Init(AActor* actor, bool first = false) override;
	
};
