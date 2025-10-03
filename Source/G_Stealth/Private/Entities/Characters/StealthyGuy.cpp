// Fill out your copyright notice in the Description page of Project Settings.


#include "Entities/Characters/StealthyGuy.h"

#pragma optimize("", off)
void AStealthyGuy::ToggleCrouched()
{
	bool isCrouchedNow = this->IsCrouched();
	if (!isCrouchedNow) //CROUCH
	{
		this->Crouch();
		this->bIsCrouched = true;
		//this->SetupCrouchStandingAnim(false);
	}
	else //STAND-UP
	{
		this->UnCrouch();
		this->bIsCrouched = false;
		//this->SetupCrouchStandingAnim(true);
	}

	//this->IsCrouched = !this->IsCrouched;

	//this->OnChangeStance.Broadcast(isCrouchedNow ? 0 : 1);
}

void AStealthyGuy::UpdateStanceWeight(float DeltaTime)
{
	if (this->bIsCrouched)
	{
		this->StanceWeight = FMath::Lerp(this->StanceWeight, 0, this->StanceLerpCrouch);
	}
	else
	{
		this->StanceWeight = FMath::Lerp(this->StanceWeight, 1, this->StanceLerpUncrouch);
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
}
bool AStealthyGuy::GetIsCrouched()
{
	return this->bIsCrouched;
}
#pragma optimize("", on)