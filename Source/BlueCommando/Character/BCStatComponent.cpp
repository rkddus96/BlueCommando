// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCStatComponent.h"

// Sets default values for this component's properties
UBCStatComponent::UBCStatComponent()
{
	MaxHP = 200.0f;
	CurrentHP = MaxHP;
}


// Called when the game starts
void UBCStatComponent::BeginPlay()
{
	Super::BeginPlay();

	SetHP(MaxHP);
}

float UBCStatComponent::ApplyDamage(float InDamage)
{
	const float PrevHP = CurrentHP;
	const float ActualDamage = FMath::Clamp<float>(InDamage, 0, InDamage);
	SetHP(FMath::Clamp<float>(PrevHP - ActualDamage, 0, MaxHP));
	if (CurrentHP <= KINDA_SMALL_NUMBER)
	{
		OnHPZero.Broadcast();
	}

	return ActualDamage;
}

void UBCStatComponent::SetHP(float NewHP)
{
	CurrentHP = FMath::Clamp<float>(NewHP, 0.f, MaxHP);

	OnHPChanged.Broadcast(CurrentHP);
}

