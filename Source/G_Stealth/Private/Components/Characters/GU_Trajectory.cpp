// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/GU_Trajectory.h"

#include <SplineComponentVisualizer.h>

#include <Gameframework/Character.h>
#include <AIController.h>

#include <Components/Characters/PlayerDetection.h>

#include <Components/AnimInstance/BaseAnimInstance.h>

#pragma optimize("", off)
UGU_Trajectory::UGU_Trajectory()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	bTickInEditor = true;
}

void UGU_Trajectory::BeginPlay()
{
	this->DetachFromParent(true);

	UPlayerDetection* detection = Cast<UPlayerDetection>( this->GetOwner()->GetComponentByClass(UPlayerDetection::StaticClass()) );
	detection->OnDetectPlayer.AddDynamic(this, &UGU_Trajectory::FinishWatch);
	detection->OnStartSearchPlayer.AddDynamic(this, &UGU_Trajectory::FinishWatch);

	this->SyncPoints();
}

void UGU_Trajectory::NextPatrolPoint()
{
	this->CurrentPointIndex++;

	if (this->CurrentPointIndex >= this->GetNumberOfSplinePoints()) 
	{
		this->CurrentPointIndex = 0;
	}
}

FVector UGU_Trajectory::GetCurrentPatrolPointLocation()
{
	return this->GetSplinePointAt(this->CurrentPointIndex, ESplineCoordinateSpace::Type::World).Position;
}

void UGU_Trajectory::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);	

#if WITH_EDITOR
	this->SyncPoints();
	this->UpdateSeletedPatrolPoint();
#endif

	if (this->Debug)
	{
		DebugPatrolPoints();
	}
}

void UGU_Trajectory::DebugPatrolPoints()
{
	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		int pointsCount = this->GetNumberOfSplinePoints();

		for (int point = 0; point < pointsCount; point++)
		{
			DrawDebugSphere(
				this->GetWorld(),
				this->GetSplinePointAt(point, ESplineCoordinateSpace::Type::World).Position,
				6,
				6,
				FColor::Red
			);
		}

		FString currentPatrolDebug = FString::Printf(TEXT("Patrol: %i, Watch: %i"), this->CurrentPointIndex, this->CurrentWatchIndex);

		DrawDebugString(
			GetWorld(),
			this->GetOwner()->GetActorLocation(),
			currentPatrolDebug,
			NULL,
			FColor::Yellow,
			0
		);
	}
}

bool UGU_Trajectory::Watch()
{
	if (	this->CurrentPointIndex >= this->PatrolPoints.Num()
		||	this->CurrentWatchIndex >= this->PatrolPoints[this->CurrentPointIndex].Watches.Num()) 
	{
		return false;
	}
	
	FPatrolWatchData watch = this->PatrolPoints[this->CurrentPointIndex].Watches[this->CurrentWatchIndex];

	this->GetWorld()->GetTimerManager().SetTimer(
		WatchFinishHandle,
		this,
		&UGU_Trajectory::NextWatch,
		watch.Duration,
		false
	);

	ACharacter* guardCharac = Cast<ACharacter>(this->GetOwner());
	FRotator targetRotation = FRotator(0, watch.YawDirection, 0);
	UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(guardCharac->GetMesh()->GetAnimInstance());
	animInstance->SetDesiredForwardRotation(targetRotation);
	
	guardCharac->GetCharacterMovement()->bOrientRotationToMovement = false;
	FVector focalPointDirection = targetRotation.Vector().GetSafeNormal();
	focalPointDirection.Normalize();
	focalPointDirection = (focalPointDirection * 1000) + guardCharac->GetActorLocation();

	AAIController* controller =  Cast<AAIController>(guardCharac->GetController());
	controller->SetFocalPoint(focalPointDirection);

	return true;
}

void UGU_Trajectory::NextWatch()
{
	this->CurrentWatchIndex++;

	bool isWatching = this->Watch();

	if (!isWatching) 
	{
		this->FinishWatch();
	}
}

void UGU_Trajectory::ResetWatch()
{
	this->CurrentWatchIndex = 0;
}

void UGU_Trajectory::FinishWatch()
{
	UE_LOG(LogTemp, Log, TEXT("WATCH FINISHED"))
	
	this->OnFinishWatch.Broadcast();
	this->CurrentWatchIndex = 0;
	ACharacter* guardCharac = Cast<ACharacter>(this->GetOwner());
	guardCharac->GetCharacterMovement()->bOrientRotationToMovement = true;

	UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(guardCharac->GetMesh()->GetAnimInstance());
	animInstance->DesableDesiredForwardRotation();

	if (this->GetWorld()->GetTimerManager().IsTimerActive(WatchFinishHandle))
	{
		this->GetWorld()->GetTimerManager().ClearTimer(WatchFinishHandle);
	}
}

void UGU_Trajectory::SyncPoints()
{
	int pointsCount = this->GetNumberOfSplinePoints();
	
	for (int currentPointIndex = 0; currentPointIndex < pointsCount; currentPointIndex++) 
	{
		FSplinePoint currentPoint = this->GetSplinePointAt(currentPointIndex, ESplineCoordinateSpace::Type::World);
		float currentDistanceOnSpline = this->GetDistanceAlongSplineAtSplinePoint(currentPointIndex);

		if (currentPointIndex < this->PatrolPoints.Num()) 
		{
			FPointPatrolData& pointPatrol = this->PatrolPoints[currentPointIndex];
			
			if (pointPatrol.DistanceOnSpline != currentDistanceOnSpline)
			{
				if (pointsCount == this->PatrolPoints.Num()) 
				{
					UE_LOG(LogTemp, Log, TEXT("[PatrolChange] Edited point: %i from dist %.2f to %.2f")
						, currentPointIndex
						, pointPatrol.DistanceOnSpline
						, currentDistanceOnSpline
					);
					
					pointPatrol.DistanceOnSpline = currentDistanceOnSpline;
				}
				else if (this->PatrolPoints.Num() > pointsCount) 
				{
					UE_LOG(LogTemp, Log, TEXT("[PatrolChange] Removing point: %i of dist %.2f")
						, currentPointIndex
						, currentDistanceOnSpline
					);
					
					this->PatrolPoints.RemoveAt(currentPointIndex);
				}
				else if (this->PatrolPoints.Num() < pointsCount) 
				{
					UE_LOG(LogTemp, Log, TEXT("[PatrolChange] Added point: %i of dist %.2f")
						, currentPointIndex
						, currentDistanceOnSpline
					);
					
					this->PatrolPoints.Insert(FPointPatrolData(currentDistanceOnSpline), currentPointIndex);
				}
			}
			else if(pointPatrol.DistanceOnSpline == this->SelectedPatrolPoint.DistanceOnSpline)
			{
				int totalWatches = this->SelectedPatrolPoint.Watches.Num();
				pointPatrol.Watches = this->SelectedPatrolPoint.Watches;
			}
		}
		else
		{ 
			UE_LOG(LogTemp, Log, TEXT("[PatrolChange] Added point: %i of dist %.2f at the end")
				, currentPointIndex
				, currentDistanceOnSpline
			);
			
			this->PatrolPoints.Add(FPointPatrolData(currentDistanceOnSpline));
		}
	}
}

void UGU_Trajectory::UpdateSeletedPatrolPoint()
{
	if (!SplineVisualiser.IsValid())
	{
		SplineVisualiser = StaticCastSharedPtr< FSplineComponentVisualizer >(GUnrealEd->FindComponentVisualizer(USplineComponent::StaticClass()));
	}
	else
	{
		UActorComponent* currentEditingComponent = SplineVisualiser->GetEditedComponent();

		if (currentEditingComponent == this)
		{
			TSet<int32> selectedPoints = SplineVisualiser->GetSelectedKeys();

			for (int32 selectedPointIndex : selectedPoints)
			{
				if (selectedPointIndex >= this->PatrolPoints.Num()) 
				{
					continue;
				}

				FSplinePoint currentPoint = this->GetSplinePointAt(selectedPointIndex, ESplineCoordinateSpace::Type::World);
				UE_LOG(LogTemp, Log, TEXT("SELECTED POINT: %s in %s key: %.2f"),
					*FString::FromInt(selectedPointIndex),
					*this->GetOwner()->GetFName().ToString(),
					currentPoint.InputKey
				);
				
				FPointPatrolData pointForEdition = this->PatrolPoints[selectedPointIndex];
				this->SelectedPatrolPoint = this->PatrolPoints[selectedPointIndex];
			}
		}

	}
}

void UGU_Trajectory::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{

	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName = (PropertyChangedEvent.Property != nullptr)
		? PropertyChangedEvent.Property->GetFName()
		: NAME_None;

	UE_LOG(LogTemp, Log, TEXT("EDITED: %s"), *PropertyName.ToString());

}

#pragma optimize("", on)