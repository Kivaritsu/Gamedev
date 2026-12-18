#include "Cultivation/CultivationComponent.h"
#include "Cultivation/GiftDefinition.h"
#include "Cultivation/TechniqueDefinition.h"
#include "Core/MAGameplayTags.h"

UCultivationComponent::UCultivationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCultivationComponent::InitializeCharacterSetup(UGiftDefinition* ChosenGift, FGameplayTag ChosenMethodTag, UTechniqueDefinition* StartingTechnique)
{
	InnateGift = ChosenGift;
	LearnedTechniques.Empty();
	CurrentRealmTier = 0;
	HeartCircleRank = (ChosenMethodTag == MAGameplayTags::Cultivation_Method_WesternHeartCircle) ? 1 : 0;
	CoreEssenceProgress = 0.0f;
	bAtBottleneck = false;
	bDualCoreUnlocked = false;

	// Only standard methods are selectable during New Game setup; Dual-Core remains hidden.
	if (ChosenMethodTag == MAGameplayTags::Cultivation_Method_EasternDantian ||
		ChosenMethodTag == MAGameplayTags::Cultivation_Method_WesternHeartCircle)
	{
		PrimaryMethodTag = ChosenMethodTag;
	}
	else
	{
		PrimaryMethodTag = MAGameplayTags::Cultivation_Method_EasternDantian;
	}

	if (StartingTechnique && !StartingTechnique->bIsHiddenTechnique && LearnTechnique(StartingTechnique))
	{
		ActiveTechniqueTag = StartingTechnique->TechniqueTag;
	}
}

bool UCultivationComponent::CanLearnTechnique(const UTechniqueDefinition* Technique) const
{
	if (!Technique || !Technique->TechniqueTag.IsValid())
	{
		return false;
	}

	if (Technique->bIsHiddenTechnique && !bDualCoreUnlocked)
	{
		return false;
	}

	if (bDualCoreUnlocked || !Technique->CultivationMethodTag.IsValid())
	{
		return true;
	}

	return Technique->CultivationMethodTag == PrimaryMethodTag;
}

bool UCultivationComponent::LearnTechnique(UTechniqueDefinition* NewTechnique)
{
	if (!CanLearnTechnique(NewTechnique) || LearnedTechniques.Contains(NewTechnique->TechniqueTag))
	{
		return false;
	}

	FTechniqueProgress Progress;
	Progress.Technique = NewTechnique;
	Progress.MasteryRank = 1;
	Progress.CurrentXP = 0.0f;
	LearnedTechniques.Add(NewTechnique->TechniqueTag, Progress);
	return true;
}

bool UCultivationComponent::SetActiveTechnique(FGameplayTag TechniqueTag)
{
	if (!LearnedTechniques.Contains(TechniqueTag))
	{
		return false;
	}

	ActiveTechniqueTag = TechniqueTag;
	return true;
}

void UCultivationComponent::AddTrainingProgress(float BaseAmount, bool bHasDualCultivationBonus)
{
	if (BaseAmount <= 0.0f)
	{
		return;
	}

	FTechniqueProgress* ActiveProgress = LearnedTechniques.Find(ActiveTechniqueTag);
	if (!ActiveProgress || !ActiveProgress->Technique)
	{
		return;
	}

	const UTechniqueDefinition* TechDef = ActiveProgress->Technique;
	const float EffectiveAmount = BaseAmount * ComputeTrainingMultiplier(TechDef, bHasDualCultivationBonus);

	if (ActiveProgress->MasteryRank < TechDef->MaxMasteryRank)
	{
		ActiveProgress->CurrentXP += EffectiveAmount;
		const float RequiredXP = TechDef->BaseXPPerRank * static_cast<float>(ActiveProgress->MasteryRank);
		while (ActiveProgress->CurrentXP >= RequiredXP && ActiveProgress->MasteryRank < TechDef->MaxMasteryRank)
		{
			ActiveProgress->CurrentXP -= RequiredXP;
			ActiveProgress->MasteryRank++;
			OnTechniqueRankUp.Broadcast(ActiveTechniqueTag, ActiveProgress->MasteryRank);
		}
	}

	if (!bAtBottleneck)
	{
		const int32 StageScale = FMath::Max(1, CurrentRealmTier + HeartCircleRank);
		const float RealmCap = TechDef->BreakthroughThreshold * static_cast<float>(StageScale);
		CoreEssenceProgress = FMath::Min(CoreEssenceProgress + EffectiveAmount, RealmCap);
		if (CoreEssenceProgress >= RealmCap)
		{
			bAtBottleneck = true;
		}
	}
}

bool UCultivationComponent::TryBreakthrough()
{
	if (!bAtBottleneck)
	{
		return false;
	}

	const FTechniqueProgress* ActiveProgress = LearnedTechniques.Find(ActiveTechniqueTag);
	const FGameplayTag ActiveMethod = (ActiveProgress && ActiveProgress->Technique && ActiveProgress->Technique->CultivationMethodTag.IsValid())
		? ActiveProgress->Technique->CultivationMethodTag
		: PrimaryMethodTag;

	const int32 PrevRealm = CurrentRealmTier;
	const int32 PrevCircle = HeartCircleRank;
	AdvanceCoreMilestone(ActiveMethod);

	if (CurrentRealmTier == PrevRealm && HeartCircleRank == PrevCircle)
	{
		return false;
	}

	CoreEssenceProgress = 0.0f;
	bAtBottleneck = false;
	OnRealmBreakthrough.Broadcast(CurrentRealmTier, GetCurrentRealmTag());
	return true;
}

bool UCultivationComponent::UnlockHiddenDualCore(bool bHasRequiredHiddenRecords, bool bHighHiddenConditionsMet)
{
	if (bDualCoreUnlocked || !bHasRequiredHiddenRecords || !bHighHiddenConditionsMet)
	{
		return false;
	}

	bDualCoreUnlocked = true;
	PrimaryMethodTag = MAGameplayTags::Cultivation_Method_HiddenDualCore;

	// Ensure both Dantian and Heart Circle baselines exist once Dual-Core awakens.
	if (HeartCircleRank == 0)
	{
		HeartCircleRank = 1;
	}

	OnHiddenDualCoreUnlocked.Broadcast();
	return true;
}

FGameplayTag UCultivationComponent::GetCurrentRealmTag() const
{
	static const FGameplayTag RealmTags[] = {
		MAGameplayTags::Cultivation_Realm_Dormant,
		MAGameplayTags::Cultivation_Realm_Awakened,
		MAGameplayTags::Cultivation_Realm_Tempered,
		MAGameplayTags::Cultivation_Realm_Resonant,
		MAGameplayTags::Cultivation_Realm_Transcendent
	};

	const int32 ClampedIndex = FMath::Clamp(CurrentRealmTier, 0, UE_ARRAY_COUNT(RealmTags) - 1);
	return RealmTags[ClampedIndex];
}

float UCultivationComponent::ComputeTrainingMultiplier(const UTechniqueDefinition* Technique, bool bHasDualCultivationBonus) const
{
	float Multiplier = 1.0f;
	if (InnateGift && Technique && Technique->AlignedGiftTag.IsValid() && Technique->AlignedGiftTag == InnateGift->GiftTag)
	{
		Multiplier *= InnateGift->AlignedTechniqueMultiplier;
	}

	if (bHasDualCultivationBonus)
	{
		Multiplier *= 1.25f;
	}

	return Multiplier;
}

void UCultivationComponent::AdvanceCoreMilestone(const FGameplayTag& ActiveMethodTag)
{
	const bool bAdvanceDantian = bDualCoreUnlocked || ActiveMethodTag == MAGameplayTags::Cultivation_Method_EasternDantian;
	const bool bAdvanceCircle = bDualCoreUnlocked || ActiveMethodTag == MAGameplayTags::Cultivation_Method_WesternHeartCircle;

	if (bAdvanceDantian && CurrentRealmTier < 4)
	{
		CurrentRealmTier++;
	}

	if (bAdvanceCircle && HeartCircleRank < 9)
	{
		HeartCircleRank++;
	}
}
