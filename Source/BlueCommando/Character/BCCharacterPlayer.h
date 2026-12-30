// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BCCharacterBase.h"
#include "BCCharacterPlayer.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UWidgetComponent;
struct FInputActionValue;

/**
 * 
 */
UCLASS()
class BLUECOMMANDO_API ABCCharacterPlayer : public ABCCharacterBase
{
	GENERATED_BODY()
	
public:
	ABCCharacterPlayer();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void SetDead() override;

	//Components
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> Camera;

	//Animation


protected:

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	//Input Action
protected:

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PrimaryAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SecondaryAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> UtilityAction;

//Binding Action
protected:
	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	virtual void Jump() override;
	virtual void StopJumping() override;

	virtual void StartPrimaryAction(const FInputActionValue& Value);
	virtual void StopPrimaryAction(const FInputActionValue& Value);

	virtual void StartSecondaryAction(const FInputActionValue& Value);
	virtual void StopSecondaryAction(const FInputActionValue& Value);

	virtual void StartUtilityAction(const FInputActionValue& Value);
	virtual void StopUtilityAction(const FInputActionValue& Value);

	//Animation Montage
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> PrimaryAttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> SecondaryAttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> UtilityMontage;

	//Land
public:
	virtual void Landed(const FHitResult& Hit) override;

	UFUNCTION()
	void FinishLanding();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	uint8 bIsLanding : 1;




	// UI Widget
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UWidgetComponent> HPBarComponent;


};
