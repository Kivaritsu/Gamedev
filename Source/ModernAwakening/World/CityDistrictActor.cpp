#include "World/CityDistrictActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMACityDistrictActor::AMACityDistrictActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		CubeMesh = CubeFinder.Object;
	}

	BuildCityGridAndAvenues();
	BuildSixDistrictLandmarks();
}

void AMACityDistrictActor::BuildCityGridAndAvenues()
{
	if (!CubeMesh) return;

	// 64m x 64m Urban Sector Asphalt Plane + Main Cross-Avenue Sidewalks + Overhead Monorail Skybridge
	AddCityBlock(TEXT("City_AsphaltBase"), FVector(0.0f, 0.0f, -50.0f), FVector(64.0f, 64.0f, 1.0f));
	AddCityBlock(TEXT("Avenue_Median_NS"), FVector(0.0f, 0.0f, 10.0f), FVector(1.5f, 60.0f, 0.2f));
	AddCityBlock(TEXT("Overhead_MonorailTrack"), FVector(0.0f, 400.0f, 750.0f), FVector(62.0f, 3.2f, 1.2f));
}

void AMACityDistrictActor::BuildSixDistrictLandmarks()
{
	if (!CubeMesh) return;

	const FCityBuildingSpec Landmarks[] = {
		{ TEXT("District1_SafehouseExterior"), FGameplayTag(), FVector(0.0f, -1800.0f, 350.0f),     FVector(12.0f, 8.0f, 7.0f) },
		{ TEXT("District2_NeonPlazaClub"),     FGameplayTag(), FVector(1800.0f, 0.0f, 900.0f),      FVector(12.0f, 14.0f, 18.0f) },
		{ TEXT("District3_HunterBureauHall"),  FGameplayTag(), FVector(-1800.0f, 1600.0f, 800.0f),  FVector(14.0f, 12.0f, 16.0f) },
		{ TEXT("District4_AetherCorpTower"),   FGameplayTag(), FVector(1800.0f, 1800.0f, 1600.0f),  FVector(13.0f, 13.0f, 32.0f) },
		{ TEXT("District5_BlackMarketAlley"),  FGameplayTag(), FVector(-1900.0f, -1600.0f, 500.0f), FVector(12.0f, 10.0f, 10.0f) },
		{ TEXT("District6_OutskirtsShrine"),   FGameplayTag(), FVector(1900.0f, -1800.0f, 180.0f),  FVector(6.0f, 6.0f, 3.6f) }
	};

	for (const FCityBuildingSpec& Spec : Landmarks)
	{
		AddCityBlock(Spec.BuildingName, Spec.Location, Spec.Scale);
	}
}

UStaticMeshComponent* AMACityDistrictActor::AddCityBlock(const FName& Name, const FVector& Location, const FVector& Scale)
{
	UStaticMeshComponent* Comp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Comp->SetupAttachment(SceneRoot);
	Comp->SetStaticMesh(CubeMesh);
	Comp->SetRelativeLocation(Location);
	Comp->SetRelativeScale3D(Scale);
	Comp->SetMobility(EComponentMobility::Static);
	return Comp;
}
