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
	const float ActualDamage = FMath::Clamp<float>(InDamage, 0, CurrentHP);

	SetHP(CurrentHP - ActualDamage);

	return ActualDamage;
}

void UBCStatComponent::SetHP(float NewHP)
{
	const float PrevHP = CurrentHP;

	CurrentHP = FMath::Clamp<float>(NewHP, 0.f, MaxHP);

	if (CurrentHP <= UE_KINDA_SMALL_NUMBER)
	{
		CurrentHP = 0.f;
	}

	if (CurrentHP == PrevHP)
		return;

	OnHPChanged.Broadcast(CurrentHP);

	if (CurrentHP <= UE_KINDA_SMALL_NUMBER)
	{
		OnHPZero.Broadcast();
	}
}

