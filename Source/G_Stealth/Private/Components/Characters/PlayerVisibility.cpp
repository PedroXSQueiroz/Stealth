// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/PlayerVisibility.h"

#include "Entities/Characters/StealthyGuy.h"
#include "Components/Characters/States/SG_CoveredState.h"

// Sets default values for this component's properties
UPlayerVisibility::UPlayerVisibility()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPlayerVisibility::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UPlayerVisibility::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

float UPlayerVisibility::GetVisibilityMultiplier()
{
	AStealthyGuy* employee = Cast<AStealthyGuy>(this->GetOwner());

	USG_CoveredState* cover = employee->GetComponentByClass<USG_CoveredState>();
	float stanceWeight = employee->GetStanceWeight();

	if (cover->GetIsStateActive())
	{
		return FMath::Lerp(
			this->CrouchedCoveredMultiplier
			, this->StandingCoveredMultiplier
			, stanceWeight
		);
	}

	return FMath::Lerp(
		this->CrouchedMultiplier
		, this->StandingMultiplier
		, stanceWeight
	);
}

