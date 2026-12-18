#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "SocialAndIntimacy/RelationshipTypes.h"
#include "DialogueComponent.generated.h"

class AMAPlayerCharacter;

USTRUCT(BlueprintType)
struct FDialogueChoice
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText ChoiceText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName NextNodeId = NAME_None;

	/** Optional GameplayTag required on player (e.g., Gift.Mind, Cultivation.Method.EasternDantian). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Requirements")
	FGameplayTag RequiredPlayerTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Requirements")
	float MinAffinity = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Requirements")
	float MinCorruption = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Effects")
	float AffinityDelta = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Effects")
	float TrustDelta = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Effects")
	float AttractionDelta = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Effects")
	float CorruptionDelta = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Effects")
	float DistrictHeatDelta = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Intimacy")
	bool bTriggersIntimacy = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue|Intimacy")
	EIntimacyApproach IntimacyApproach = EIntimacyApproach::Consensual;
};

USTRUCT(BlueprintType)
struct FDialogueNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName NodeId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = true))
	FText NPCLine;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FDialogueChoice> Choices;
};

/**
 * Evaluates branching NPC dialogue options with Gift/Tag checks, relationship thresholds,
 * crime heat impacts, and 3D FPP intimacy triggers.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MODERNAWAKENING_API UDialogueComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDialogueComponent();

	/** Populates a default corrupted-dystopian demo dialogue tree if none is assigned. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void SeedDemoDialogue();

	UFUNCTION(BlueprintPure, Category = "Dialogue")
	bool GetNodeById(FName NodeId, FDialogueNode& OutNode) const;

	UFUNCTION(BlueprintPure, Category = "Dialogue")
	TArray<FDialogueChoice> GetAvailableChoices(
		FName NodeId,
		const FGameplayTagContainer& PlayerTags,
		const FNPCRelationshipState& Relationship) const;

	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	FName SelectChoice(
		const FDialogueChoice& Choice,
		UPARAM(ref) FNPCRelationshipState& InOutRelationship,
		UPARAM(ref) FPlayerInfamyState& InOutInfamy) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FDialogueNode> DialogueNodes;
};
