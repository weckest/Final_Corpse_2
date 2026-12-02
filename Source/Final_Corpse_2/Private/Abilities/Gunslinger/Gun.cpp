// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Gunslinger/Gun.h"

#include "DrawDebugHelpers.h"
#include "SAdvancedTransformInputBox.h"
#include "Abilities/PlayerStats.h"
#include "Animation/AnimInstance.h"
#include "Character/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Enemies/BaseEnemy.h"
#include "Enemies/EnemyStatsComponent.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
UGun::UGun()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryComponentTick.bCanEverTick = true;
}

UGun::~UGun()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 6.0f, FColor::Red, FString::Printf(TEXT("GUN REMOVED")));
	}
}

void UGun::Shoot(AActor* AbilityUser)
{
	if (Cast<APlayerCharacter>(AbilityUser)->GetMesh()->GetAnimInstance()->Montage_IsPlaying(nullptr))
	{
		return;
	}
	else if (CurrentCooldownTime > 0.0f)
	{
		return;
	} 
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(AbilityUser))
	{
		if (UPlayerStats* PlayerStats = AbilityUser->FindComponentByClass<UPlayerStats>())
		{
			if (!bIsReady) return;
			CurrentCooldownTime = CooldownTime * PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Cooldown")));
			bIsReady = false;
			Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Primary.Used")), Player, nullptr, 0.0f});
			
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
				
				if (!GetWorld() || !Asset) return;

				// 1. Load the base decal material you created in Step 1
				// (Right-click M_BaseDecal in Content Browser -> Copy Reference to verify this path)
				UMaterialInterface* BaseDecalMat = LoadObject<UMaterialInterface>(
					nullptr, 
					TEXT("/Game/M_BaseDecal.M_BaseDecal")
				);

				if (!BaseDecalMat) return;

				// 2. Create a Dynamic Material Instance and inject your UTexture2D
				UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseDecalMat, this);
				DynMat->SetTextureParameterValue(FName("DecalTexture"), Asset);

				// 3. Spawn the decal at the target location
				FVector DecalSize(64.0f, 128.0f, 128.0f); // X = Projection Depth, Y = Width, Z = Height
				UGameplayStatics::SpawnDecalAtLocation(
					GetWorld(),
					DynMat,
					DecalSize,
					bHit ? HitResult.ImpactPoint : BulletEnd,
					FRotator(ESlateTransformComponent::Rotation),
					0.0f // Lifespan in seconds (0.0f = stays forever)
				);
			}
		
			// FVector StartLocation;
			// FRotator ViewRotation;
			//
			// AbilityUser->GetActorEyesViewPoint(StartLocation, ViewRotation);
			//
			// FVector ForwardVector = ViewRotation.Vector() + FVector{0.0f, 0.0f, 0.25f};
			// FVector RightVector = ViewRotation.RotateVector(FVector::RightVector);
			//
			// FVector EndLocation = StartLocation + (ForwardVector * AbilityRange);
			//
			// FCollisionQueryParams TraceParams;
			// TraceParams.AddIgnoredActor(AbilityUser);

			// Calculate the angular distance between each pellet.
			// float BulletSpreadStep = Bullets > 1 ? Spread / (Bullets - 1) : 0.0f;
			//
			// for (int i = 0; i < Bullets; i++)
			// {
			// 	// Center the spread around the player's forward direction.
			// 	float SpreadAngle = -(Spread / 2.0f) + (BulletSpreadStep * i);
			//
			// 	// Rotate the forward direction around the camera's up axis.
			// 	FVector BulletDirection = ForwardVector.RotateAngleAxis(
			// 		SpreadAngle,
			// 		FVector::UpVector
			// 	);
			//
			// 	FVector BulletEnd = StartLocation + (BulletDirection * AbilityRange);
			//
			// 	FHitResult HitResult;
			//
			// 	bool bHit = AbilityUser->GetWorld()->LineTraceSingleByChannel(
			// 		HitResult,
			// 		StartLocation,
			// 		BulletEnd,
			// 		ECC_Visibility,
			// 		TraceParams
			// 	);
			//
			// 	FColor LineColor = bHit ? FColor::Green : FColor::Red;
			//
			// 	DrawDebugLine(
			// 		AbilityUser->GetWorld(),
			// 		StartLocation,
			// 		BulletEnd,
			// 		LineColor,
			// 		false,
			// 		5.0f,
			// 		0,
			// 		1.5f
			// 	);
			//
			// 	if (!bHit) continue;
			//
			// 	AActor* HitActor = HitResult.GetActor();
			//
			// 	if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(HitActor))
			// 	{
			// 		UEnemyStatsComponent* EnemyStats = Enemy->GetComponentByClass<UEnemyStatsComponent>();
			// 		float DealtDamage = Damage * AbilityUser->GetComponentByClass<UPlayerStats>()->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Damage")));
			// 	
			// 		APlayerCharacter* Player = Cast<APlayerCharacter>(AbilityUser);
			// 		Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Enemy.DamageRequest")), Player, HitActor, DealtDamage});
			// 	}
			// }
		}
	}
}

void UGun::Ability(AActor* AbilityUser)
{
	if (!AbilityUser) return;
	
	Shoot(AbilityUser);
}

// Called every frame
void UGun::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	CurrentCooldownTime = FMath::Clamp(CurrentCooldownTime -= DeltaTime, 0.0f, CooldownTime);
	
	
	if (CurrentCooldownTime <= 0.0f && !bIsReady)
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner()))
		{
			Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Primary.Ready")), Player, nullptr, 0.0f});
			bIsReady = true;
		}
	}
}

 