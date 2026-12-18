#include "Core/MADemoGameMode.h"
#include "Character/MAPlayerCharacter.h"
#include "SocialAndIntimacy/MANPCCharacter.h"
#include "World/DemoTrainingRoom.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AMADemoGameMode::AMADemoGameMode()
{
	DefaultPawnClass = AMAPlayerCharacter::StaticClass();
}

void AMADemoGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (!UGameplayStatics::GetActorOfClass(World, AMADemoTrainingRoom::StaticClass()))
	{
		World->SpawnActor<AMADemoTrainingRoom>(AMADemoTrainingRoom::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
	}

	if (!UGameplayStatics::GetActorOfClass(World, AMANPCCharacter::StaticClass()))
	{
		// 1. Vespera Vance in Central Hall
		World->SpawnActor<AMANPCCharacter>(AMANPCCharacter::StaticClass(), FVector(20.0f, 110.0f, 92.0f), FRotator(0.0f, -90.0f, 0.0f));

		// 2. Dr. Kaelen Thorne in Western Arcane Study
		if (AMANPCCharacter* Kaelen = World->SpawnActor<AMANPCCharacter>(AMANPCCharacter::StaticClass(), FVector(-940.0f, 80.0f, 92.0f), FRotator(0.0f, 0.0f, 0.0f)))
		{
			Kaelen->NPCDisplayName = FText::FromString(TEXT("Dr. Kaelen Thorne"));
			Kaelen->NPCRoleTitle = FText::FromString(TEXT("Ex-Corporate Arcane Researcher"));
		}

		// 3. Jax Mercer in Northern Syndicate Alcove
		if (AMANPCCharacter* Jax = World->SpawnActor<AMANPCCharacter>(AMANPCCharacter::StaticClass(), FVector(120.0f, 940.0f, 92.0f), FRotator(0.0f, -90.0f, 0.0f)))
		{
			Jax->NPCDisplayName = FText::FromString(TEXT("Jax 'Ironjaw' Mercer"));
			Jax->NPCRoleTitle = FText::FromString(TEXT("Crimson Syndicate Enforcer"));
		}
	}
}
