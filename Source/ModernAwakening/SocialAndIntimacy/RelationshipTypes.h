#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "RelationshipTypes.generated.h"

/** 6-axis relationship & psychological state tracked per major NPC. */
USTRUCT(BlueprintType)
struct FNPCRelationshipState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship", meta = (ClampMin = "0", ClampMax = "100"))
	float Affinity = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship", meta = (ClampMin = "0", ClampMax = "100"))
	float Trust = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship", meta = (ClampMin = "-100", ClampMax = "100"))
	float Respect = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship", meta = (ClampMin = "0", ClampMax = "100"))
	float Attraction = 0.0f;

	/** Tracks moral/psychological erosion induced by the player in the dark dystopian world. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship|Dark", meta = (ClampMin = "0", ClampMax = "100"))
	float Corruption = 0.0f;

	/** Tracks compliance driven by force, blackmail, or intimidation. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship|Dark", meta = (ClampMin = "0", ClampMax = "100"))
	float SubmissionFear = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	int32 IntimateEncountersCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	bool bExclusivePartner = false;
};

/** Dual-layer reputation for corrupted public institutions vs. hidden agendas. */
USTRUCT(BlueprintType)
struct FFactionStanding
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FGameplayTag FactionTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction", meta = (ClampMin = "-100", ClampMax = "100"))
	float PublicReputation = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction", meta = (ClampMin = "0", ClampMax = "100"))
	float HiddenAgendaIntel = 0.0f;
};

/** Tracks player criminal activity, notoriety, and corruption across the dystopian city. */
USTRUCT(BlueprintType)
struct FPlayerInfamyState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crime", meta = (ClampMin = "0", ClampMax = "100"))
	float DistrictHeat = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crime", meta = (ClampMin = "0", ClampMax = "100"))
	float UnderworldNotoriety = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crime", meta = (ClampMin = "0", ClampMax = "100"))
	float CorruptionAlignment = 0.0f;
};

UENUM(BlueprintType)
enum class EIntimacyPresentationMode : uint8
{
	Full3DAnimated UMETA(DisplayName = "Full 3D FPP Animated"),
	FadeToBlack    UMETA(DisplayName = "Fade To Black / Narrative")
};

UENUM(BlueprintType)
enum class EIntimacyApproach : uint8
{
	Consensual              UMETA(DisplayName = "Consensual"),
	SeductionOrManipulation UMETA(DisplayName = "Seduction / Manipulation"),
	Corrupted               UMETA(DisplayName = "Corrupted Bond"),
	Forced                  UMETA(DisplayName = "Forced / Coercive")
};
