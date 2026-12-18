#include "Character/MAPlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Character/MAAttributeSet.h"
#include "Cultivation/CultivationComponent.h"
#include "SocialAndIntimacy/IntimacyComponent.h"
#include "SocialAndIntimacy/MANPCCharacter.h"
#include "World/DemoTrainingRoom.h"
#include "Core/MAGameplayTags.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

AMAPlayerCharacter::AMAPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AttributeSet = CreateDefaultSubobject<UMAAttributeSet>(TEXT("AttributeSet"));
	CultivationComponent = CreateDefaultSubobject<UCultivationComponent>(TEXT("CultivationComponent"));
	IntimacyComponent = CreateDefaultSubobject<UIntimacyComponent>(TEXT("IntimacyComponent"));

	// RDR2 / GTA V inspired weighted inertia & momentum tuning
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->MaxWalkSpeed = WalkSpeed;
	MoveComp->MaxAcceleration = MotionAcceleration;
	MoveComp->BrakingDecelerationWalking = BrakingDeceleration;
	MoveComp->GroundFriction = 5.5f;
	MoveComp->AirControl = 0.25f;
	MoveComp->JumpZVelocity = JumpVelocity;
	MoveComp->GravityScale = 1.35f;
	MoveComp->NavAgentProps.bCanCrouch = true;
}

UAbilitySystemComponent* AMAPlayerCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMAPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AMAPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateWeightedCameraMotion(DeltaTime);
	UpdateInteractionFocus();
}

void AMAPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMAPlayerCharacter::HandleMove);
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMAPlayerCharacter::HandleLook);
	}
	if (SprintAction)
	{
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::StartSprint);
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &AMAPlayerCharacter::StopSprint);
	}
	if (CrouchAction)
	{
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::ToggleCrouch);
	}
	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::HandleJumpStart);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMAPlayerCharacter::HandleJumpStop);
	}
	if (DodgeAction)
	{
		EnhancedInput->BindAction(DodgeAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::PerformDirectionalDodge);
	}
	if (BlockAction)
	{
		EnhancedInput->BindAction(BlockAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::StartBlockOrParry);
		EnhancedInput->BindAction(BlockAction, ETriggerEvent::Completed, this, &AMAPlayerCharacter::StopBlockOrParry);
	}
	if (StrikeAction)
	{
		EnhancedInput->BindAction(StrikeAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::PerformCombatStrike);
	}
	if (InteractAction)
	{
		EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AMAPlayerCharacter::HandleInteract);
	}
}

void AMAPlayerCharacter::PerformCombatStrike()
{
	if (!FirstPersonCamera || !AttributeSet || AttributeSet->GetStamina() < 8.0f)
	{
		return;
	}

	AttributeSet->SetStamina(AttributeSet->GetStamina() - 8.0f);

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector Forward = FirstPersonCamera->GetForwardVector();
	const FVector End = Start + (Forward * StrikeRange);

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(StrikeTrace), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		if (AMADemoTrainingRoom* Room = Cast<AMADemoTrainingRoom>(Hit.GetActor()))
		{
			Room->StrikePunchingBag(Forward);
			if (CultivationComponent)
			{
				CultivationComponent->AddTrainingProgress(25.0f, false);
			}
		}
		else if (AMANPCCharacter* NPC = Cast<AMANPCCharacter>(Hit.GetActor()))
		{
			NPC->ReactToPhysicalImpact(Forward, 1.0f);
		}
	}
}

void AMAPlayerCharacter::HandleMove(const FInputActionValue& Value)
{
	if (IntimacyComponent && IntimacyComponent->IsSceneActive())
	{
		return;
	}

	LastMoveInput = Value.Get<FVector2D>();
	if (Controller && !LastMoveInput.IsNearlyZero())
	{
		AddMovementInput(GetActorForwardVector(), LastMoveInput.Y);
		AddMovementInput(GetActorRightVector(), LastMoveInput.X);
	}
}

void AMAPlayerCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D LookAxis = Value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(LookAxis.X);
		AddControllerPitchInput(LookAxis.Y);
	}
}

void AMAPlayerCharacter::StartSprint()
{
	bIsSprinting = true;
	if (!bIsCrouched)
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void AMAPlayerCharacter::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AMAPlayerCharacter::ToggleCrouch()
{
	if (bIsCrouched)
	{
		UnCrouch();
		GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
	}
	else
	{
		Crouch();
	}
}

void AMAPlayerCharacter::HandleJumpStart()
{
	if (IntimacyComponent && IntimacyComponent->IsSceneActive())
	{
		return;
	}

	if (bIsCrouched)
	{
		UnCrouch();
	}
	Jump();
}

void AMAPlayerCharacter::HandleJumpStop()
{
	StopJumping();
}

void AMAPlayerCharacter::PerformDirectionalDodge()
{
	if (bIsDodging || !AttributeSet || AttributeSet->GetStamina() < DodgeStaminaCost)
	{
		return;
	}

	AttributeSet->SetStamina(AttributeSet->GetStamina() - DodgeStaminaCost);
	bIsDodging = true;

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->AddLooseGameplayTag(MAGameplayTags::Combat_State_Dodging);
	}

	FVector DodgeDir = (GetActorForwardVector() * LastMoveInput.Y) + (GetActorRightVector() * LastMoveInput.X);
	if (DodgeDir.IsNearlyZero())
	{
		DodgeDir = -GetActorForwardVector();
	}
	DodgeDir.Normalize();

	LaunchCharacter(DodgeDir * DodgeImpulseStrength + FVector(0.0f, 0.0f, 120.0f), true, false);
	GetWorldTimerManager().SetTimer(DodgeTimerHandle, this, &AMAPlayerCharacter::EndDodgeState, DodgeDuration, false);
}

void AMAPlayerCharacter::EndDodgeState()
{
	bIsDodging = false;
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(MAGameplayTags::Combat_State_Dodging);
	}
}

void AMAPlayerCharacter::StartBlockOrParry()
{
	if (!AbilitySystemComponent)
	{
		return;
	}

	AbilitySystemComponent->AddLooseGameplayTag(MAGameplayTags::Combat_State_Blocking);
	AbilitySystemComponent->AddLooseGameplayTag(MAGameplayTags::Combat_State_Parrying);
	GetWorldTimerManager().SetTimer(ParryTimerHandle, this, &AMAPlayerCharacter::EndParryWindow, TimedParryWindowSeconds, false);
}

void AMAPlayerCharacter::StopBlockOrParry()
{
	GetWorldTimerManager().ClearTimer(ParryTimerHandle);
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(MAGameplayTags::Combat_State_Blocking);
		AbilitySystemComponent->RemoveLooseGameplayTag(MAGameplayTags::Combat_State_Parrying);
	}
}

void AMAPlayerCharacter::EndParryWindow()
{
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(MAGameplayTags::Combat_State_Parrying);
	}
}

void AMAPlayerCharacter::HandleInteract()
{
	if (!CurrentFocusedActor)
	{
		return;
	}

	if (AMANPCCharacter* NPC = Cast<AMANPCCharacter>(CurrentFocusedActor))
	{
		NPC->InteractWithPlayer(this);
	}
	OnInteractableFocused.Broadcast(CurrentFocusedActor);
}

void AMAPlayerCharacter::UpdateWeightedCameraMotion(float DeltaTime)
{
	if (!FirstPersonCamera)
	{
		return;
	}

	const FVector Vel = GetVelocity();
	const float PlanarSpeed = Vel.Size2D();
	const float RightSpeed = FVector::DotProduct(Vel, GetActorRightVector());

	// Smooth stride head-bob driven by real velocity inertia
	const bool bIsGrounded = GetCharacterMovement() && GetCharacterMovement()->IsMovingOnGround();
	if (PlanarSpeed > 25.0f && bIsGrounded)
	{
		StrideBobPhase += DeltaTime * (PlanarSpeed / 55.0f);
	}

	const float TargetEyeZ = bIsCrouched ? 38.0f : 64.0f;
	const float BobOffset = (PlanarSpeed > 25.0f && bIsGrounded) ? FMath::Sin(StrideBobPhase) * 1.6f : 0.0f;
	FVector CamLoc = FirstPersonCamera->GetRelativeLocation();
	CamLoc.Z = FMath::FInterpTo(CamLoc.Z, TargetEyeZ + BobOffset, DeltaTime, 10.0f);
	FirstPersonCamera->SetRelativeLocation(CamLoc);

	// Subtle RDR2/GTA-style lateral weight-shift banking
	const float TargetRoll = FMath::Clamp(RightSpeed / SprintSpeed, -1.0f, 1.0f) * StrafeBankRollDegrees;
	CurrentCameraRoll = FMath::FInterpTo(CurrentCameraRoll, TargetRoll, DeltaTime, 7.0f);
	FRotator CamRot = FirstPersonCamera->GetRelativeRotation();
	CamRot.Roll = CurrentCameraRoll;
	FirstPersonCamera->SetRelativeRotation(CamRot);
}

void AMAPlayerCharacter::UpdateInteractionFocus()
{
	if (!FirstPersonCamera)
	{
		return;
	}

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector End = Start + (FirstPersonCamera->GetForwardVector() * InteractionTraceDistance);

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractTrace), false, this);
	AActor* HitActor = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) ? Hit.GetActor() : nullptr;

	if (HitActor != CurrentFocusedActor)
	{
		CurrentFocusedActor = HitActor;
		OnInteractableFocused.Broadcast(CurrentFocusedActor);
	}
}
