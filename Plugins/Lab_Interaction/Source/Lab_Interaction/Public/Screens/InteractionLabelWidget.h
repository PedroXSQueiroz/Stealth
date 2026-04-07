// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractionLabelWidget.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class LAB_INTERACTION_API UInteractionLabelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void SetInteractionLabelContent(const FString& content);

protected:
	virtual void SetInteractionLabelContent_Implementation(const FString& Content);
	
};
