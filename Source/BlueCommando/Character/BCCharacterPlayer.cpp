// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCCharacterPlayer.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/BCStatComponent.h"
#include "UI/BCHPBarWidget.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"


ABCCharacterPlayer::ABCCharacterPlayer()
{
	// Capsule
	GetCapsuleComponent()->SetRelativeScale3D(FVector(0.8f));

	// Mesh
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -85.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	GetMesh()->SetRelativeScale3D(FVector(0.95f));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 340.f;
	SpringArm->SocketOffset.Y = 10.f;
	SpringArm->SocketOffset.Z = 110.f;
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	bUseControllerRotationYaw = true;
	GetCharacterMovement()->bOrientRotationToMovement = false;

	//Widget Component
	//나중에 HUD로 전환
	HPBarComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	HPBarComponent->SetupAttachment(GetMesh());
	HPBarComponent->SetRelativeLocation(FVector(0.f, 0.f, 180.f));

	HPBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
	HPBarComponent->SetDrawSize(FVector2D(150.f, 15.f));
	HPBarComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABCCharacterPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	//Editor에 설정이 되어 있는지
	ensure(HPBarComponent->GetWidgetClass());


}

void ABCCharacterPlayer::BeginPlay()
{
	Super::BeginPlay();

	UBCHPBarWidget* HPWidget = Cast<UBCHPBarWidget>(
		HPBarComponent->GetUserWidgetObject()
	);

	if (ensure(HPWidget))
	{
		HPWidget->SetMaxHP(Stat->GetMaxHP());
		HPWidget->UpdateHPBar(Stat->GetCurrentHP());

		Stat->OnHPChanged.AddUObject(
			HPWidget,
			&UBCHPBarWidget::UpdateHPBar
		);
	}
}

void ABCCharacterPlayer::SetDead()
{
	Super::SetDead();
}

void ABCCharacterPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		//Move
		if (ensure(MoveAction))
		{
			EnhancedInputComponent->BindAction(
				MoveAction,
				ETriggerEvent::Triggered,
				this,
				&ABCCharacterPlayer::Move
			);
		}
		
		//Look
		if (ensure(LookAction))
		{
			EnhancedInputComponent->BindAction(
				LookAction,
				ETriggerEvent::Triggered,
				this,
				&ABCCharacterPlayer::Look
			);
		}
		
		//Jump
		if (ensure(JumpAction))
		{
			EnhancedInputComponent->BindAction(
				JumpAction,
				ETriggerEvent::Started,
				this,
				&ABCCharacterPlayer::Jump
			);

			EnhancedInputComponent->BindAction(
				JumpAction,
				ETriggerEvent::Completed,
				this,
				&ABCCharacterPlayer::StopJumping
			);
		}

		//Primary
		if (ensure(PrimaryAction))
		{
			EnhancedInputComponent->BindAction(
				PrimaryAction,
				ETriggerEvent::Started,
				this,
				&ABCCharacterPlayer::StartPrimaryAction
			);

			EnhancedInputComponent->BindAction(
				PrimaryAction,
				ETriggerEvent::Completed,
				this,
				&ABCCharacterPlayer::StopPrimaryAction
			);
		}

		//Secondary
		if (ensure(SecondaryAction))
		{
			EnhancedInputComponent->BindAction(
				SecondaryAction,
				ETriggerEvent::Started,
				this,
				&ABCCharacterPlayer::StartSecondaryAction
			);

			EnhancedInputComponent->BindAction(
				SecondaryAction,
				ETriggerEvent::Completed,
				this,
				&ABCCharacterPlayer::StopSecondaryAction
			);
		}
		

		//Utility
		if (ensure(UtilityAction))
		{
			EnhancedInputComponent->BindAction(
				UtilityAction,
				ETriggerEvent::Started,
				this,
				&ABCCharacterPlayer::StartUtilityAction
			);

			EnhancedInputComponent->BindAction(
				UtilityAction,
				ETriggerEvent::Completed,
				this,
				&ABCCharacterPlayer::StopUtilityAction
			);
		}

	}
}

void ABCCharacterPlayer::Move(const FInputActionValue& Value)
{
	if (bIsLanding)
	{
		return;
	}

	//입력 좌표계 값
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller == nullptr)
		return;
	// controller의 rotation
	const FRotator Rotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);
	// Rotator->Vector로 변환
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);

}

void ABCCharacterPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ABCCharacterPlayer::Jump()
{
	if (bIsLanding)
	{
		return;
	}

	Super::Jump();
}

void ABCCharacterPlayer::StopJumping()
{
	Super::StopJumping();
}

void ABCCharacterPlayer::StartPrimaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::StopPrimaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::StartSecondaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::StopSecondaryAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::StartUtilityAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::StopUtilityAction(const FInputActionValue& Value)
{
}

void ABCCharacterPlayer::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	//bIsLanding = true;
}

void ABCCharacterPlayer::FinishLanding()
{
	bIsLanding = false;
}
