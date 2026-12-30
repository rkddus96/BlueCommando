// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BCHPBarWidget.h"
#include "Components/ProgressBar.h"

UBCHPBarWidget::UBCHPBarWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	MaxHP = -1;
}

void UBCHPBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	
}

void UBCHPBarWidget::UpdateHPBar(float NewCurrentHP)
{
	ensure(MaxHP > 0.f);
	if (Pb_HPBar)
	{
		Pb_HPBar->SetPercent(NewCurrentHP / MaxHP);
	}
}
