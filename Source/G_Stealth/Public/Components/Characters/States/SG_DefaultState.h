// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Components/Characters/States/SG_BaseState.h"

#include "SG_DefaultState.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class G_STEALTH_API USG_DefaultState : public USG_BaseState
{

	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MinDistanceToCover;
	
	virtual bool CharacterInit(ABaseCharacters* charac) override;

	virtual void StatefullTick(AActor* statefullActor, float deltaTime) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Default")
	TSubclassOf<UAnimInstance> DefaultAnimInstance;

};
