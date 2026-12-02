// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Gunslinger/ShotgunSlug.h"

#include "DrawDebugHelpers.h"
#include "Abilities/PlayerStats.h"
#include "Animation/AnimInstance.h"
#include "Character/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Enemies/BaseEnemy.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
UShotgunSlug::UShotgunSlug()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UShotgunSlug::Ability(AActor* AbilityUser)
{
	if (!AbilityUser) return;
	
	Shoot(AbilityUser);
}


// Called when the game starts
void UShotgunSlug::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}




void UShotgunSlug::Shoot(AActor* AbilityUser)
{
	if (!AbilityUser) return;

	if (APlayerCharacter* Player = Cast<APlayerCharacter>(AbilityUser))
	{
		if (Player->GetMesh() && Player->GetMesh()->GetAnimInstance() && Player->GetMesh()->GetAnimInstance()->Montage_IsPlaying(nullptr))
		{
			return;
		}
		if (CurrentCooldownTime > 0.0f)
		{
			return;
		}

		if (UPlayerStats* PlayerStats = AbilityUser->FindComponentByClass<UPlayerStats>())
		{
			if (!bIsReady) return;
			CurrentCooldownTime = CooldownTime * PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Cooldown")));
			Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Secondary.Used")), Player, nullptr, 0.0f});

			FVector CameraLocation;
			FRotator CameraRotation;
			if (APlayerController* PC = Cast<APlayerController>(Player->GetController()))
			{
				PC->GetPlayerViewPoint(CameraLocation, CameraRotation);
			}
			else
			{
				AbilityUser->GetActorEyesViewPoint(CameraLocation, CameraRotation);
			}

			FCollisionQueryParams TraceParams;
			TraceParams.AddIgnoredActor(AbilityUser);

			FVector CameraTraceEnd = CameraLocation + (CameraRotation.Vector() * AbilityRange);
			FHitResult CameraHit;
			FVector TargetPoint = CameraTraceEnd;

			if (AbilityUser->GetWorld()->LineTraceSingleByChannel(CameraHit, CameraLocation, CameraTraceEnd, ECC_Visibility, TraceParams))
			{
				TargetPoint = CameraHit.ImpactPoint;
			}

			FVector MuzzleLocation = Player->GetMesh()->GetSocketLocation(FName("Muzzle_02"));

			FVector BaseShotDirection = (TargetPoint - MuzzleLocation).GetSafeNormal();

			float BulletSpreadStep = Bullets > 1 ? Spread / (Bullets - 1) : 0.0f;
			float DamageMultiplier = PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Damage")));

			for (int32 i = 0; i < Bullets; i++)
			{
				float SpreadAngle = -(Spread / 2.0f) + (BulletSpreadStep * i);

				// Rotate the muzzle-to-target direction for horizontal spread
				FVector BulletDirection = BaseShotDirection.RotateAngleAxis(SpreadAngle, FVector::UpVector);
				FVector BulletEnd = MuzzleLocation + (BulletDirection * AbilityRange);

				FHitResult HitResult;
				bool bHit = AbilityUser->GetWorld()->LineTraceSingleByChannel(
					HitResult,
					MuzzleLocation,
					BulletEnd,
					ECC_Visibility,
					TraceParams
				);

				FColor LineColor = bHit ? FColor::Green : FColor::Red;
				DrawDebugLine(
					AbilityUser->GetWorld(),
					MuzzleLocation,
					bHit ? HitResult.ImpactPoint : BulletEnd,
					LineColor,
					false,
					5.0f,
					0,
					1.5f
				);

				if (!bHit) continue;

				AActor* HitActor = HitResult.GetActor();
				if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(HitActor))
				{
					float DealtDamage = Damage * DamageMultiplier;
					Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Enemy.DamageRequest")), Player, HitActor, DealtDamage});
				}
			}
		}
	}
}

// Called every frame
void UShotgunSlug::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	CurrentCooldownTime = FMath::Clamp(CurrentCooldownTime -= DeltaTime, 0.0f, CooldownTime);
	
	if (CurrentCooldownTime <= 0.0f && !bIsReady)
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner()))
		{
			Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Secondary.Ready")), Player, nullptr, 0.0f});
			bIsReady = true;
		}
	}
}
