#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SocialAndIntimacy/RelationshipTypes.h"
#include "IntimacyComponent.generated.h"

class UAnimMontage;

USTRUCT(BlueprintType)
struct FIntimacyActDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	FName ActId;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	FText DisplayLabel;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	TObjectPtr<UAnimMontage> PlayerFirstPersonMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	TObjectPtr<UAnimMontage> PartnerNPCTargetMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	bool bSupportsDualCultivation = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnIntimacySceneStarted, AActor*, PartnerActor, EIntimacyPresentationMode, Mode, EIntimacyApproach, Approach);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntimacyActChanged, FName, ActId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnIntimacySceneEnded, AActor*, PartnerActor, EIntimacyApproach, Approach, bool, bGrantedDualCultivation);

/**
 * Coordinates 3D FPP animated intimate & coercive scenes with relationship, crime heat, and Dual Cultivation hooks.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MODERNAWAKENING_API UIntimacyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UIntimacyComponent();

	/** Validates whether relationship/corruption/coercion gates permit initiating an encounter under Approach. */
	UFUNCTION(BlueprintPure, Category = "Intimacy")
	bool CanInitiateIntimacy(const FNPCRelationshipState& Relationship, EIntimacyApproach Approach, bool bTargetSubduedOrTrapped = false) const;

	/** Begins a 3D FPP animated (or fade-to-black) scene aligned at StageAnchor. */
	UFUNCTION(BlueprintCallable, Category = "Intimacy")
	bool StartIntimacyScene(AActor* PartnerActor, AActor* StageAnchor, EIntimacyPresentationMode Mode, EIntimacyApproach Approach);

	/** Switches the active paired animation act during a 3D FPP scene. */
	UFUNCTION(BlueprintCallable, Category = "Intimacy")
	bool SwitchIntimacyAct(FName ActId);

	/** Ends the scene and applies approach-specific psychological, crime heat, and Dual Cultivation outcomes. */
	UFUNCTION(BlueprintCallable, Category = "Intimacy")
	void EndIntimacyScene(
		UPARAM(ref) FNPCRelationshipState& InOutRelationship,
		UPARAM(ref) FPlayerInfamyState& InOutPlayerInfamy,
		bool bTriggerDualCultivation);

	UFUNCTION(BlueprintPure, Category = "Intimacy")
	bool IsSceneActive() const { return bIsSceneActive; }

	UPROPERTY(BlueprintAssignable, Category = "Intimacy")
	FOnIntimacySceneStarted OnIntimacySceneStarted;

	UPROPERTY(BlueprintAssignable, Category = "Intimacy")
	FOnIntimacyActChanged OnIntimacyActChanged;

	UPROPERTY(BlueprintAssignable, Category = "Intimacy")
	FOnIntimacySceneEnded OnIntimacySceneEnded;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Intimacy")
	TArray<FIntimacyActDefinition> AvailableActs;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Intimacy")
	bool bIsSceneActive = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Intimacy")
	TObjectPtr<AActor> CurrentPartner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Intimacy")
	EIntimacyApproach CurrentApproach = EIntimacyApproach::Consensual;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Intimacy")
	FName CurrentActId;

private:
	void ApplyApproachConsequences(FNPCRelationshipState& Rel, FPlayerInfamyState& Infamy) const;
};
