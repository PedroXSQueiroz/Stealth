// Fill out your copyright notice in the Description page of Project Settings.


#include "Entities/Characters/StealthyGuy.h"

#include "Kismet/GameplayStatics.h"

#include "GameFramework/PlayerController.h"

#include "Components/EntityState.h"
#include "Components/AnimInstance/BaseAnimInstance.h"

#include "Components/Characters/PlayerDetection.h"

#pragma optimize("", off)
void AStealthyGuy::ToggleCrouched()
{
	bool isCrouchedNow = this->IsCrouched();
	if (!isCrouchedNow) //CROUCH
	{
		this->Crouch();
		this->bIsStealthyCrouched = true;

		//this->SetupCrouchStandingAnim(false);
	}
	else //STAND-UP
	{
		this->UnCrouch();
		this->bIsStealthyCrouched = false;
		//this->SetupCrouchStandingAnim(true);
	}
	
	UBaseAnimInstance* anim = Cast<UBaseAnimInstance>(this->GetMesh()->GetAnimInstance());
	anim->SetParamEnabled(FName("TurnFastLeft"), !this->bIsStealthyCrouched);
	anim->SetParamEnabled(FName("TurnFastRight"), !this->bIsStealthyCrouched);
	anim->SetParamEnabled(FName("TurnSlowRight"), !this->bIsStealthyCrouched);
	anim->SetParamEnabled(FName("TurnSlowLeft"), !this->bIsStealthyCrouched);

	//this->IsCrouched = !this->IsCrouched;

	//this->OnChangeStance.Broadcast(isCrouchedNow ? 0 : 1);
}

void AStealthyGuy::RegisterAttackingGuard(AGuard* guard)
{
	this->AttackingGuards.Add(guard);
}

void AStealthyGuy::UnregisterAttackingGuard(AGuard* guard)
{
	this->AttackingGuards.Remove(guard);
}

float AStealthyGuy::GetArrestLevel()
{
	return this->ArrestLevel;
}

void AStealthyGuy::UpdateStanceWeight(float DeltaTime)
{
	if (this->bIsStealthyCrouched)
	{
		this->StanceWeight = FMath::Lerp(this->StanceWeight, 0, this->StanceLerpCrouch);
	}
	else
	{
		this->StanceWeight = FMath::Lerp(this->StanceWeight, 1, this->StanceLerpUncrouch);
	}
}

void AStealthyGuy::UpdateArrestedLevel(float DeltaTime)
{
	if (this->AttackingGuards.IsEmpty() && this->ArrestLevel > 0)
	{
		this->ArrestLevel -= this->ArrestDecrease * DeltaTime;

		if (this->ArrestLevel < 0) 
		{
			this->ArrestLevel = 0;
		}
	}
	else if(this->ArrestLevel < 1)
	{
		AHUD* currentHud = UGameplayStatics::GetPlayerController(this, 0)->GetHUD();
		
		
		for (AGuard* currentGuard : this->AttackingGuards) 
		{
			UPlayerDetection* detection = currentGuard->GetComponentByClass<UPlayerDetection>();
			float maxDistance = detection->SightOfViewDistance;

			float distanceFromGuard = FVector::Distance(currentGuard->GetActorLocation(), this->GetActorLocation());

			float distanceRate = distanceFromGuard / maxDistance;
			
			float arrestIncrease = this->DetectionByDistance.GetRichCurve()->Eval(distanceRate) * DeltaTime;

			this->ArrestLevel += arrestIncrease;
		}

		if (this->ArrestLevel >= 1) 
		{
			this->ArrestLevel = 1;

			this->GetCurrentEntityState()->ChangeTo(FName("EndGameState"));

			this->OnGetArrested.Broadcast();
		}
	}
	
}

float AStealthyGuy::GetStanceWeight() 
{
	return this->StanceWeight;
}

void AStealthyGuy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	this->UpdateStanceWeight(DeltaTime);

	this->UpdateArrestedLevel(DeltaTime);
}
bool AStealthyGuy::GetIsCrouched()
{
	return this->bIsStealthyCrouched;
}

void AStealthyGuy::FinishLevel() 
{
	UEntityState* currentState = UEntityState::GetCurrentState(this);
	currentState->ChangeTo(FName("FinishLevel"));
	this->OnFinishLevel.Broadcast();

}
void AStealthyGuy::AddKey(FName keyName)
{
	this->Keys.Add(keyName);
}
bool AStealthyGuy::HasKey(FName keyName)
{
	return this->Keys.Contains(keyName);
}
#pragma optimize("", on)