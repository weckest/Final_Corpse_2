// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Gunslinger/Gun.h"

#include "DrawDebugHelpers.h"
#include "NiagaraComponentPoolMethodEnum.h"
#include "NiagaraFunctionLibrary.h"
#include "SAdvancedTransformInputBox.h"
#include "Abilities/PlayerStats.h"
#include "Animation/AnimInstance.h"
#include "Audio/USFXSubsystem.h"
#include "Character/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Enemies/BaseEnemy.h"
#include "Enemies/EnemyStatsComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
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
				// DrawDebugLine(
				// 	AbilityUser->GetWorld(),
				// 	MuzzleLocation,
				// 	bHit ? HitResult.ImpactPoint : BulletEnd,
				// 	LineColor,
				// 	false,
				// 	5.0f,
				// 	0,
				// 	1.5f
				// );
				
				if (GunSmoke) {
					UNiagaraFunctionLibrary::SpawnSystemAtLocation(
						GetWorld(),
						GunSmoke,
						MuzzleLocation,
						BulletDirection.ToOrientationRotator(),
						FVector(1.0f),
						true,
						true,
						ENCPoolMethod::None
					);
				}

				if (!bHit) continue;

				AActor* HitActor = HitResult.GetActor();
				if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(HitActor))
				{
					float DealtDamage = Damage * DamageMultiplier;
					Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Enemy.DamageRequest")), Player, HitActor, DealtDamage});
				}
				
				if (!GetWorld() || !Asset) continue;

				UMaterialInterface* BaseDecalMat = LoadObject<UMaterialInterface>(
					nullptr, 
					TEXT("/Game/Materials/M_BaseDecal.M_BaseDecal")
				);

				if (!BaseDecalMat) continue;

				UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseDecalMat, this);
				if (DynMat)
				{
					DynMat->SetTextureParameterValue(FName("DecalTexture"), Asset);

					float TextureWidth = 252.0f;
					float TextureHeight = 240.0f;

					float Scale = 0.15f; 
					float ProjectionDepth = 50.0f;

					FVector DecalSize(
						ProjectionDepth, 
						(TextureWidth * Scale) * 0.5f, 
						(TextureHeight * Scale) * 0.5f
					);

					FRotator DecalRotation = FRotationMatrix::MakeFromX(-HitResult.ImpactNormal).Rotator();

					UGameplayStatics::SpawnDecalAtLocation(
						GetWorld(),
						DynMat,
						DecalSize,
						HitResult.ImpactPoint,
						DecalRotation,
						0.0f
					);
				}
			}
			
			if (UGameInstance* GI = Player->GetGameInstance())
			{
				if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
				{
					SFXSys->PlaySFXAtLocation(FireSFX, Player->GetActorLocation());
				}
			}
			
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

 