#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "InputActionValue.h"
#include "SocialAndIntimacy/RelationshipTypes.h"
#include "MAPlayerCharacter.generated.h"

class UAbilitySystemComponent;
class UMAAttributeSet;
class UCultivationComponent;
class UIntimacyComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractableFocused, AActor*, FocusedActor);

/**
 * First-person player character implementing RDR2/GTA V-inspired weighted inertia locomotion,
 * smooth crouch/sprint weight transfer, directional dodge, timed parry/block, combat strike,
 * GAS integration, and NPC/world interaction traces.
 */
UCLASS()
class MODERNAWAKENING_API AMAPlayerCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AMAPlayerCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "Player|Components")
	UMAAttributeSet* GetAttributeSet() const { return AttributeSet; }

	UFUNCTION(BlueprintPure, Category = "Player|Components")
	UCultivationComponent* GetCultivationComponent() const { return CultivationComponent; }

	UFUNCTION(BlueprintPure, Category = "Player|Components")
	UIntimacyComponent* GetIntimacyComponent() const { return IntimacyComponent; }

	/** Executes a manual melee strike affecting punching bags or NPCs within reach. */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformCombatStrike();

	/** Public crime/infamy state modified by underworld actions or forced interactions. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player|Crime")
	FPlayerInfamyState InfamyState;

	UPROPERTY(BlueprintAssignable, Category = "Player|Interaction")
	FOnInteractableFocused OnInteractableFocused;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// --- Components ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UMAAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cultivation")
	TObjectPtr<UCultivationComponent> CultivationComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Intimacy")
	TObjectPtr<UIntimacyComponent> IntimacyComponent;

	// --- Enhanced Input Assets ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> BlockAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> StrikeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	// --- RDR2/GTA-Inspired Weighted Motion & Combat Tuning ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float WalkSpeed = 390.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float SprintSpeed = 660.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float MotionAcceleration = 1350.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float BrakingDeceleration = 1100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float JumpVelocity = 520.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float StrafeBankRollDegrees = 2.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float DodgeImpulseStrength = 850.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float DodgeStaminaCost = 20.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Motion|Inertia")
	float DodgeDuration = 0.28f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float TimedParryWindowSeconds = 0.22f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float StrikeRange = 210.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction")
	float InteractionTraceDistance = 260.0f;

private:
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void ToggleCrouch();
	void HandleJumpStart();
	void HandleJumpStop();
	void PerformDirectionalDodge();
	void EndDodgeState();
	void StartBlockOrParry();
	void StopBlockOrParry();
	void EndParryWindow();
	void HandleInteract();
	void UpdateInteractionFocus();
	void UpdateWeightedCameraMotion(float DeltaTime);

	FVector2D LastMoveInput = FVector2D::ZeroVector;
	float CurrentCameraRoll = 0.0f;
	float StrideBobPhase = 0.0f;
	bool bIsSprinting = false;
	bool bIsDodging = false;

	UPROPERTY()
	TObjectPtr<AActor> CurrentFocusedActor;

	FTimerHandle DodgeTimerHandle;
	FTimerHandle ParryTimerHandle;
};
