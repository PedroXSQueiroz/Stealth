// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/States/SG_CoveredState.h"

#include "Entities/Characters/StealthyGuy.h"
#include "Components/AnimInstance/BaseAnimInstance.h"

#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

bool USG_CoveredState::GetIsLookinAtRightCorner()
{
	return this->LookingAtRightCorner;
}

bool USG_CoveredState::GetIsLookinAtLeftCorner()
{
	return this->LookingAtLeftCorner;
}

bool USG_CoveredState::CharacterInit(ABaseCharacters* charac)
{
	if( Super::CharacterInit(charac) ) 
	{
		USpringArmComponent* cameraArm = this->GetOwner()->GetComponentByClass<USpringArmComponent>();
		//Cast<AStealthyGuy>(this->GetCharacter())->OnChangeStance.AddDynamic(this, &USG_CoveredState::EvalluateCoverOnChangeStance);
		this->StateReady = false;
		
		return true;
	}

	return false;
}

bool USG_CoveredState::CharacterExit(ABaseCharacters* charac)
{
	/*if (Super::CharacterExit(charac)) 
	{
		FVector currentRelLocation = charac->GetMesh()->GetRelativeTransform().GetLocation();
		FVector outOfCoverRelatievLocation = FVector(
			this->OriginalBodyRelativeTransform.GetLocation().X,
			this->OriginalBodyRelativeTransform.GetLocation().Y,
			currentRelLocation.Z
		);
		charac->GetMesh()->SetRelativeTransform(
			FTransform(
				this->OriginalBodyRelativeTransform.GetRotation(),
				outOfCoverRelatievLocation
			)
		);
	}

	USpringArmComponent* cameraArm = this->GetOwner()->GetComponentByClass<USpringArmComponent>();
	cameraArm->SetRelativeLocation(this->OriginalCameraArmTransform.GetLocation());

	this->StateReady = false;
	this->LookingAtRightCorner = false;
	this->LookingAtLeftCorner = false;

	Cast<AStealthyGuy>(this->GetCharacter())->OnChangeStance.RemoveDynamic(this, &USG_CoveredState::EvalluateCoverOnChangeStance);*/

	USpringArmComponent* cameraArm = this->GetOwner()->GetComponentByClass<USpringArmComponent>();
	cameraArm->SetRelativeLocation(this->OriginalCameraArmTransform.GetLocation());

	charac->GetCharacterMovement()->bOrientRotationToMovement = true;
	charac->GetMesh()->SetRelativeLocation(
		FVector(
			this->OriginalBodyRelativeTransform.GetLocation().X,
			this->OriginalBodyRelativeTransform.GetLocation().Y,
			charac->GetMesh()->GetRelativeLocation().Z
		)
	);

	Super::CharacterExit(charac);

	return true;
}

void USG_CoveredState::StatefullTick(AActor* actor, float DeltaTime)
{
	
	Super::StatefullTick(actor, DeltaTime);

	if (this->StateReady)
	{
		if (	( !this->CrouchingAllowed && !this->StandingAllowed )
			&&	(FMath::Abs(this->RightMovementControlInput) > 0.05f && actor->GetVelocity().Size() > 0))
		{
			if (this->RightMovementControlInput > 0)
			{
				UE_LOG(LogTemp, Log, TEXT("LOOKING AT RIGHT"))
				this->LookingAtRightCorner = true;
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("LOOKING AT LEFT"))
				this->LookingAtLeftCorner = true;
			}
		
		}
		else 
		{
			if (this->LookingAtRightCorner && this->RightMovementControlInput < 0)
				this->LookingAtRightCorner = false;

			if (this->LookingAtLeftCorner && this->RightMovementControlInput > 0)
				this->LookingAtLeftCorner = false;
		}

		USpringArmComponent* cameraArm = this->GetOwner()->GetComponentByClass<USpringArmComponent>();

		FVector offset = cameraArm->GetRelativeLocation();
		FVector targetOffset = this->OriginalCameraArmTransform.GetLocation();

		if (this->LookingAtRightCorner || this->LookingAtLeftCorner) 
		{
			targetOffset += FVector(0, this->LookingAtRightCorner ?
					this->CameraLookingAtCornerOffset :
					this->CameraLookingAtCornerOffset * -1
					, 0
				);
		}

		FVector currentOffset = FMath::Lerp(
			offset, 
			targetOffset, 
			DeltaTime * this->CameraLookingAtCornerOffsetVelocity
		);

		cameraArm->SetRelativeLocation(currentOffset);
	}

}

USG_CoveredState* USG_CoveredState::WithInitialLocation(FTransform initialLocation)
{
	
	FVector wallNormal = initialLocation.GetRotation().Vector();
	FVector initialEmployeeLocation = initialLocation.GetLocation();
	FRotator initialEmployeeRotation = initialLocation.GetRotation().Rotator();

	this->WallNormal = initialEmployeeRotation.Vector();

	if (this->InvertForward) 
	{
		initialEmployeeRotation.Yaw += 180;
		initialEmployeeRotation.Normalize();
	}

	ACharacter* employeeActor = Cast<ACharacter>(this->GetOwner());
	/*
	this->OriginalCameraArmParent = cameraArm->GetAttachParent();
	cameraArm->DetachFromParent(true);*/
	
	USpringArmComponent* cameraArm = employeeActor->GetComponentByClass<USpringArmComponent>();
	this->OriginalCameraArmTransform = cameraArm->GetRelativeTransform();
	employeeActor->SetActorLocation(initialEmployeeLocation);
	employeeActor->SetActorRotation(initialEmployeeRotation);

	ACharacter* charac = Cast<ACharacter>(employeeActor);
	this->OriginalBodyRelativeTransform = charac->GetMesh()->GetRelativeTransform();
	
	charac->GetMesh()->AddRelativeLocation(
		FVector(this->DistanceFromWall, 0, 0)
	);

	return this;
}

bool USG_CoveredState::Cover()
{
	AStealthyGuy* charac = Cast<AStealthyGuy>(this->GetOwner());
	
	charac->GetMesh()->LinkAnimClassLayers(this->CoverAnimInstance);
	//UCharacterMovementComponent* movement = charac->GetCharacterMovement();

	charac->GetCharacterMovement()->bOrientRotationToMovement = false;
	charac->GetCharacterMovement()->MaxWalkSpeed = this->StandingVelocity;
	charac->GetCharacterMovement()->MaxWalkSpeedCrouched = this->CrouchedVelocity;
	//
	///*GetWorld()->GetTimerManager().SetTimerForNextTick([&]() {
	//	ACharacter* currentCharac = Cast<ACharacter>(this->GetOwner());
	//	USpringArmComponent* cameraArm = currentCharac->GetComponentByClass<USpringArmComponent>();
	//	cameraArm->AttachToComponent(this->OriginalCameraArmParent, FAttachmentTransformRules::KeepWorldTransform);
	//	cameraArm->SetRelativeLocation(this->OriginalCameraArmTransform.GetLocation());
	//	this->StateReady = true;
	//});*/

	//UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(charac->GetMesh()->GetAnimInstance());

	//animInstance->MaxVelocity = Cast<AStealthyGuy>(charac)->IsCrouched() ? this->CrouchedVelocity : this->StandingVelocity;
	this->StateReady = true;

	return true;
	
}

void USG_CoveredState::ApplyMovement(FVector2D movement)
{
	if (this->StateReady) 
	{
		AActor* employeeActor = this->GetOwner();
		AStealthyGuy* employee = Cast<AStealthyGuy>(employeeActor);

		FVector direction;
		float intensity;

		this->CalculateMovement(employee, movement, direction, intensity);

		if (FVector::DotProduct(this->WallNormal, direction) > this->MinDotProductToExit)
		{
			UE_LOG(LogTemp, Log, TEXT("[COVER] EXITING COVER"))

			UBaseAnimInstance* employeeAnim = Cast<UBaseAnimInstance>(employee->GetMesh()->GetAnimInstance());
			
			this->PreviewsDeviationLerp = employeeAnim->DeviationLerp;
			employeeAnim->DeviationLerp = 0;
			
			FTimerHandle avoidDeviationOnExitCoverTimerHandle;
			
			GetWorld()->GetTimerManager().SetTimer(
				avoidDeviationOnExitCoverTimerHandle,
				this,
				&USG_CoveredState::ResetDeviationLerp,
				1, 
				false, 
				0.25);
			
			employeeAnim->MovementState.DirectionDeviation = FRotator::ZeroRotator;

			this->ChangeTo(FName("default"));
		}

		FVector right = employeeActor->GetActorRightVector();

		this->RightMovementControlInput = right.DotProduct(right, direction);

		float distanceToCover = 0;

		this->FindCover(
			employee,
			true,
			this->RightMovementControlInput > 0 ? 1 : -1,
			this->CrouchingAllowed,
			this->StandingAllowed,
			distanceToCover
		);

		if (!this->CrouchingAllowed && !this->StandingAllowed)
		{
			return;
		}
		else if (!this->StandingAllowed && this->CrouchingAllowed && !employee->IsCrouched())
		{
			employee->ToggleCrouched();
		}

		if (this->InvertForward)
		{
			right *= -1;
		}

		if (intensity > this->MinVelocity)
		{
			this->GetCharacter()->AddMovementInput(
				FVector(
					this->InvertForward ? right.X * -1 : right.X,
					this->InvertForward ? right.Y * -1 : right.Y,
					0
				),
				this->RightMovementControlInput
			);
		}
	}
}

void USG_CoveredState::ResetDeviationLerp()
{
	ACharacter* currentCharac = Cast<ACharacter>(this->GetOwner());
	Cast<UBaseAnimInstance>(currentCharac->GetMesh()->GetAnimInstance())->DeviationLerp = this->PreviewsDeviationLerp;
}

void USG_CoveredState::EvalluateCoverOnChangeStance(float stanceWeight)
{
	if (stanceWeight == 1 && !this->StandingAllowed) 
	{
		this->ChangeTo(FName("default"));
	}
}

bool USG_CoveredState::LastTurnToRight()
{
	return this->RightMovementControlInput > 0;
}

bool USG_CoveredState::GetIsLookingAtRightCorner()
{
	return this->LookingAtRightCorner;
}

bool USG_CoveredState::GetIsLookingAtLeftCorner()
{
	return this->LookingAtLeftCorner;
}
