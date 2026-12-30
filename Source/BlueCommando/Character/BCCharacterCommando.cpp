// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCCharacterCommando.h"
#include "BlueCommando.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Physics/BCCollision.h"
#include "Engine/DamageEvents.h"


ABCCharacterCommando::ABCCharacterCommando()
{
}

void ABCCharacterCommando::StartPrimaryAction(const FInputActionValue& Value)
{
	Fire();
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

bool ABCCharacterCommando::AttackHitCheck(FHitResult& OutHitResult)
{

	const float AttackRange = 10000.f;
	const FVector Start = Camera->GetComponentLocation();
	const FVector Direction = Camera->GetForwardVector();
	const FVector End = Start + Direction * AttackRange;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	const bool bHit = GetWorld()->LineTraceSingleByChannel(
		OutHitResult,
		Start,
		End,
		CCHANNEL_BCACTION,
		Params
	);

	DrawDebugLine(
		GetWorld(),
		Start,
		bHit ? OutHitResult.ImpactPoint : End,
		bHit ? FColor::Green : FColor::Red,
		false,
		3.0f,
		0,
		2.0f
	);


	return bHit;
}

void ABCCharacterCommando::Fire()
{
	FHitResult HitResult;

	if (AttackHitCheck(HitResult))
	{
		FDamageEvent DamageEvent;
		AActor* HitActor = HitResult.GetActor();
		if (HitActor)
		{
			HitActor->TakeDamage(50.f, DamageEvent, GetController(), this);
		}

	}
}
