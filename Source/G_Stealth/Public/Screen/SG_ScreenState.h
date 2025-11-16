// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/EntityState.h"
#include "SG_ScreenState.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class G_STEALTH_API USG_ScreenState : public UEntityState
{
	GENERATED_BODY()

public:

	virtual bool Init(AActor* owner, bool first = false) override;
	virtual bool Exit(AActor* actor) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UUserWidget> Screen;

	
};
