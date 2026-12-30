// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCCharacterCommando.h"
#include "BlueCommando.h"

ABCCharacterCommando::ABCCharacterCommando()
{
}

void ABCCharacterCommando::StartPrimaryAction(const FInputActionValue& Value)
{
	AB_LOG(LogBlueCommando, Log, TEXT(" %s "), TEXT("Start PrimaryAction"));
}

void ABCCharacterCommando::StopPrimaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterCommando::StartSecondaryAction(const FInputActionValue& Value)
{
	AB_LOG(LogBlueCommando, Log, TEXT(" %s "), TEXT("Start SecondaryAction"));
}

void ABCCharacterCommando::StopSecondaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterCommando::StartUtilityAction(const FInputActionValue& Value)
{
	AB_LOG(LogBlueCommando, Log, TEXT(" %s "), TEXT("Start UtilityAction"));
}

void ABCCharacterCommando::StopUtilityAction(const FInputActionValue& Value)
{
}
