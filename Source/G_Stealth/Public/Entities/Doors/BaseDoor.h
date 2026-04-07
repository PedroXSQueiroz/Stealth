// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Entities/Characters/BaseCharacters.h"

#include "BaseDoor.generated.h"

UCLASS()
class G_STEALTH_API ABaseDoor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseDoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool CanOpenDoor(ABaseCharacters* characater);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
