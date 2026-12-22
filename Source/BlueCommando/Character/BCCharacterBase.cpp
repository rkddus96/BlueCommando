// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BCCharacterBase.h"

// Sets default values
ABCCharacterBase::ABCCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABCCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABCCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABCCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

