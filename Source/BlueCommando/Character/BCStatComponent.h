// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BCStatComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnHPZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHPChangedDelegate, float /*Current HP*/);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BLUECOMMANDO_API UBCStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBCStatComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	FOnHPZeroDelegate OnHPZero;
	FOnHPChangedDelegate OnHPChanged;

	FORCEINLINE float GetMaxHP() { return MaxHP; }
	FORCEINLINE float GetCurrentHP() { return CurrentHP; }
	float ApplyDamage(float InDamage);

		

protected:
	void SetHP(float NewHP);

	UPROPERTY(VisibleInstanceOnly, Category = "Stat")
	float MaxHP;

	UPROPERTY(Transient, VisibleInstanceOnly, Category = "Stat")
	float CurrentHP;

	UPROPERTY(VisibleInstanceOnly, Category = "Stat")
	int32 CurrentLevel;


};
