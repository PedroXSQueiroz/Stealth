// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"

#include <Screens/InteractionLabelWidget.h>

#include "BaseInteraction.generated.h"

class ABaseCharacters;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionInvoked, AActor*, Interactor);

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class LAB_INTERACTION_API UBaseInteraction : public USphereComponent
{
	GENERATED_BODY()

public:

    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ActionTriggerName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bShowLabelAboveActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bShowLabelAboveActor", EditConditionHides))
	TSubclassOf<UInteractionLabelWidget> InteractionLabelWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bShowLabelAboveActor", EditConditionHides))
    FVector InteractionLabelRelativeLocation;

    UFUNCTION()
    void OnPlayerGetCloser(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

    UFUNCTION()
    void OnPlayerGetFar(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex
    );

	UFUNCTION()
	void InvokeInteraction(const FInputActionValue& action);

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    void DoInteraction(ABaseCharacters* InteractingActor);

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    bool IsInteractionEnabledForPlayer(ABaseCharacters* InteractingActor);
    
    UPROPERTY(BlueprintAssignable, BlueprintCallable)
    FOnInteractionInvoked OnInteractionInkoked;

protected:
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UWidgetComponent* InteractionLabelWidgetComponent;
	
    ABaseCharacters* PlayerInteracting;

    void DismissLabel();

private:

    UPROPERTY()
    bool IsLabelActive;

};
