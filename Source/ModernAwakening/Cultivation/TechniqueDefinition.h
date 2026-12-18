#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "TechniqueDefinition.generated.h"

class UGameplayAbility;

/**
 * DataAsset defining a selectable Training / Cultivation Technique manual.
 * Supports Eastern Dantian, Western Heart Mana Circle, and hidden Dual-Core techniques.
 */
UCLASS(BlueprintType)
class MODERNAWAKENING_API UTechniqueDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	FGameplayTag TechniqueTag;

	/** Cultivation tradition required: EasternDantian, WesternHeartCircle, HiddenDualCore, or empty for universal. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	FGameplayTag CultivationMethodTag;

	/** Optional Innate Gift tag granting a training synergy bonus (player can still pick any technique). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	FGameplayTag AlignedGiftTag;

	/** Hidden techniques are excluded from standard starter/dojo menus and require secret discovery. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	bool bIsHiddenTechnique = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique", meta = (MultiLine = true))
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	int32 MaxMasteryRank = 10;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	float BaseXPPerRank = 100.0f;

	/** Essence/XP required per realm or heart-circle stage before hitting a breakthrough bottleneck. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	float BreakthroughThreshold = 250.0f;

	/** Stat gains applied each time a Mastery Rank increases. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	TMap<FName, float> StatGrowthPerRank;

	/** Active/passive abilities unlocked at specific Mastery Ranks (Rank -> Ability). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Technique")
	TMap<int32, TSubclassOf<UGameplayAbility>> MasteryAbilities;
};
