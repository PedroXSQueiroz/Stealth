// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Characters/States/SG_BaseState.h"
#include "SG_CoveredState.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class G_STEALTH_API USG_CoveredState : public USG_BaseState
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	bool InvertForward;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float DistanceFromWall;

	/*UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float StandingVelocity;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float CrouchedVelocity;*/

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float TangentCoverSearchDistance;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	float MinDotProductToExit;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	UAnimSequence* LookingRightCornerStanding;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	bool LookingRightCornerStandingInvert;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	UAnimSequence* LookingRightCornerCrouched;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	bool LookingRightCornerCrouchedInvert;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	UAnimSequence* LookingLeftCornerStanding;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	bool LookingLeftCornerStandingInvert;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	UAnimSequence* LookingLeftCornerCrouched;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	bool LookingLeftCornerCrouchedInvert;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	float CameraLookingAtCornerOffset;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover|Corner")
	float CameraLookingAtCornerOffsetVelocity{ 1 };

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool GetIsLookinAtRightCorner();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool GetIsLookinAtLeftCorner();

	virtual bool CharacterInit(ABaseCharacters* charac) override;

	virtual bool CharacterExit(ABaseCharacters* charac) override;

	virtual void StatefullTick(AActor* actor, float DeltaTime) override;

	USG_CoveredState* WithInitialLocation(FTransform initialLocation);

	bool Cover();

	virtual void ApplyMovement(FVector2D movement) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cover")
	TSubclassOf<UAnimInstance> CoverAnimInstance;

	UFUNCTION()
	void ResetDeviationLerp();

	UFUNCTION()
	void EvalluateCoverOnChangeStance(float stanceWeight);

	UFUNCTION(BlueprintCallable)
	bool LastTurnToRight();

	UFUNCTION(BlueprintCallable)
	bool GetIsLookingAtRightCorner();

	UFUNCTION(BlueprintCallable)
	bool GetIsLookingAtLeftCorner();

private:

	UPROPERTY()
	bool Ready;

	UPROPERTY()
	FVector WallNormal;

	UPROPERTY()
	FTransform OriginalBodyRelativeTransform;

	UPROPERTY()
	USceneComponent* OriginalCameraArmParent;

	UPROPERTY()
	FTransform OriginalCameraArmTransform;

	UPROPERTY()
	float PreviewsDeviationLerp;

	UPROPERTY()
	bool LookingAtRightCorner;

	UPROPERTY()
	bool LookingAtLeftCorner;

	UPROPERTY()
	bool StandingAllowed;

	UPROPERTY()
	bool CrouchingAllowed;

	UPROPERTY()
	float RightMovementControlInput;

	UPROPERTY()
	bool StateReady;
	
};
