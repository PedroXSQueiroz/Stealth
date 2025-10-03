// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Entities/Characters/BaseCharacters.h"
#include "StealthyGuy.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChangeStance, float, weight);

/**
 * 
 */
UCLASS()
class G_STEALTH_API AStealthyGuy : public ABaseCharacters
{
	GENERATED_BODY()

public:

	void ToggleCrouched();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stance")
	float StanceLerpCrouch;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stance")
	float StanceLerpUncrouch;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetStanceWeight();

	//FOnChangeStance OnChangeStance;

	virtual void Tick(float DeltaTime) override;

	bool GetIsCrouched();

protected:
	
	void UpdateStanceWeight(float DeltaTime);

	float StanceWeight{ 1 };

	//FIXME: THIS SHOULD BE GETTED FROM PARENT CLASS CHARACTER
	bool bIsCrouched{ false };
	
};
