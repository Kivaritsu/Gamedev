#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "SocialAndIntimacy/RelationshipTypes.h"
#include "FactionManagerSubsystem.generated.h"

UENUM(BlueprintType)
enum class ECityHeatTier : uint8
{
	Clear           UMETA(DisplayName = "Clear"),
	CorruptPatrols  UMETA(DisplayName = "Corrupt Bureau Patrols"),
	SyndicateBounty UMETA(DisplayName = "High-Threat Enforcers & Hit Squads")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFactionStandingChanged, FGameplayTag, FactionTag, FFactionStanding, NewStanding);

/**
 * Tracks Public Reputation vs. Hidden Agenda Intel across all corrupted institutions
 * and resolves bribery/enforcement thresholds from DistrictHeat.
 */
UCLASS()
class MODERNAWAKENING_API UFactionManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "City|Factions")
	void ModifyFactionStanding(FGameplayTag FactionTag, float PublicRepDelta, float HiddenIntelDelta);

	UFUNCTION(BlueprintPure, Category = "City|Factions")
	FFactionStanding GetFactionStanding(FGameplayTag FactionTag) const;

	UFUNCTION(BlueprintPure, Category = "City|Crime")
	ECityHeatTier EvaluateHeatTier(float DistrictHeat) const;

	/** Allows bribing corrupt officials or fixers to lower DistrictHeat while raising corruption alignment. */
	UFUNCTION(BlueprintCallable, Category = "City|Crime")
	bool TryBribeEnforcers(UPARAM(ref) FPlayerInfamyState& InOutInfamy, float HeatReduction = 25.0f);

	UPROPERTY(BlueprintAssignable, Category = "City|Factions")
	FOnFactionStandingChanged OnFactionStandingChanged;

private:
	UPROPERTY()
	TMap<FGameplayTag, FFactionStanding> FactionStandings;
};
