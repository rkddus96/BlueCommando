// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BCCharacterPlayer.h"
#include "BCCharacterCommando.generated.h"

/**
 * 
 */
UCLASS()
class BLUECOMMANDO_API ABCCharacterCommando : public ABCCharacterPlayer
{
	GENERATED_BODY()

public:
	ABCCharacterCommando();
	
	virtual void StartPrimaryAction(const FInputActionValue& Value) override;
	virtual void StopPrimaryAction(const FInputActionValue& Value) override;

	virtual void StartSecondaryAction(const FInputActionValue& Value) override;
	virtual void StopSecondaryAction(const FInputActionValue& Value) override;

	virtual void StartUtilityAction(const FInputActionValue& Value) override;
	virtual void StopUtilityAction(const FInputActionValue& Value) override;


protected:
	virtual bool AttackHitCheck(FHitResult& OutHitResult) override;

private:
	void Fire();

};
