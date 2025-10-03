// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AI_GU_Controller.generated.h"

/**
 * 
 */
UCLASS()
class G_STEALTH_API AAI_GU_Controller : public AAIController
{
	GENERATED_BODY()

public:

	FRotator SmoothTargetRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SmoothFocusInterpSpeed = 30.0f;

	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;
	
};
