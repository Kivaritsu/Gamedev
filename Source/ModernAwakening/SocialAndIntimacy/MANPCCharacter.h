#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SocialAndIntimacy/RelationshipTypes.h"
#include "MANPCCharacter.generated.h"

class UDialogueComponent;
class UAnimMontage;
class USkeletalMesh;
class UMaterialInterface;
class AMAPlayerCharacter;

USTRUCT(BlueprintType)
struct FNPCAppearanceProfile
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	FString HairDescription = TEXT("Long midnight-blue hair with cool silver-white backlighting and wispy bangs");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	FString EyeColor = TEXT("Luminous sapphire-azure blue with warm peach-rose eyeshadow");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	FString Headpiece = TEXT("Silver-sapphire forehead teardrop pendant, glowing blue crystal butterfly hair clips, and ornate sapphire chandelier earrings");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	FString Attire = TEXT("Midnight-blue and translucent azure high-collar halter dress with shoulder straps and glowing crystal collar brooch");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance|Assets")
	TSoftObjectPtr<USkeletalMesh> CharacterSkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance|Assets")
	TSoftObjectPtr<UMaterialInterface> SubsurfaceSkinMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance|Assets")
	TSoftObjectPtr<UMaterialInterface> TranslucentSilkMaterial;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnNPCInteractionStarted, AMAPlayerCharacter*, Player, AMANPCCharacter*, NPC);

/**
 * Interactive NPC base class carrying relationship psychology, faction standing,
 * realistic head/eye look-at tracking, PBR appearance profile, and branching dialogue.
 */
UCLASS()
class MODERNAWAKENING_API AMANPCCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMANPCCharacter();

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "NPC|Interaction")
	void InteractWithPlayer(AMAPlayerCharacter* Player);

	/** Euphoria-inspired physical reaction hook when bumped, pushed, or struck in combat. */
	UFUNCTION(BlueprintCallable, Category = "NPC|Physics")
	void ReactToPhysicalImpact(const FVector& ImpulseDirection, float Strength);

	UFUNCTION(BlueprintPure, Category = "NPC|Dialogue")
	UDialogueComponent* GetDialogueComponent() const { return DialogueComponent; }

	/** World-space focus target used by AnimBP AimOffset / ControlRig for realistic eye & head tracking. */
	UFUNCTION(BlueprintPure, Category = "NPC|Animation")
	FVector GetLookAtTargetLocation() const { return CurrentLookAtLocation; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Identity")
	FText NPCDisplayName = FText::FromString(TEXT("Vespera Vance"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Identity")
	FText NPCRoleTitle = FText::FromString(TEXT("Silver Halo Guild Fixer"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Appearance")
	FNPCAppearanceProfile AppearanceProfile;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Animation")
	bool bEnableRealisticLookAt = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Animation")
	float LookAtMaxRange = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Animation")
	TObjectPtr<UAnimMontage> IdlePoseMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Animation")
	TObjectPtr<UAnimMontage> DialogueGestureMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Social")
	FNPCRelationshipState RelationshipState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Faction")
	FFactionStanding FactionStanding;

	UPROPERTY(BlueprintAssignable, Category = "NPC|Interaction")
	FOnNPCInteractionStarted OnNPCInteractionStarted;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC|Dialogue")
	TObjectPtr<UDialogueComponent> DialogueComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC|Animation")
	FVector CurrentLookAtLocation = FVector::ZeroVector;
};
