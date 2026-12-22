// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/BCPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

ABCPlayerController::ABCPlayerController()
{

}

void ABCPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
		return;

}

void ABCPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

		}
	}
}
