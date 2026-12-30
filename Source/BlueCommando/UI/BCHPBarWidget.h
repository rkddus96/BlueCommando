// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BCHPBarWidget.generated.h"

class UProgressBar;

/**
 * 
 */
UCLASS()
class BLUECOMMANDO_API UBCHPBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UBCHPBarWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

public:
	FORCEINLINE void SetMaxHP(float NewMaxHP) { MaxHP = NewMaxHP; }
	void UpdateHPBar(float NewCurrentHP);


protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> Pb_HPBar;

	UPROPERTY()
	float MaxHP;

	UPROPERTY()
	float CurrentHP;
};
