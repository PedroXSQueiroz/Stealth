// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/BaseInteraction.h"

#include <EnhancedInputSubsystemInterface.h>
#include "InputMappingContext.h"
#include "EnhancedPlayerInput.h"
#include "GameFramework/HUD.h"
#include <Kismet/GameplayStatics.h>

#include <Screens/HudWithInteractionLabel.h>

#include "Entities/Characters/BaseCharacters.h"

void UBaseInteraction::BeginPlay()
{
	this->OnComponentBeginOverlap.AddDynamic(this, &UBaseInteraction::OnPlayerGetCloser);
	this->OnComponentEndOverlap.AddDynamic(this, &UBaseInteraction::OnPlayerGetFar);
}

void UBaseInteraction::OnPlayerGetCloser(
		UPrimitiveComponent* OverlappedComponent
	,	AActor* OtherActor
	,	UPrimitiveComponent* OtherComp
	,	int32 OtherBodyIndex
	,	bool bFromSweep
	,	const FHitResult& SweepResult)
{
	if (OtherActor->IsA(ABaseCharacters::StaticClass())) 
	{
		ABaseCharacters* player = Cast<ABaseCharacters>(OtherActor);
		
		if (!this->IsInteractionEnabledForPlayer(player)) 
		{
			if (this->IsLabelActive) 
			{
				this->DismissLabel();
				this->IsLabelActive = false;
			}
			
			return;
		}

		//IF IS EMPTY, SO THE TRIGGER IS NOT REQUIERED
		if (this->ActionTriggerName.IsNone())
		{
			this->DoInteraction(player);
			this->OnInteractionInkoked.Broadcast(player);
		}
		
		if (player->Actions.Contains(this->ActionTriggerName)) 
		{
			this->PlayerInteracting = player;
			
			UInputAction* triggerAction = player->Actions[this->ActionTriggerName];
			
			player->GetBinding(this->ActionTriggerName)->
				InputBindingTrigger.AddDynamic(
					this
				,	&UBaseInteraction::InvokeInteraction
				);

			const FEnhancedActionKeyMapping* mapping = player->DefaultMappingContext->GetMappings().FindByPredicate(
				[&](const FEnhancedActionKeyMapping& mapping)
				{
					return mapping.Action == triggerAction;
				}
			);

			FString keyActionTrigger = mapping->Key.GetFName().ToString();

			APlayerController* currentPlayerController = UGameplayStatics::GetPlayerController(this->GetOwner(), 0);

			if (this->bShowLabelAboveActor)
			{
				if (this->InteractionLabelWidgetClass) 
				{
					UWidgetComponent* labelComponent = NewObject<UWidgetComponent>(this->GetOwner());
					labelComponent->AttachToComponent(this->GetOwner()->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
					labelComponent->SetRelativeLocation(this->InteractionLabelRelativeLocation);
					labelComponent->SetWidgetSpace(EWidgetSpace::Screen);
					
					UInteractionLabelWidget* label = CreateWidget<UInteractionLabelWidget>(currentPlayerController, this->InteractionLabelWidgetClass);
					label->SetInteractionLabelContent(keyActionTrigger);
					labelComponent->SetWidget(label);
					
					labelComponent->RegisterComponent();
					InteractionLabelWidgetComponent = labelComponent;
				}
			}
			else 
			{
				AHUD* currentHud = currentPlayerController->GetHUD();
				if (currentHud->GetClass()->ImplementsInterface(UHudWithInteractionLabel::StaticClass())) 
				{
					IHudWithInteractionLabel* hudWithLabel = Cast<IHudWithInteractionLabel>(currentHud);
					hudWithLabel->SetInteractionLabelText(keyActionTrigger);
				}
			}

			this->IsLabelActive = true;
		}
	}
}

void UBaseInteraction::OnPlayerGetFar(
		UPrimitiveComponent* OverlappedComponent
	,	AActor* OtherActor
	,	UPrimitiveComponent* OtherComp
	,	int32 OtherBodyIndex)
{
	if (OtherActor == this->PlayerInteracting) 
	{
		this->DismissLabel();
		this->PlayerInteracting->GetBinding(this->ActionTriggerName)->
			InputBindingTrigger.RemoveDynamic(
				this
			,	&UBaseInteraction::InvokeInteraction
		);
		this->PlayerInteracting = NULL;
	}
}

void UBaseInteraction::InvokeInteraction(const FInputActionValue& action)
{
	this->DoInteraction(this->PlayerInteracting);
	this->OnInteractionInkoked.Broadcast(this->PlayerInteracting);
}

void UBaseInteraction::DoInteraction_Implementation(ABaseCharacters* InteractingActor)
{
}

bool UBaseInteraction::IsInteractionEnabledForPlayer_Implementation(ABaseCharacters* InteractingActor)
{
	return true;
}

void UBaseInteraction::DismissLabel()
{
	if (IsValid( this->InteractionLabelWidgetComponent ))
	{
		this->InteractionLabelWidgetComponent->DestroyComponent();
	}
	else if(!this->bShowLabelAboveActor)
	{
		AHUD* currentHud = UGameplayStatics::GetPlayerController(this->GetOwner(), 0)->GetHUD();
		if (currentHud->GetClass()->ImplementsInterface(UHudWithInteractionLabel::StaticClass()))
		{
			IHudWithInteractionLabel* hudWithLabel = Cast<IHudWithInteractionLabel>(currentHud);
			hudWithLabel->DismissInteractionLabelText();
		}
	}
}
