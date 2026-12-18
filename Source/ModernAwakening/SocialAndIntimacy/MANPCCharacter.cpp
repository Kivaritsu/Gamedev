#include "SocialAndIntimacy/MANPCCharacter.h"
#include "SocialAndIntimacy/DialogueComponent.h"
#include "Character/MAPlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

AMANPCCharacter::AMANPCCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	DialogueComponent = CreateDefaultSubobject<UDialogueComponent>(TEXT("DialogueComponent"));
}

void AMANPCCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (DialogueComponent)
	{
		DialogueComponent->SeedDemoDialogue();
	}
	CurrentLookAtLocation = GetActorLocation() + GetActorForwardVector() * 200.0f + FVector(0.0f, 0.0f, 60.0f);
}

void AMANPCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bEnableRealisticLookAt)
	{
		return;
	}

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		const float Dist = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());
		if (Dist <= LookAtMaxRange)
		{
			const FVector TargetEyePos = PlayerPawn->GetPawnViewLocation();
			CurrentLookAtLocation = FMath::VInterpTo(CurrentLookAtLocation, TargetEyePos, DeltaTime, 6.0f);
		}
	}
}

void AMANPCCharacter::InteractWithPlayer(AMAPlayerCharacter* Player)
{
	if (!Player)
	{
		return;
	}

	OnNPCInteractionStarted.Broadcast(Player, this);
}

void AMANPCCharacter::ReactToPhysicalImpact(const FVector& ImpulseDirection, float Strength)
{
	const FVector HorizontalPush = ImpulseDirection.GetSafeNormal2D() * (240.0f * FMath::Max(0.2f, Strength));
	LaunchCharacter(HorizontalPush + FVector(0.0f, 0.0f, 80.0f), true, false);
	RelationshipState.Affinity = FMath::Clamp(RelationshipState.Affinity - 10.0f, 0.0f, 100.0f);
	RelationshipState.SubmissionFear = FMath::Clamp(RelationshipState.SubmissionFear + 8.0f, 0.0f, 100.0f);
}
