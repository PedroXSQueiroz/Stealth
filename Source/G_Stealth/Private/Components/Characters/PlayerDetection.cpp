// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/PlayerDetection.h"

#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

#include "Components/CapsuleComponent.h"

#include "Entities/Characters/StealthyGuy.h"
#include "Components/Characters/PlayerVisibility.h"
#include "Components/EntityState.h"
#include <Components/AnimInstance/BaseAnimInstance.h>

// Sets default values for this component's properties
UPlayerDetection::UPlayerDetection()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UPlayerDetection::LockDecreaseDetection()
{
	this->DecreaseEnabled = false;
}

void UPlayerDetection::UnlockDecreaseDetection()
{
	this->DecreaseEnabled = true;
}

EDetectionStatus UPlayerDetection::GetCurrentDetectionPlayerStatus()
{
	return this->CurrentDetectionStatus;
}

FVector UPlayerDetection::GetLastLocation()
{
	return this->LastLocation;
}

// Called when the game starts
void UPlayerDetection::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UPlayerDetection::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AStealthyGuy* player = Cast<AStealthyGuy>(this->GetWorld()->GetFirstPlayerController()->GetPawn());
	FVector target = player->GetActorLocation();

	AGuard* charac = Cast<AGuard>(this->GetOwner());
	FVector originSightOfView = charac->GetMesh()->GetSocketLocation(this->SightOfViewOrigin);
	UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(charac->GetMesh()->GetAnimInstance());
	FRotator currentDeviation = animInstance->MovementState.DirectionDeviation;
	FRotator directionSightOfView = charac->GetActorForwardVector().Rotation();
	directionSightOfView -= currentDeviation;

	float distanceToTarget = FVector::Dist(target, originSightOfView);

	if (this->DebugSightOfView)
	{
		DrawDebugLine(
			this->GetWorld(),
			originSightOfView,
			originSightOfView + (directionSightOfView.Vector() * this->SightOfViewDistance),
			FColor::Red
		);
	}

	float totalDetectionIncrease = 0;
	float totalIncreaseFactor = 0;

	bool canViewPlayer = false;

	UPlayerVisibility* visibility = player->GetComponentByClass<UPlayerVisibility>();
	float visibilityMultiplier = IsValid(visibility) ? visibility->GetVisibilityMultiplier() : 1;

	if (distanceToTarget < this->SightOfViewDistance)
	{
		float currentIncreaseFactor = 0;

		for (FDetectionTarget currentTarget : player->DetectionTargets)
		{
			FVector currentTargetLocation = player->GetMesh()->GetSocketLocation(currentTarget.SocketName);
			FVector directionToTarget = UKismetMathLibrary::GetDirectionUnitVector(originSightOfView, currentTargetLocation);
			float alignement = FVector::DotProduct(directionSightOfView.Vector(), directionToTarget);

			if (alignement > this->SightOfViewAlignment)
			{
				FHitResult sightViewHit;

				FCollisionQueryParams query;
				query.AddIgnoredActor(charac);

				bool hitted = this->GetWorld()->LineTraceSingleByChannel(
					sightViewHit,
					originSightOfView,
					originSightOfView + (directionToTarget * this->SightOfViewDistance),
					ECollisionChannel::ECC_Pawn,
					query
				);


				if (hitted)
				{
					FString hittedActorName = sightViewHit.GetActor()->GetName();

					float distanceToHitPoint = sightViewHit.Distance;

					if (hittedActorName.Equals(player->GetName()) || distanceToTarget < distanceToHitPoint)
					{
						UE_LOG(LogTemp, Log, TEXT("player viewed: %s (%s) alignment: %.2f"), *player->GetName(), *currentTarget.SocketName.ToString(), alignement);

						if (this->DebugSightOfView)
						{
							DrawDebugLine(
								this->GetWorld(),
								originSightOfView,
								originSightOfView + (directionToTarget * this->SightOfViewDistance),
								FColor::Green
							);

							UE_LOG(LogTemp, Log, TEXT("[Detec target: %s] Target %s reached"), *currentTarget.SocketName.ToString(), *currentTarget.SocketName.ToString())
						}

						totalDetectionIncrease += (sightViewHit.Distance / this->SightOfViewDistance) / player->DetectionTargets.Num();
						currentIncreaseFactor += currentTarget.DetectionFactor;
						//totalIncreaseFactor += currentTarget.DetectionFactor;
						canViewPlayer = true;
					}
					else
					{

						if (this->DebugSightOfView)
						{
							DrawDebugLine(
								this->GetWorld(),
								originSightOfView,
								originSightOfView + (directionToTarget * this->SightOfViewDistance),
								FColor::Red
							);

							DrawDebugPoint(
								this->GetWorld(),
								sightViewHit.Location,
								10,
								FColor::Magenta
							);
						}

						UE_LOG(LogTemp, Log, TEXT("[Detec target: %s] Skipped detec target %s, obstacle found: %s alignment: %.2f"),
							*currentTarget.SocketName.ToString(),
							*currentTarget.SocketName.ToString(),
							*sightViewHit.GetActor()->GetName(),
							alignement)
					}
				}
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("[Detec target: %s] Skipped detec target %s by alignment: %.2f"), *currentTarget.SocketName.ToString(), *currentTarget.SocketName.ToString(), alignement)
			}
		}

		totalIncreaseFactor = FMath::Clamp(currentIncreaseFactor, 0, 1) * visibilityMultiplier;
	}

	if (totalDetectionIncrease > 0 && this->CurrentDetectionLevel < 1)
	{
		float currentFinalIcrease = this->DetectionByDistance.GetRichCurve()->Eval(totalDetectionIncrease)
			* this->DetectionLevelIncrease
			* DeltaTime
			* totalIncreaseFactor;

		this->CurrentDetectionLevel += currentFinalIcrease;

		if (this->CurrentDetectionLevel > 1)
		{
			this->CurrentDetectionLevel = 1;
		}
	}
	else if (totalDetectionIncrease == 0 && this->CurrentDetectionLevel > 0)
	{
		if (this->DecreaseEnabled)
		{
			this->CurrentDetectionLevel -= this->DetectionLevelDecrease * DeltaTime;

			if (this->CurrentDetectionLevel < 0)
			{
				this->CurrentDetectionLevel = 0;
			}
		}
	}

	//START ATTACKING
	if (this->CurrentDetectionLevel == 1
		&& this->CurrentDetectionStatus != EDetectionStatus::ATTACK)
	{
		this->CurrentDetectionStatus = EDetectionStatus::ATTACK;
		this->OnDetectPlayer.Broadcast();

		UEntityState* currentState = charac->GetCurrentEntityState();
		currentState->ChangeTo(FName("chasing"));

		player->RegisterAttackingGuard(charac);
		
		//TODO: LOSE
		//player->Busted();
	}
	//CHANGE ATTACK TO SEARCHING
	else
		if ((this->CurrentDetectionLevel < 1 || !canViewPlayer)
			&& this->CurrentDetectionStatus == EDetectionStatus::ATTACK)
		{
			this->CurrentDetectionStatus = EDetectionStatus::SEARCHING;
			this->CurrentDetectionLevel -= this->ExitAttackPadding;
			this->OnLostDetectionPlayer.Broadcast();
			this->OnStartSearchPlayer.Broadcast();

			DrawDebugSphere(
				this->GetWorld(),
				this->LastLocation,
				12,
				12,
				FColor::Yellow,
				true
			);

			ABaseCharacters* statefullOwner = Cast<ABaseCharacters>(this->GetOwner());
			UEntityState* currentState = statefullOwner->GetCurrentEntityState();
			currentState->ChangeTo(FName("default"));

			player->UnregisterAttackingGuard(charac);
		}
	//CHANGE DEFAULT TO SEARCHING
	else if (this->CurrentDetectionLevel > this->MinDetectionLevel
				&& this->CurrentDetectionStatus == EDetectionStatus::DEFAULT)
	{
		this->CurrentDetectionStatus = EDetectionStatus::SEARCHING;
		this->OnStartSearchPlayer.Broadcast();
		this->LastLocation = player->GetActorLocation();
	}
	//CHANGE SEARCHING TO DEFAULT
	else if (this->CurrentDetectionLevel < this->MinDetectionLevel
			&& this->CurrentDetectionStatus != EDetectionStatus::DEFAULT)
	{
		this->CurrentDetectionStatus = EDetectionStatus::DEFAULT;
		this->OnFinishSearchPlayer.Broadcast();

		DrawDebugSphere(
			this->GetWorld(),
			this->LastLocation,
			12,
			12,
			FColor::Yellow,
			true
		);
	}
	else if ((canViewPlayer && this->CurrentDetectionStatus == EDetectionStatus::SEARCHING)
			|| (this->CurrentDetectionStatus == EDetectionStatus::ATTACK))
	{
		this->LastLocation = player->GetActorLocation();

		DrawDebugSphere(
			this->GetWorld(),
			this->LastLocation,
			12,
			12,
			FColor::Yellow,
			false
		);
	}

	UE_LOG(LogTemp, Log, TEXT("DETECTION STATE: %s"),
		this->CurrentDetectionStatus == EDetectionStatus::DEFAULT ? *FString("Default") : 
		(this->CurrentDetectionStatus == EDetectionStatus::ATTACK ? *FString("Attack") : *FString("Searching"))
	)

	if (this->DebugSightOfView)
	{
		FVector originDebugLocation = charac->GetActorLocation();

		FVector startDebugBar = charac->GetActorLocation() + (FVector(0, 0, -1) * charac->GetCapsuleComponent()->GetScaledCapsuleHalfHeight())
			+ (charac->GetActorRightVector() + charac->GetCapsuleComponent()->GetScaledCapsuleRadius());

		DrawDebugLine(
			this->GetWorld(),
			startDebugBar,
			startDebugBar + (FVector(0, 0, 1) * this->CurrentDetectionLevel * charac->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 2),
			FColor::Red,
			false,
			-1,
			0,
			10
		);

	}
}

