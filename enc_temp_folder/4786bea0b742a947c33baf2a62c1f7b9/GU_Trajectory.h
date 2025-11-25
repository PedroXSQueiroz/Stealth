// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SplineComponent.h"

#include <UnrealEdGlobals.h>
#include "UnrealEd.h" 
#include "SplineComponentVisualizer.h"

#include "GU_Trajectory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWatchFinish);

USTRUCT(BlueprintType)
struct FPatrolWatchData {
	
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float YawDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Duration;
};

USTRUCT(BlueprintType)
struct FPointPatrolData 
{
	GENERATED_BODY()

public:

	FPointPatrolData(float distanceOnSpline = 0, TArray<FPatrolWatchData> watches = TArray<FPatrolWatchData>()) 
		:	DistanceOnSpline(distanceOnSpline),
			Watches(watches)
		{};
	//FIXME: the idea is this property not been visible in editor, but wihtout EditAnywhere the property is been discarted by GC
	UPROPERTY(EditAnywhere, SaveGame)
	float DistanceOnSpline;

	//FIXME: the idea is this property not been visible in editor, but wihtout EditAnywhere the property is been discarted by GC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame)
	TArray<FPatrolWatchData> Watches;
};


/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class G_STEALTH_API UGU_Trajectory : public USplineComponent
{
	GENERATED_BODY()

public:

	UGU_Trajectory();

	virtual void BeginPlay() override;

	//FIXME: the idea is this property not been visible in editor, but wihtout EditAnywhere the property is been discarted by GC
	UPROPERTY(EditAnywhere, SaveGame)
	TArray<FPointPatrolData> PatrolPoints;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Points")
	bool Debug;

	UFUNCTION(BlueprintCallable)
	void NextPatrolPoint();

	UFUNCTION(BlueprintCallable)
	FVector GetCurrentPatrolPointLocation();
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void DebugPatrolPoints();
	
	TSharedPtr< FSplineComponentVisualizer > SplineVisualiser;

	UFUNCTION(BlueprintCallable)
	bool Watch();

	UFUNCTION(BlueprintCallable)
	void NextWatch();

	UFUNCTION(BlueprintCallable)
	void ResetWatch();

	UFUNCTION()
	void FinishWatch();

	UPROPERTY(BlueprintAssignable)
	FOnWatchFinish OnFinishWatch;

	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Points")
	FPointPatrolData SelectedPatrolPoint;

#if WITH_EDITOR
	

	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	void UpdateSeletedPatrolPoint();

protected:
	
	void SyncPoints();

#endif

	UPROPERTY()
	int CurrentPointIndex{ 0 };

	UPROPERTY()
	int CurrentWatchIndex{ 0 };

	UPROPERTY()
	FTimerHandle WatchFinishHandle;

};
