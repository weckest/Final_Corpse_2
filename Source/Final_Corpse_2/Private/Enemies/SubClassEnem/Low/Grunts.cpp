// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SubClassEnem/Low/Grunts.h"

#include "Enemies/EnemyStatsComponent.h"


// Sets default values
AGrunts::AGrunts()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	EnemyStats->BaseGold = 5.0f;
	EnemyStats->BaseScore = 100;
}

// Called when the game starts or when spawned
void AGrunts::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGrunts::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AGrunts::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
