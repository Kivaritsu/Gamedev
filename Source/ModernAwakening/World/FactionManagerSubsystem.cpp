#include "World/FactionManagerSubsystem.h"
#include "Core/MAGameplayTags.h"

void UFactionManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const FGameplayTag InitialFactions[] = {
		MAGameplayTags::Faction_CityBureau,
		MAGameplayTags::Faction_SilverHaloGuild,
		MAGameplayTags::Faction_AetherCorpRND,
		MAGameplayTags::Faction_CrimsonSyndicate
	};

	for (const FGameplayTag& Tag : InitialFactions)
	{
		FFactionStanding Entry;
		Entry.FactionTag = Tag;
		FactionStandings.Add(Tag, Entry);
	}
}

void UFactionManagerSubsystem::ModifyFactionStanding(FGameplayTag FactionTag, float PublicRepDelta, float HiddenIntelDelta)
{
	FFactionStanding& Standing = FactionStandings.FindOrAdd(FactionTag);
	Standing.FactionTag = FactionTag;
	Standing.PublicReputation = FMath::Clamp(Standing.PublicReputation + PublicRepDelta, -100.0f, 100.0f);
	Standing.HiddenAgendaIntel = FMath::Clamp(Standing.HiddenAgendaIntel + HiddenIntelDelta, 0.0f, 100.0f);
	OnFactionStandingChanged.Broadcast(FactionTag, Standing);
}

FFactionStanding UFactionManagerSubsystem::GetFactionStanding(FGameplayTag FactionTag) const
{
	if (const FFactionStanding* Found = FactionStandings.Find(FactionTag))
	{
		return *Found;
	}
	return FFactionStanding();
}

ECityHeatTier UFactionManagerSubsystem::EvaluateHeatTier(float DistrictHeat) const
{
	if (DistrictHeat >= 60.0f) return ECityHeatTier::SyndicateBounty;
	if (DistrictHeat >= 25.0f) return ECityHeatTier::CorruptPatrols;
	return ECityHeatTier::Clear;
}

bool UFactionManagerSubsystem::TryBribeEnforcers(FPlayerInfamyState& InOutInfamy, float HeatReduction)
{
	if (InOutInfamy.DistrictHeat <= 0.0f)
	{
		return false;
	}

	InOutInfamy.DistrictHeat = FMath::Clamp(InOutInfamy.DistrictHeat - HeatReduction, 0.0f, 100.0f);
	InOutInfamy.CorruptionAlignment = FMath::Clamp(InOutInfamy.CorruptionAlignment + 4.0f, 0.0f, 100.0f);
	ModifyFactionStanding(MAGameplayTags::Faction_CityBureau, 5.0f, 3.0f);
	return true;
}
