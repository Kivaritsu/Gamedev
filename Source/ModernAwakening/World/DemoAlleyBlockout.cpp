#include "World/DemoAlleyBlockout.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMADemoAlleyBlockout::AMADemoAlleyBlockout()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		CubeMesh = CubeFinder.Object;
	}

	MoonDirectionalLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("MoonDirectionalLight"));
	MoonDirectionalLight->SetupAttachment(SceneRoot);
	MoonDirectionalLight->SetRelativeRotation(FRotator(-55.0f, 35.0f, 0.0f));
	MoonDirectionalLight->SetIntensity(1.6f);
	MoonDirectionalLight->SetLightColor(FLinearColor(0.55f, 0.68f, 0.95f));

	BuildAlleyGeometry();
	BuildLightingAndLamps();
}

void AMADemoAlleyBlockout::BuildAlleyGeometry()
{
	if (!CubeMesh)
	{
		return;
	}

	// Ground asphalt & raised sidewalks
	AddStructureBox(TEXT("AlleyFloor"), FVector(0.0f, 0.0f, -50.0f), FVector(24.0f, 20.0f, 1.0f));
	AddStructureBox(TEXT("LeftSidewalk"), FVector(-850.0f, 0.0f, 10.0f), FVector(5.0f, 18.0f, 0.25f));
	AddStructureBox(TEXT("RightSidewalk"), FVector(850.0f, 0.0f, 10.0f), FVector(5.0f, 18.0f, 0.25f));

	// Perimeter dystopian walls & cornice ledges
	AddStructureBox(TEXT("NorthWall"), FVector(0.0f, 1000.0f, 350.0f), FVector(24.0f, 1.0f, 7.0f));
	AddStructureBox(TEXT("SouthWall"), FVector(0.0f, -1000.0f, 350.0f), FVector(24.0f, 1.0f, 7.0f));
	AddStructureBox(TEXT("WestBuildingTower"), FVector(-1150.0f, 0.0f, 650.0f), FVector(3.0f, 20.0f, 13.0f));
	AddStructureBox(TEXT("EastBuildingTower"), FVector(1150.0f, 0.0f, 650.0f), FVector(3.0f, 20.0f, 13.0f));
	AddStructureBox(TEXT("WestCornice"), FVector(-960.0f, 0.0f, 410.0f), FVector(0.8f, 19.5f, 0.45f));
	AddStructureBox(TEXT("EastCornice"), FVector(960.0f, 0.0f, 410.0f), FVector(0.8f, 19.5f, 0.45f));

	// Overhead Silver Halo skybridge & support struts
	AddStructureBox(TEXT("OverheadSkybridge"), FVector(0.0f, 220.0f, 520.0f), FVector(20.0f, 2.5f, 1.2f));
	AddStructureBox(TEXT("SkybridgeSignHousing"), FVector(0.0f, 92.0f, 475.0f), FVector(5.6f, 0.2f, 0.55f));

	// Structural concrete pillars with base plinths
	const FVector PillarCoords[] = {
		FVector(-450.0f, 450.0f, 0.0f),
		FVector(450.0f, 450.0f, 0.0f),
		FVector(-450.0f, -450.0f, 0.0f),
		FVector(450.0f, -450.0f, 0.0f)
	};
	for (int32 i = 0; i < UE_ARRAY_COUNT(PillarCoords); ++i)
	{
		const FVector& Base = PillarCoords[i];
		AddStructureBox(*FString::Printf(TEXT("PillarShaft_%d"), i), Base + FVector(0.0f, 0.0f, 260.0f), FVector(1.0f, 1.0f, 5.2f));
		AddStructureBox(*FString::Printf(TEXT("PillarPlinth_%d"), i), Base + FVector(0.0f, 0.0f, 25.0f), FVector(1.35f, 1.35f, 0.5f));
	}

	// Cultivation Shrine tiered pedestal & Redacted Archive Terminal kiosk
	AddStructureBox(TEXT("ShrinePedestalBase"), FVector(620.0f, 620.0f, 25.0f), FVector(2.2f, 2.2f, 0.5f));
	AddStructureBox(TEXT("ShrinePedestalTop"), FVector(620.0f, 620.0f, 70.0f), FVector(1.5f, 1.5f, 0.45f));
	AddStructureBox(TEXT("ArchiveTerminalBase"), FVector(-680.0f, 680.0f, 65.0f), FVector(1.2f, 0.9f, 1.3f));
}

void AMADemoAlleyBlockout::BuildLightingAndLamps()
{
	if (CubeMesh)
	{
		AddStructureBox(TEXT("LampPost_Left"), FVector(-650.0f, -150.0f, 200.0f), FVector(0.14f, 0.14f, 4.0f));
		AddStructureBox(TEXT("LampPost_Right"), FVector(650.0f, -150.0f, 200.0f), FVector(0.14f, 0.14f, 4.0f));
	}

	AddAccentLight(TEXT("WarmLampLight_L"), FVector(-620.0f, -150.0f, 385.0f), FLinearColor(1.0f, 0.72f, 0.38f), 4200.0f, 950.0f);
	AddAccentLight(TEXT("WarmLampLight_R"), FVector(620.0f, -150.0f, 385.0f), FLinearColor(1.0f, 0.72f, 0.38f), 4200.0f, 950.0f);
	AddAccentLight(TEXT("VesperaRimLight"), FVector(0.0f, 240.0f, 380.0f), FLinearColor(0.38f, 0.72f, 1.0f), 5500.0f, 900.0f);
	AddAccentLight(TEXT("ShrineGlow"), FVector(620.0f, 620.0f, 165.0f), FLinearColor(0.22f, 0.92f, 0.56f), 3200.0f, 650.0f);
	AddAccentLight(TEXT("ArchiveGlow"), FVector(-680.0f, 620.0f, 125.0f), FLinearColor(0.95f, 0.65f, 0.20f), 2600.0f, 550.0f);
}

UStaticMeshComponent* AMADemoAlleyBlockout::AddStructureBox(const FName& Name, const FVector& Location, const FVector& Scale)
{
	UStaticMeshComponent* Comp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Comp->SetupAttachment(SceneRoot);
	Comp->SetStaticMesh(CubeMesh);
	Comp->SetRelativeLocation(Location);
	Comp->SetRelativeScale3D(Scale);
	Comp->SetMobility(EComponentMobility::Static);
	return Comp;
}

UPointLightComponent* AMADemoAlleyBlockout::AddAccentLight(const FName& Name, const FVector& Location, const FLinearColor& Color, float Intensity, float AttenuationRadius)
{
	UPointLightComponent* Light = CreateDefaultSubobject<UPointLightComponent>(Name);
	Light->SetupAttachment(SceneRoot);
	Light->SetRelativeLocation(Location);
	Light->SetLightColor(Color);
	Light->SetIntensity(Intensity);
	Light->SetAttenuationRadius(AttenuationRadius);
	return Light;
}
