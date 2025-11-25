// Fill out your copyright notice in the Description page of Project Settings.


#include "Entities/Targets/LevelTarget.h"
#include <Screen/InPhase/InPhaseHUD.h>

// Sets default values
ALevelTarget::ALevelTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ALevelTarget::FinishLevel()
{
	AInPhaseHUD* currentHUD =  Cast<AInPhaseHUD>(this->GetWorld()->GetFirstPlayerController()->GetHUD());
	currentHUD->FinishLevel();
}

// Called when the game starts or when spawned
void ALevelTarget::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALevelTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

