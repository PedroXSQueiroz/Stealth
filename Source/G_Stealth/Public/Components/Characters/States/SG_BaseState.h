// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/States/LabCharacterWithLocomotionState.h"
#include "SG_BaseState.generated.h"

/**
 * 
 */
UCLASS()
class G_STEALTH_API USG_BaseState : public ULabCharacterWithLocomotionState
{
	GENERATED_BODY()

public:

	virtual bool CharacterInit(ABaseCharacters* charac) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	int SearchCoverSteps;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float SearchCoverLength;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	bool DebugCoverSearch;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float AsideSearchCoverScale{ 1 };

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float BackOffsetCoverSearch;

	UFUNCTION()
	void ToggleCrouch(const FInputActionValue& actionValue);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float StandingVelocity;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float CrouchedVelocity;

	//void Busted();

	//void Victory(FPlayThroughtData data);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetStanceWeight();

	FTransform FindCover(ACharacter* charac, bool invertForward, float aside, bool& crouchAllowed, bool& standingAllowed, float& distanceToCover);

	FTransform FindCover(FVector actorLocation, FVector forward, FVector startPoint, float height, bool& crouchAllowed, bool& standingAllowed, float& distanceToCover);
	
};
