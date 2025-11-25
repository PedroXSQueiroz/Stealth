// Fill out your copyright notice in the Description page of Project Settings.


#include "Screen/InPhase/InPhaseHUD.h"

#include <Screen/SG_ScreenState.h>


#pragma optimize("", off)
AInPhaseHUD::AInPhaseHUD()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	
}

void AInPhaseHUD::BeginPlay()
{
	if (this->MainCanvas) 
	{
		this->MainCanvasInstance = CreateWidget<UMainCanvasInPhase>(this->GetWorld(), this->MainCanvas);
		this->MainCanvasInstance->AddToViewport();

		TArray<USG_ScreenState*> screens;
	
		this->GetComponents<USG_ScreenState>(screens);

		for (USG_ScreenState* screen : screens) {
			if (screen->GetStateName().IsEqual(FName("Default"))) 
			{	
				if (screen->Init(this, true)) 
				{	
					this->MainCanvasInstance->LevelName->SetText( FText::FromString( this->GetWorld()->GetName() ) );

					AStealthyGuy* sg = Cast<AStealthyGuy>(GetWorld()->GetFirstPlayerController()->GetPawn());
					sg->OnGetArrested.AddDynamic(this, &AInPhaseHUD::GameOver);
					sg->OnFinishLevel.AddDynamic(this, &AInPhaseHUD::FinishLevel);

					return;
				}
			}
		}

	}
	
}

void AInPhaseHUD::Tick(float DeltaTime)
{
	UpdateFadeInOut(DeltaTime);
}

void AInPhaseHUD::UpdateFadeInOut(float DeltaTime)
{
	CurrentFadeAlpha(this->CurrentFadeTime, this->FadingTitle);

	switch (this->CurrentFadeState) {
	case ETimeLineState::FORWARD: 
	{
		this->CurrentFadeTime += DeltaTime;
	}
	break;
	case ETimeLineState::BACKWARD: 
	{
		this->CurrentFadeTime -= DeltaTime;
	}
	break;
	}

	if (this->CurrentFadeTime < 0 || this->CurrentFadeTime > this->FadeCurve->FloatCurve.GetLastKey().Time)
	{
		if (this->CurrentFadeState == ETimeLineState::FORWARD && this->CurrentFadeTime > this->FadeCurve->FloatCurve.GetLastKey().Time)
		{
			this->OnCompleteFadeInEvent.Broadcast();
		}
		else if (this->CurrentFadeState == ETimeLineState::BACKWARD && this->CurrentFadeTime <= 0)
		{
			this->OnCompleteFadeOutEvent.Broadcast();
		}

		this->CurrentFadeState = ETimeLineState::STOPPED;
	}
}

void AInPhaseHUD::ShowScreen(TSubclassOf<UUserWidget> screen)
{
	
	if (this->CurrentScreen)
	{
		this->MainCanvasInstance->MainSlot->RemoveChild(this->CurrentScreen);
	}
	else
	{
		this->FadeScreenIn();
	}
	
	this->CurrentScreen = CreateWidget<UUserWidget>(this->GetWorld(), screen);
	this->MainCanvasInstance->MainSlot->AddChildToGrid(this->CurrentScreen, 0, 0);
	
}

void AInPhaseHUD::FadeScreenIn()
{
	this->CurrentFadeTime = 0;
	this->CurrentFadeState = ETimeLineState::FORWARD;
}

void AInPhaseHUD::FadeScreenOut()
{
	this->CurrentFadeTime = FMath::Max(
		this->FadeCurve->FloatCurve.GetLastKey().Time,
		this->FadeLevelNameCurve->FloatCurve.GetLastKey().Time
	);
	this->FadingTitle = false;
	this->CurrentFadeState = ETimeLineState::BACKWARD;
}

void AInPhaseHUD::CurrentFadeAlpha(float time, bool fadeTitle)
{
	float overlayAlpha = this->FadeCurve->FloatCurve.Eval(time);
	FSlateBrush overlayBrush = this->MainCanvasInstance->Overlay->GetBrush();
	overlayBrush.TintColor = FSlateColor(FLinearColor(0, 0, 0, overlayAlpha));
	this->MainCanvasInstance->Overlay->SetBrush(overlayBrush);

	if (fadeTitle)
	{ 
		float levelNameAlpha = this->FadeLevelNameCurve->FloatCurve.Eval(time);
		this->MainCanvasInstance->LevelName->SetColorAndOpacity(FLinearColor(255, 255, 255, levelNameAlpha));
	}
}

void AInPhaseHUD::FinishedFadeIn()
{
	this->OnCompleteFadeInEvent.Broadcast();
	this->FadeFinished.Clear();
}

void AInPhaseHUD::FinishedFadeOut()
{
	this->OnCompleteFadeOutEvent.Broadcast();
	this->FadeFinished.Clear();
}
void AInPhaseHUD::GameOver()
{
	UEntityState* currentState = UEntityState::GetCurrentState(this);

	if (currentState) 
	{
		currentState->ChangeTo(FName("GameOver"));
	}
	
	/*TArray<USG_ScreenState*> screens;
	this->GetComponents<USG_ScreenState>(screens);

	for (USG_ScreenState* currentScreen : screens) 
	{
		if (currentScreen->GetIsStateActive()) 
		{
			currentScreen->ChangeTo(FName("GameOver"));
			return;
		}
	}*/

}

void AInPhaseHUD::FinishLevel() 
{
	UEntityState* currentState = UEntityState::GetCurrentState(this);

	if (currentState)
	{
		currentState->ChangeTo(FName("FinishLevel"));
	}
}
#pragma optimize("", on)