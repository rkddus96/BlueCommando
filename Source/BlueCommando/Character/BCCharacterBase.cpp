// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCCharacterBase.h"
#include "Character/BCStatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Physics/BCCollision.h"

// Sets default values
ABCCharacterBase::ABCCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	Stat = CreateDefaultSubobject<UBCStatComponent>(TEXT("StatComponent"));
}

// Called when the game starts or when spawned
void ABCCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABCCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Stat->OnHPZero.AddUObject(this, &ABCCharacterBase::SetDead);
}



// Called to bind functionality to input
void ABCCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float ABCCharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(
		DamageAmount,
		DamageEvent,
		EventInstigator,
		DamageCauser);

	if (ActualDamage <= 0.f)
		return 0.f;

	return Stat->ApplyDamage(ActualDamage);
}

bool ABCCharacterBase::AttackHitCheck(FHitResult& OutHitResult)
{
	return false;
}

void ABCCharacterBase::SetDead()
{
	// 캐릭터 이동 기능 제한
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
	PlayDeadAnimation();
	SetActorEnableCollision(false);

}

void ABCCharacterBase::PlayDeadAnimation()
{



	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (AnimInstance && DeathMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(DeathMontage, 1.0f);
	}

}

