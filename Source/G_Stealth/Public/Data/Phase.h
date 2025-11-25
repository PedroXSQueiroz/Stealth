// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Phase.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType, Blueprintable)
struct G_STEALTH_API FPhase : public FTableRowBase
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere)

	FString PhaseName;
	
};
