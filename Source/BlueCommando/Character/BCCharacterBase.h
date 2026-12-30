// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BCCharacterBase.generated.h"

class UAnimMontage;
class UBCStatComponent;
class UAnimMontage;

UCLASS()
class BLUECOMMANDO_API ABCCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABCCharacterBase();

protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

public:	

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


	//Stat
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	TObjectPtr<UBCStatComponent> Stat;


	//Animation Montage
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> DeathMontage;

	//Attack Hit
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	virtual bool AttackHitCheck(FHitResult& OutHitResult);

	//Dead
protected:

	void PlayDeadAnimation();
	virtual void SetDead();
};
