#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GiftDefinition.generated.h"

class UGameplayAbility;

/**
 * DataAsset defining one of the four Innate Inborn Gifts (Sword, Mind, Magic, Physical).
 */
UCLASS(BlueprintType)
class MODERNAWAKENING_API UGiftDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	FGameplayTag GiftTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift", meta = (MultiLine = true))
	FText Description;

	/** Training XP multiplier applied when cultivating a technique aligned with this gift. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	float AlignedTechniqueMultiplier = 1.5f;

	/** Initial attribute bonuses granted at character setup (e.g., Strength, Agility, Precision). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	TMap<FName, float> StartingStatBonuses;

	/** Signature GameplayAbilities granted immediately when choosing this Innate Gift. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	TArray<TSubclassOf<UGameplayAbility>> StarterAbilities;

	/** Extra GameplayTags unlocked for dialogue checks and world interactions. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift")
	FGameplayTagContainer DialogueAndWorldTags;
};
