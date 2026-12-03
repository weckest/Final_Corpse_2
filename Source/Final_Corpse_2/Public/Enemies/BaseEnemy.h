#pragma once

#include "CoreMinimal.h"
#include "Data/GameplayEventData.h"
#include "GameFramework/Character.h"
#include "BaseEnemy.generated.h"

class APlayerCharacter;
class UEnemyStatsComponent;
class UBehaviorTree;
class UAnimMontage;

UCLASS()
class FINAL_CORPSE_2_API ABaseEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseEnemy();
	
	UFUNCTION(BlueprintPure, Category="Enemy|Spawn")
	bool isSpawning() const { return bIsSpawning; };

protected:
	// spawn stuff
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Spawn")
	TObjectPtr<UAnimMontage> SpawnMontage;
	
	UFUNCTION()
	void OnSpawnMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
	void EndSpawnAnimation();
	
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Spawn")
	float SpawnAnimheightOffset = 0.0f;
	
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UEnemyStatsComponent> EnemyStats;
	
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Attack")
	TObjectPtr<UAnimMontage> AttackMontage;
	
	UPROPERTY(EditDefaultsOnly, Category="Animation")
	TObjectPtr<UAnimMontage> DeathMontage;
	
	UPROPERTY(EditDefaultsOnly, Category="Animation")
	float CorpseLingerTime = 0.5f;
	
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Attack", meta = (ClampMin="0"))
	float HitRangeTolerance = 50.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Attack", meta = (ClampMin="0", ClampMax="180"))
	float HitHalfAngle = 60.0f;

	virtual void Die();
	
	APlayerCharacter* GetTargetPlayer();
	
	bool SendPlayerDamage(float Damage);
	
	UPROPERTY(EditDefaultsOnly, Category="Hit Flash")
	TObjectPtr<UMaterialInterface> HitFlashMaterial;
	
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> HitFlashMID;
	
	void PlayHitFlash();

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category= "Enemy|Attack")
	virtual void Attack();
	
	UFUNCTION(BlueprintCallable, Category= "Enemy|Attack")
	virtual void ApplyAttackHit();
	
	UFUNCTION(BlueprintPure, Category= "Enemy|Attack")
	bool CanAttack() const;
	
	UFUNCTION()
	void HandleGameplayEvent(const FGameplayEventData& EventData);
	
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void CheckDeath();
	
	UFUNCTION(BlueprintPure, Category= "Enemy")
	bool isDead()const {return bIsDead;};
	
	UFUNCTION(BlueprintPure, Category= "Enemy")
	UEnemyStatsComponent* GetEnemyStats() const {return EnemyStats;};
	
	UBehaviorTree* GetBehaviorTree() const {return BehaviorTree;};
	
	UFUNCTION(BlueprintPure, Category= "Enemy|Rewards")
	float GetGoldValue() const;

	UFUNCTION(BlueprintPure, Category= "Enemy|Rewards")
	float GetScoreValue() const;
	
	UFUNCTION(BlueprintPure, Category="Enemy|Attack")
	float GetAttackDamage() const;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "SFX")
	FName AttackSFX;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "SFX")
	FName WalkSFX;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "SFX")
	FName DeathSFX;
	
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Attack")
	float AttackReachHeight = 350.0f;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Enemy|Attack")
	bool IsPlayerInAttackRange(float ExtraRange = 0.0f) const;

private:
	
	float DifficultyMult = 1.0f;
	float RewardMultiplier = 1.0f;
	
	FVector DefaultMeshLocation;
	
	bool bIsSpawning = false;
	
	float LastAttackTime = -1000.0f;
	
	UPROPERTY()
	TObjectPtr<APlayerCharacter> ListenedPlayer;
	
	UPROPERTY(EditDefaultsOnly, Category="Ai")
	TObjectPtr<UBehaviorTree> BehaviorTree;
	
	bool bIsDead = false;
	
	bool bHitAppliedThisSwing = false;
};