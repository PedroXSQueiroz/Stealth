// Fill out your copyright notice in the Description page of Project Settings.


#include "Screen/SG_ScreenState.h"
#include <Screen/InPhase/InPhaseHUD.h>

bool USG_ScreenState::Init(AActor* owner, bool first)
{
	if (Super::Init(owner, first)) 
	{
	
		AInPhaseHUD* hud = Cast<AInPhaseHUD>(owner);
		hud->ShowScreen(this->Screen);

		return true;

	}
	
	return false;
}

bool USG_ScreenState::Exit(AActor* actor)
{
	return true;
}
