// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Characters/States/SG_DefaultState.h"

#include <Components/AnimInstance/BaseAnimInstance.h>
#include <Components/SkeletalMeshComponent.h>
#include "GameFramework/Character.h"
#include <GameFramework/CharacterMovementComponent.h>

#include <Entities/Characters/BaseCharacters.h>
#include <Entities/Characters/StealthyGuy.h>
#include <Components/AnimInstance/BaseAnimInstance.h>
#include <Components/Characters/States/SG_CoveredState.h>


bool USG_DefaultState::CharacterInit(ABaseCharacters* charac)
{
	if (Super::CharacterInit(charac)) 
	{
		//charac->GetCharacterMovement()->bOrientRotationToMovement = true;
		UBaseAnimInstance* animInstance = Cast<UBaseAnimInstance>(charac->GetMesh()->GetAnimInstance());
		animInstance->LinkAnimClassLayers(this->DefaultAnimInstance);

		//AStealthyGuy* guy = Cast<AStealthyGuy>(charac);

		//animInstance->MaxVelocity = guy->GetIsCrouched() ? this->CrouchedVelocity : this->StandingVelocity;

		charac->GetCharacterMovement()->MaxWalkSpeed = this->StandingVelocity;
		charac->GetCharacterMovement()->MaxWalkSpeedCrouched = this->CrouchedVelocity;

		////guy->SetupCrouchStandingAnim(!guy->GetIsCrouched());

		return true;
	}

	return false;

}

void USG_DefaultState::StatefullTick(AActor* statefullActor, float deltaTime)
{
	Super::StatefullTick(statefullActor, deltaTime);

	ACharacter* charac = Cast<ACharacter>(this->GetOwner());

	bool crouchAllowed;
	bool standingAllowed;
	float distanceToCover;
	FTransform coverTransform = this->FindCover(charac, false, 0, crouchAllowed, standingAllowed, distanceToCover);

	UE_LOG(LogTemp, Log, TEXT("[COVER] CROUCHED: %s, STANDING:%s"),
		crouchAllowed ? *FString("YES") : *FString("NO"),
		standingAllowed ? *FString("YES") : *FString("NO")
	)

		UAnimInstance* anim = charac->GetMesh()->GetAnimInstance();
	UBaseAnimInstance* characAnim = Cast<UBaseAnimInstance>(anim);

	if ((crouchAllowed || standingAllowed) && (!characAnim->IsLockedByTurnInPlace))
	{
		DrawDebugLine(
			this->GetWorld(),
			coverTransform.GetLocation(),
			coverTransform.GetLocation() + (coverTransform.GetRotation().Vector() * 80),
			FColor::Red
		);

		UE_LOG(LogTemp, Log, TEXT("[COVER] DISTANCE TO WALL: %.2f"), distanceToCover)

		if (distanceToCover < this->MinDistanceToCover)
		{
			Cast<USG_CoveredState>(this->ChangeTo(FName("covered")))
				->WithInitialLocation(coverTransform)
				->Cover();
		}
	}
}
