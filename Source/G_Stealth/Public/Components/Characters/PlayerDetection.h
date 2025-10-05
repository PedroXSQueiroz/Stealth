// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerDetection.generated.h"

UENUM(BlueprintType)
enum class EDetectionStatus : uint8
{
	DEFAULT UMETA(DisplayName = "DEFAULT"),
	SEARCHING UMETA(DisplayName = "SEARCHING"),
	ATTACK UMETA(DisplayName = "ATTACK")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDetectPlayer);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLostDetectionPlayer);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartSearchPlayer);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinishSearchPlayer);

UCLASS( Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class G_STEALTH_API UPlayerDetection : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerDetection();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float SightOfViewDistance;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float SightOfViewAlignment;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float MinDetectionLevel;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	FRuntimeFloatCurve DetectionByDistance;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float DetectionLevelIncrease{ 1 };

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float DetectionLevelDecrease;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	FName SightOfViewOrigin;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	bool DebugSightOfView;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ENEMY_DETECTION")
	float ExitAttackPadding;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintAssignable)
	FOnDetectPlayer OnDetectPlayer;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintAssignable)
	FOnLostDetectionPlayer OnLostDetectionPlayer;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintAssignable)
	FOnStartSearchPlayer OnStartSearchPlayer;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintAssignable)
	FOnFinishSearchPlayer OnFinishSearchPlayer;

	UFUNCTION(BlueprintCallable)
	void LockDecreaseDetection();

	UFUNCTION(BlueprintCallable)
	void UnlockDecreaseDetection();

	UFUNCTION(BlueprintCallable)
	EDetectionStatus GetCurrentDetectionPlayerStatus();

	UFUNCTION(BlueprintCallable)
	FVector GetLastLocation();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	bool DecreaseEnabled{ true };

	UPROPERTY()
	EDetectionStatus CurrentDetectionStatus;

	/*UPROPERTY()
	bool IsTrakingPlayer;

	UPROPERTY()
	bool IsSearchingPlayer;*/

	UPROPERTY()
	float CurrentDetectionLevel;

	UPROPERTY()
	FVector LastLocation;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
