// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Components/ProgressBar.h" 

#include <Entities/Characters/StealthyGuy.h>

#include "InPhaseWidget.generated.h"

/**
 * 
 */
UCLASS()
class G_STEALTH_API UInPhaseWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UProgressBar> BustedLevel;

	virtual void NativeTick(const FGeometry& wtf, float Deltatime) override;
	
private:

	AStealthyGuy* Player;

};
