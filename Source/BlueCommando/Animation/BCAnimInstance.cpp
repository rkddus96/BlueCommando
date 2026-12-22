// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/BCAnimInstance.h"
#include "KismetAnimationLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/BCCharacterPlayer.h"


UBCAnimInstance::UBCAnimInstance()
{
	MovingThreshold = 3.0f;
	JumpingThreshold = 100.f;
}

void UBCAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Owner = Cast<ACharacter>(GetOwningActor());
	if (Owner)
	{
		Movement = Owner->GetCharacterMovement();
	}

}

void UBCAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (Movement)
	{
		Velocity = Movement->Velocity;
		GroundSpeed = Velocity.Size2D();
		bIsIdle = GroundSpeed < MovingThreshold;
		bIsFalling = Movement->IsFalling();
		bIsJumping = bIsFalling & (Velocity.Z > JumpingThreshold);


	}

	if (Owner)
	{
		Direction = UKismetAnimationLibrary::CalculateDirection(
			Velocity,
			Owner->GetActorRotation()
		);
	}
}

void UBCAnimInstance::AnimNotify_FinishLanding()
{
	if (Owner)
	{
		ABCCharacterPlayer* BCPlayer = Cast<ABCCharacterPlayer>(Owner);
		if (BCPlayer)
		{
			BCPlayer->FinishLanding();
		}
	}
}
