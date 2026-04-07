// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Entities/Characters/BaseCharacters.h"
#include "Guard.h"

#include "StealthyGuy.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChangeStance, float, weight);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGetArrested);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinishLevel);

USTRUCT(BlueprintType)
struct FDetectionTarget
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FName SocketName;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float DetectionFactor;

};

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

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Detection")
	TArray<FDetectionTarget> DetectionTargets;

	void RegisterAttackingGuard(AGuard* guard);

	void UnregisterAttackingGuard(AGuard* guard);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Detection")
	FOnGetArrested OnGetArrested;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Detection")
	FOnFinishLevel OnFinishLevel;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Detection")
	float ArrestDecrease{ 0.5 };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Detection")
	FRuntimeFloatCurve DetectionByDistance;

	float GetArrestLevel();

	UFUNCTION(BlueprintCallable)
	void FinishLevel();

	UFUNCTION(BlueprintCallable)
	void AddKey(FName keyName);

	UFUNCTION(BlueprintCallable)
	bool HasKey(FName keyName);

protected:
	
	void UpdateStanceWeight(float DeltaTime); 

	void UpdateArrestedLevel(float DeltaTime);

	UPROPERTY()
	float StanceWeight{ 1 };

	UPROPERTY()
	//FIXME: THIS SHOULD BE GETTED FROM PARENT CLASS CHARACTER
	bool bIsStealthyCrouched{ false };

	UPROPERTY()
	float ArrestLevel;

	UPROPERTY()
	TArray<AGuard*> AttackingGuards;

	UPROPERTY()
	TArray<FName> Keys;
	
};
