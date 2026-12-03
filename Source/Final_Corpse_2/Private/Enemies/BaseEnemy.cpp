// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BaseEnemy.h"

#include "Character/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Enemies/EnemyStatsComponent.h"
#include "Enemies/AiControllers/BaseAiController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"

#include "Audio/USFXSubsystem.h"

#include "Components/CapsuleComponent.h"

#include "Core/FinalCorpse2GameMode.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"


// Sets default valu
ABaseEnemy::ABaseEnemy()
{
	PrimaryActorTick.bCanEverTick = false;

	EnemyStats = CreateDefaultSubobject<UEnemyStatsComponent>(
		TEXT("EnemyStats"));
	
	AIControllerClass = ABaseAiController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	
	GetCharacterMovement()->DefaultLandMovementMode = MOVE_NavWalking;
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	GetMesh()->bEnableUpdateRateOptimizations = true;
	GetMesh()->SetGenerateOverlapEvents(false);
	
	bUseControllerRotationYaw = false;
	UCharacterMovementComponent* Move = GetCharacterMovement();
	
	Move->bOrientRotationToMovement = true;
	Move->bUseControllerDesiredRotation = true;
	Move->RotationRate = FRotator(0.f, 540.f, 0.f);
	
	Move->bUseRVOAvoidance = true;
	Move->AvoidanceConsiderationRadius = 250.f;
	Move->AvoidanceWeight = 0.5f;
}

void ABaseEnemy::OnSpawnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	EndSpawnAnimation();
}

void ABaseEnemy::EndSpawnAnimation()
{
	bIsSpawning = false;
	
	if (SpawnAnimheightOffset != 0.f)
	{
		GetMesh()->SetRelativeLocation(DefaultMeshLocation);
	}
	GetCharacterMovement()->SetDefaultMovementMode();
}

void ABaseEnemy::PlayHitFlash()
{
	if (HitFlashMID)
	{
		HitFlashMID->SetScalarParameterValue(TEXT("HitTime"), GetWorld()->GetTimeSeconds());
	}
}

// Called when the game starts or when spawned
void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (const AFinalCorpse2GameMode* GM = GetWorld()->GetAuthGameMode<AFinalCorpse2GameMode>())
	{
		DifficultyMult = GM->GetDifficultyMultiplier();
		RewardMultiplier = GM->GetRewardMultiplier();
	}
	
	if (EnemyStats)
	{
		EnemyStats->MaxHealth = EnemyStats->BaseMaxHealth * DifficultyMult;
		EnemyStats->CurrentHealth = EnemyStats->MaxHealth;
		
		GetCharacterMovement()->MaxWalkSpeed = EnemyStats->BaseMoveSpeed;
	}
	
	ListenedPlayer = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this,0));
	if (ListenedPlayer)
	{
		ListenedPlayer->GamePlayEvent.AddDynamic(this, &ABaseEnemy::HandleGameplayEvent);
	}
	
	if (SpawnMontage)
	{
		bIsSpawning = true;
		GetCharacterMovement()->DisableMovement();
		
		DefaultMeshLocation = GetMesh()->GetRelativeLocation();
		GetMesh()->SetRelativeLocation(DefaultMeshLocation + FVector(0.f,0.f,SpawnAnimheightOffset));
		
		const float Length = PlayAnimMontage(SpawnMontage);
		UAnimInstance* Anim = GetMesh()->GetAnimInstance();
		
		if (Length >0.0f && Anim)
		{
			FOnMontageEnded EndDelegate;
			EndDelegate.BindUObject(this, &ABaseEnemy::OnSpawnMontageEnded);
			Anim->Montage_SetEndDelegate(EndDelegate, SpawnMontage);
		}
		else
		{
			EndSpawnAnimation();
		}
	}
	
	if (HitFlashMaterial)
	{
		HitFlashMID = UMaterialInstanceDynamic::Create(HitFlashMaterial, this);
		HitFlashMID->SetScalarParameterValue(TEXT("HitTime"), -100.f);
		GetMesh()->SetOverlayMaterial(HitFlashMID);
	}

}

void ABaseEnemy::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	
	if (ListenedPlayer)
	{
		ListenedPlayer->GamePlayEvent.RemoveDynamic(this, &ABaseEnemy::HandleGameplayEvent);
	}
	Super::EndPlay(EndPlayReason);
}


// Called every frame
void ABaseEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseEnemy::Attack()
{
	if (!CanAttack()) return;
	
	LastAttackTime = GetWorld()->GetTimeSeconds();
	bHitAppliedThisSwing = false;
	
	if (AttackMontage)
	{
		const float MontageDuration = PlayAnimMontage(AttackMontage);
		UE_LOG(LogTemp, Warning, TEXT("Montage Duration: %f"), MontageDuration);
		PlayAnimMontage(AttackMontage);
		
	} else
	{
		UE_LOG(LogTemp, Warning, TEXT("AttackMontage is not set for %s"), *GetName());
		ApplyAttackHit();
	}
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFXAtLocation(AttackSFX, GetActorLocation());
		}
	}
}

void ABaseEnemy::ApplyAttackHit()
{
	if (bIsDead || !EnemyStats) return;
	
	APlayerCharacter* Player = GetTargetPlayer();
	if (!Player)return;
	
	// reach in reach and in front
	if (!IsPlayerInAttackRange(HitRangeTolerance)) return;
	
	const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
	const float MinDot = FMath::Cos(FMath::DegreesToRadians(HitHalfAngle));
	if (FVector::DotProduct(GetActorForwardVector().GetSafeNormal2D(), ToPlayer.GetSafeNormal2D())< MinDot)return;
	
	SendPlayerDamage(GetAttackDamage());
}

bool ABaseEnemy::CanAttack() const
{
	if (bIsDead || !EnemyStats || bIsSpawning) return false;
	
	const float Cooldown = 1.0f / FMath::Max(EnemyStats->BaseAttackSpeed, 0.01f);
	return GetWorld()->GetTimeSeconds() - LastAttackTime >= Cooldown;
}

void ABaseEnemy::HandleGameplayEvent(const FGameplayEventData& EventData)
{
	static const FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Event.Enemy.DamageRequest"));
	if (EventData.EventTag != DamageTag  || EventData.Target != this) return;
	
	if (bIsDead || !EnemyStats) return;
	
	ListenedPlayer->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Hit")), 
		EventData.Actor, this, EventData.Magnitude});
	
	// brackets for future damage calculations
	float damageDealt = (EventData.Magnitude);
	
	EnemyStats->CurrentHealth -= damageDealt;
	
	PlayHitFlash();
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Damage Dealt: %.2f"), damageDealt));
	}
	
	ListenedPlayer->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Damaged")), 
		ListenedPlayer, this, damageDealt});
	
	CheckDeath();
}

void ABaseEnemy::CheckDeath()
{
	if (bIsDead || !EnemyStats ) return;
	
	if (EnemyStats->CurrentHealth <= 0.0f)
	{
		Die();
	}
}

float ABaseEnemy::GetGoldValue() const
{
	return EnemyStats ? EnemyStats->BaseGold * RewardMultiplier : 0.0f;
}

float ABaseEnemy::GetScoreValue() const
{
	return EnemyStats ? EnemyStats->BaseScore * RewardMultiplier : 0.0f;
}

float ABaseEnemy::GetAttackDamage() const
{
	return EnemyStats ? EnemyStats->BaseAttack * DifficultyMult : 0.0f;
}

bool ABaseEnemy::IsPlayerInAttackRange(float ExtraRange) const
{
	if (!EnemyStats || !ListenedPlayer) return false;
	
	const FVector ToPlayer = ListenedPlayer->GetActorLocation() - GetActorLocation();
	const float Reach = EnemyStats->BaseAttackRange + ExtraRange;
	
	return ToPlayer.SizeSquared2D() <= Reach * Reach && FMath::Abs(ToPlayer.Z) <= AttackReachHeight;
}

void ABaseEnemy::Die()
{
	bIsDead = true;
	
	if (ListenedPlayer)
	{
		ListenedPlayer->GamePlayEvent.Broadcast({
			FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Killed")),
			ListenedPlayer,
			this,
			GetGoldValue()
		});
	}
	

	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFXAtLocation(DeathSFX, GetActorLocation());
		}
	}

	DetachFromControllerPendingDestroy();
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	StopAnimMontage();
	
	const float Length = DeathMontage ? PlayAnimMontage(DeathMontage) : 0.0f;
	if (Length > 0.0f)
	{
		SetLifeSpan(Length + CorpseLingerTime);
	}
	else
	{
		Destroy();
	}

}

APlayerCharacter* ABaseEnemy::GetTargetPlayer()
{
	if (!ListenedPlayer)
	{
		ListenedPlayer = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this,0));
	}
	return ListenedPlayer;
}

bool ABaseEnemy::SendPlayerDamage(float Damage)
{
	APlayerCharacter* Player = GetTargetPlayer();
	if (!Player || bHitAppliedThisSwing) return false;
	
	bHitAppliedThisSwing = true;
	
	static const FGameplayTag DamageRequestTag = FGameplayTag::RequestGameplayTag(FName("Event.Player.DamageRequest"));
	Player->GamePlayEvent.Broadcast({DamageRequestTag,
	this,Player,
	Damage});
	return true;
}

