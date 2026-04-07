// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "HudWithInteractionLabel.generated.h"

/**
 * 
 */
UINTERFACE()
class UHudWithInteractionLabel : public UInterface
{
	GENERATED_BODY()
};

class LAB_INTERACTION_API IHudWithInteractionLabel
{
	GENERATED_BODY()

public:

	virtual void SetInteractionLabelText(const FString label) PURE_VIRTUAL(TEXT("NOT IMPLEMENTED YET"));

	virtual void DismissInteractionLabelText() PURE_VIRTUAL(TEXT("NOT IMPLEMENTED YET"));
};
