#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CultivationComponent.generated.h"

class UGiftDefinition;
class UTechniqueDefinition;

USTRUCT(BlueprintType)
struct FTechniqueProgress
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UTechniqueDefinition> Technique = nullptr;

	UPROPERTY(BlueprintReadOnly)
	int32 MasteryRank = 1;

	UPROPERTY(BlueprintReadOnly)
	float CurrentXP = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRealmBreakthrough, int32, NewRealmTier, FGameplayTag, NewRealmTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTechniqueRankUp, FGameplayTag, TechniqueTag, int32, NewRank);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHiddenDualCoreUnlocked);

/**
 * Manages Innate Gift, Eastern Dantian vs. Western Heart Mana Circle progression,
 * free technique choice with Gift synergy bonus, and the secret Dual-Core unlock.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MODERNAWAKENING_API UCultivationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCultivationComponent();

	/** Initializes character setup with Innate Gift, Eastern/Western core method, and any starter Technique. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation")
	void InitializeCharacterSetup(UGiftDefinition* ChosenGift, FGameplayTag ChosenMethodTag, UTechniqueDefinition* StartingTechnique);

	/** Returns true if the technique's method requirement is satisfied (or Dual-Core is unlocked). */
	UFUNCTION(BlueprintPure, Category = "Cultivation")
	bool CanLearnTechnique(const UTechniqueDefinition* Technique) const;

	/** Learns a new technique manual if compatible and not already known. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation")
	bool LearnTechnique(UTechniqueDefinition* NewTechnique);

	/** Switches which learned technique receives active training/combat mastery XP. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation")
	bool SetActiveTechnique(FGameplayTag TechniqueTag);

	/** Grants training or combat mastery XP to the active technique and cultivation core. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation")
	void AddTrainingProgress(float BaseAmount, bool bHasDualCultivationBonus = false);

	/** Attempts to break through the current Dantian Realm or Heart Mana Circle bottleneck. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation")
	bool TryBreakthrough();

	/** Unlocks the hidden Dual-Class (Dantian + Heart Mana Circle) path when secret conditions are met. */
	UFUNCTION(BlueprintCallable, Category = "Cultivation|Hidden")
	bool UnlockHiddenDualCore(bool bHasRequiredHiddenRecords, bool bHighHiddenConditionsMet);

	UFUNCTION(BlueprintPure, Category = "Cultivation")
	bool IsAtBreakthroughBottleneck() const { return bAtBottleneck; }

	UFUNCTION(BlueprintPure, Category = "Cultivation")
	int32 GetCurrentRealmTier() const { return CurrentRealmTier; }

	UFUNCTION(BlueprintPure, Category = "Cultivation")
	int32 GetHeartCircleRank() const { return HeartCircleRank; }

	UFUNCTION(BlueprintPure, Category = "Cultivation|Hidden")
	bool IsDualCoreUnlocked() const { return bDualCoreUnlocked; }

	UFUNCTION(BlueprintPure, Category = "Cultivation")
	FGameplayTag GetCurrentRealmTag() const;

	UPROPERTY(BlueprintAssignable, Category = "Cultivation")
	FOnRealmBreakthrough OnRealmBreakthrough;

	UPROPERTY(BlueprintAssignable, Category = "Cultivation")
	FOnTechniqueRankUp OnTechniqueRankUp;

	UPROPERTY(BlueprintAssignable, Category = "Cultivation|Hidden")
	FOnHiddenDualCoreUnlocked OnHiddenDualCoreUnlocked;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	TObjectPtr<UGiftDefinition> InnateGift;

	/** Chosen public method: EasternDantian or WesternHeartCircle (or HiddenDualCore once unlocked). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	FGameplayTag PrimaryMethodTag;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	FGameplayTag ActiveTechniqueTag;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	TMap<FGameplayTag, FTechniqueProgress> LearnedTechniques;

	/** Eastern Dantian progression tier (0..4). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	int32 CurrentRealmTier = 0;

	/** Western Heart Mana Circle count (0..9). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	int32 HeartCircleRank = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	float CoreEssenceProgress = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	bool bAtBottleneck = false;

	/** Hidden feature flag: never exposed in starter setup. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation|Hidden")
	bool bDualCoreUnlocked = false;

private:
	float ComputeTrainingMultiplier(const UTechniqueDefinition* Technique, bool bHasDualCultivationBonus) const;
	void AdvanceCoreMilestone(const FGameplayTag& ActiveMethodTag);
};
