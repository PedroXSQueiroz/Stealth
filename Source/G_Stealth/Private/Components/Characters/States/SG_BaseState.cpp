// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/States/SG_BaseState.h"

#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"

#include "Entities/Characters/StealthyGuy.h"


bool USG_BaseState::CharacterInit(ABaseCharacters* charac)
{
	Super::CharacterInit(charac);

	charac->GetBinding(FName("crouch"))->InputBindingTrigger.AddDynamic(this, &USG_BaseState::ToggleCrouch);

	return true;
}

void USG_BaseState::ToggleCrouch(const FInputActionValue& actionValue)
{
	AStealthyGuy* employee = Cast<AStealthyGuy>(this->GetOwner());
	employee->ToggleCrouched();
}

float USG_BaseState::GetStanceWeight()
{
	AStealthyGuy* employee = Cast<AStealthyGuy>(this->GetOwner());
	return employee->GetStanceWeight();
}

FTransform USG_BaseState::FindCover(ACharacter* charac, bool invertForward, float aside, bool& crouchAllowed, bool& standingAllowed, float& distanceToCover)
{
	FVector startPoint = charac->GetCapsuleComponent()->GetComponentLocation();
	startPoint += charac->GetActorRightVector() * aside * this->AsideSearchCoverScale;
	startPoint += (charac->GetActorForwardVector()) * this->BackOffsetCoverSearch;

	return this->FindCover(
		charac->GetActorLocation(),
		invertForward ?
		charac->GetActorForwardVector() * -1
		: charac->GetActorForwardVector(),
		startPoint,
		charac->GetCapsuleComponent()->GetScaledCapsuleHalfHeight(),
		crouchAllowed,
		standingAllowed,
		distanceToCover
	);
}

FTransform USG_BaseState::FindCover(FVector actorLocation, FVector forward, FVector startPoint, float height, bool& crouchAllowed, bool& standingAllowed, float& distanceToCover)
{
	float midHeight = height;
	FVector startSearchLocation = startPoint;
	startSearchLocation.Z -= midHeight;

	float searchRange = midHeight * 2;
	float searchInterval = searchRange / this->SearchCoverSteps;

	float crouchedThreshold = this->SearchCoverSteps / 2;

	FHitResult lastHit;

	for (int currentStep = 0; currentStep < this->SearchCoverSteps; currentStep++)
	{
		startSearchLocation.Z += searchInterval;

		FVector endSearchLocation = startSearchLocation + (forward * this->SearchCoverLength);

		TArray<FHitResult> currentHits;
		bool hitted = this->GetWorld()->SweepMultiByChannel(
			currentHits,
			startSearchLocation,
			endSearchLocation,
			FQuat::Identity,
			ECollisionChannel::ECC_Visibility,
			FCollisionShape::MakeSphere(searchInterval / 2)
		);

		if (this->DebugCoverSearch)
		{
			DrawDebugLine(
				this->GetWorld(),
				startSearchLocation,
				endSearchLocation,
				FColor::Blue,
				false,
				5
			);
		}

		if (!hitted)
		{
			if (currentStep >= crouchedThreshold)
			{
				FVector coverLocation = lastHit.Location;
				coverLocation.Z = actorLocation.Z;

				crouchAllowed = true;
				standingAllowed = false;


				return FTransform(
					lastHit.ImpactNormal.Rotation(),
					coverLocation
				);

			}

			crouchAllowed = false;
			standingAllowed = false;
			distanceToCover = lastHit.Distance;

			return FTransform();
		}
		else
		{
			lastHit = currentHits[0];

			for (FHitResult currentHit : currentHits)
			{
				if (currentHit.Distance < lastHit.Distance && !currentHit.GetComponent()->ComponentHasTag("ignore_cover"))
				{
					lastHit = currentHit;
				}
			}

			if (lastHit.GetComponent()->ComponentHasTag("ignore_cover"))
			{
				crouchAllowed = false;
				standingAllowed = false;
				distanceToCover = lastHit.Distance;

				return FTransform();
			}

		}
	}

	FVector coverLocation = lastHit.Location;
	coverLocation.Z = actorLocation.Z;

	crouchAllowed = true;
	standingAllowed = true;
	distanceToCover = lastHit.Distance;

	return FTransform(
		lastHit.ImpactNormal.Rotation(),
		coverLocation
	);
}
