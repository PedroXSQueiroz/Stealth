// Fill out your copyright notice in the Description page of Project Settings.


#include "Screen/InPhase/InPhaseWidget.h"

void UInPhaseWidget::NativeTick(const FGeometry& wtf, float Deltatime)
{
	Super::NativeTick(wtf, Deltatime);

	this->Player = Cast<AStealthyGuy>(this->GetWorld()->GetFirstPlayerController()->GetPawn());

	float currentArrestLevel = this->Player->GetArrestLevel();
	UE_LOG(LogTemp, Log, TEXT("Current detection level: %.2f"), currentArrestLevel)
	this->BustedLevel->SetPercent(currentArrestLevel);
}
