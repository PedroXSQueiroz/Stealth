// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"

#include "Blueprint/UserWidget.h"
#include "Components/GridPanel.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

#include "Components/TimelineComponent.h"

#include <Screens/HudWithInteractionLabel.h>

#include "Screen/InPhase/InPhaseWidget.h"
#include <Entities/Characters/StealthyGuy.h>

#include "InPhaseHUD.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCompleteFadeIn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCompleteFadeOut);

UENUM()
enum class ETimeLineState : uint8 
{
	FORWARD,
	BACKWARD,
	STOPPED
};

UCLASS(Blueprintable, BlueprintType)
class G_STEALTH_API UMainCanvasInPhase: public UUserWidget {
	
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	UGridPanel* MainSlot;

	UPROPERTY(meta = (BindWidget))
	UImage* Overlay;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* LevelName;
};

/**
 * 
 */
UCLASS()
class G_STEALTH_API AInPhaseHUD : public AHUD, public IHudWithInteractionLabel
{
	GENERATED_BODY()

public:

	AInPhaseHUD();

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UMainCanvasInPhase> MainCanvas;

	/*UPROPERTY()
	UTimelineComponent* FadeTimeLine;*/

	UPROPERTY(EditAnywhere)
	UCurveFloat* FadeCurve;

	UPROPERTY(EditAnywhere)
	UCurveFloat* FadeLevelNameCurve;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void UpdateFadeInOut(float DeltaTime);

	void ShowScreen(TSubclassOf<UUserWidget> screen);

	void FadeScreenIn();

	FOnCompleteFadeIn& OnCompleteFadeIn() {
		return this->OnCompleteFadeInEvent;
	}

	UFUNCTION(BlueprintCallable)
	void FadeScreenOut();

	FOnCompleteFadeOut& OnCompleteFadeOut() {
		return this->OnCompleteFadeOutEvent;
	}

	UPROPERTY(BlueprintAssignable)
	FOnCompleteFadeIn OnCompleteFadeInEvent;

	UPROPERTY(BlueprintAssignable)
	FOnCompleteFadeOut OnCompleteFadeOutEvent;

	UFUNCTION()
	void CurrentFadeAlpha(float time, bool fadeTitle = true);

	UFUNCTION()
	void FinishedFadeIn();

	UFUNCTION()
	void FinishedFadeOut();

	UFUNCTION()
	void GameOver();

	UFUNCTION()
	void FinishLevel();

private:

	UPROPERTY()
	FOnTimelineFloat InterpFunc;

	FOnTimelineEvent FadeFinished;

	UPROPERTY()
	float CurrentFadeTime;

	UPROPERTY()
	bool FadingTitle{true};

	UPROPERTY()
	ETimeLineState CurrentFadeState;

	UPROPERTY()
	UMainCanvasInPhase* MainCanvasInstance;

	UPROPERTY()
	UUserWidget* CurrentScreen;

};
