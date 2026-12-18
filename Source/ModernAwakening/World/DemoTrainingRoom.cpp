#include "World/DemoTrainingRoom.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMADemoTrainingRoom::AMADemoTrainingRoom()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	PrivateBedStageAnchor = CreateDefaultSubobject<USceneComponent>(TEXT("PrivateBedStageAnchor"));
	PrivateBedStageAnchor->SetupAttachment(SceneRoot);
	PrivateBedStageAnchor->SetRelativeLocation(FVector(1050.0f, 180.0f, 58.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		CubeMesh = CubeFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylFinder.Succeeded())
	{
		CylinderMesh = CylFinder.Object;
	}

	BuildCentralTrainingHall();
	BuildWesternArcaneStudy();
	BuildEasternPrivateSuite();
	BuildNorthernSyndicateAlcove();
	BuildPunchingBag();
	BuildRoomLights();
}

void AMADemoTrainingRoom::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	constexpr float SpringK = 18.0f;
	constexpr float Damping = 2.6f;

	BagAngularVel.X += (-SpringK * BagAngle.Pitch - Damping * BagAngularVel.X) * DeltaTime;
	BagAngularVel.Y += (-SpringK * BagAngle.Roll  - Damping * BagAngularVel.Y) * DeltaTime;
	BagAngle.Pitch = FMath::Clamp(BagAngle.Pitch + BagAngularVel.X * DeltaTime, -38.0f, 38.0f);
	BagAngle.Roll  = FMath::Clamp(BagAngle.Roll  + BagAngularVel.Y * DeltaTime, -38.0f, 38.0f);

	if (PunchingBagPivot)
	{
		PunchingBagPivot->SetRelativeRotation(BagAngle);
	}
}

void AMADemoTrainingRoom::StrikePunchingBag(const FVector& ImpulseDirection)
{
	const FVector Dir = ImpulseDirection.GetSafeNormal2D();
	BagAngularVel.X += Dir.X * 140.0f;
	BagAngularVel.Y -= Dir.Y * 140.0f;
}

FTransform AMADemoTrainingRoom::GetPrivateSuiteBedTransform() const
{
	return PrivateBedStageAnchor ? PrivateBedStageAnchor->GetComponentTransform() : GetActorTransform();
}

void AMADemoTrainingRoom::BuildCentralTrainingHall()
{
	if (!CubeMesh) return;

	// Central Room (11.2m x 11.2m x 4.1m)
	AddBoxPart(TEXT("Central_Floor"), CubeMesh, SceneRoot, FVector(0.0f, 0.0f, -25.0f), FVector(11.4f, 11.4f, 0.5f));
	AddBoxPart(TEXT("Central_Mat"),   CubeMesh, SceneRoot, FVector(0.0f, 80.0f, 2.0f),  FVector(5.0f, 5.0f, 0.04f));
	AddBoxPart(TEXT("Central_Ceil"),  CubeMesh, SceneRoot, FVector(0.0f, 0.0f, 420.0f), FVector(11.4f, 11.4f, 0.4f));

	AddBoxPart(TEXT("Central_SouthWall"), CubeMesh, SceneRoot, FVector(0.0f, -560.0f, 205.0f), FVector(11.4f, 0.24f, 4.1f));
	AddWallWithDoorway(TEXT("NorthDoor"), FVector(0.0f, 560.0f, 0.0f), 1140.0f, 410.0f, 24.0f, 260.0f, 280.0f, true);
	AddWallWithDoorway(TEXT("WestDoor"),  FVector(-560.0f, 0.0f, 0.0f), 1140.0f, 410.0f, 24.0f, 260.0f, 280.0f, false);
	AddWallWithDoorway(TEXT("EastDoor"),  FVector(560.0f, 0.0f, 0.0f), 1140.0f, 410.0f, 24.0f, 260.0f, 280.0f, false);

	// Training Bench & Dumbbell Rack
	AddBoxPart(TEXT("WeightBench_Pad"), CubeMesh, SceneRoot, FVector(220.0f, -200.0f, 45.0f), FVector(0.55f, 1.4f, 0.14f));
	AddBoxPart(TEXT("DumbbellRack"),    CubeMesh, SceneRoot, FVector(340.0f, -220.0f, 45.0f), FVector(0.45f, 1.6f, 0.9f));
}

void AMADemoTrainingRoom::BuildWesternArcaneStudy()
{
	if (!CubeMesh) return;

	// West Study (-13.2m..-5.6m in X, -5.0m..5.0m in Y)
	AddBoxPart(TEXT("Study_Floor"), CubeMesh, SceneRoot, FVector(-940.0f, 0.0f, -25.0f), FVector(7.6f, 10.0f, 0.5f));
	AddBoxPart(TEXT("Study_Ceil"),  CubeMesh, SceneRoot, FVector(-940.0f, 0.0f, 420.0f), FVector(7.6f, 10.0f, 0.4f));
	AddBoxPart(TEXT("Study_WestWall"),  CubeMesh, SceneRoot, FVector(-1320.0f, 0.0f, 205.0f), FVector(0.24f, 10.0f, 4.1f));
	AddBoxPart(TEXT("Study_NorthWall"), CubeMesh, SceneRoot, FVector(-940.0f, 500.0f, 205.0f), FVector(7.6f, 0.24f, 4.1f));
	AddBoxPart(TEXT("Study_SouthWall"), CubeMesh, SceneRoot, FVector(-940.0f, -500.0f, 205.0f), FVector(7.6f, 0.24f, 4.1f));

	AddBoxPart(TEXT("Study_ShrinePedestal"), CubeMesh, SceneRoot, FVector(-960.0f, 260.0f, 40.0f), FVector(1.5f, 1.5f, 0.8f));
	AddBoxPart(TEXT("Study_ArchiveTerminal"), CubeMesh, SceneRoot, FVector(-1220.0f, -40.0f, 65.0f), FVector(0.8f, 1.2f, 1.3f));
	AddBoxPart(TEXT("Study_LoreBookshelf"),  CubeMesh, SceneRoot, FVector(-960.0f, -430.0f, 120.0f), FVector(2.8f, 0.55f, 2.4f));
}

void AMADemoTrainingRoom::BuildEasternPrivateSuite()
{
	if (!CubeMesh) return;

	// East Private Suite (+5.6m..+13.2m in X, -5.0m..5.0m in Y)
	AddBoxPart(TEXT("Suite_Floor"), CubeMesh, SceneRoot, FVector(940.0f, 0.0f, -25.0f), FVector(7.6f, 10.0f, 0.5f));
	AddBoxPart(TEXT("Suite_Ceil"),  CubeMesh, SceneRoot, FVector(940.0f, 0.0f, 420.0f), FVector(7.6f, 10.0f, 0.4f));
	AddBoxPart(TEXT("Suite_EastWall"),  CubeMesh, SceneRoot, FVector(1320.0f, 0.0f, 205.0f), FVector(0.24f, 10.0f, 4.1f));
	AddBoxPart(TEXT("Suite_NorthWall"), CubeMesh, SceneRoot, FVector(940.0f, 500.0f, 205.0f), FVector(7.6f, 0.24f, 4.1f));
	AddBoxPart(TEXT("Suite_SouthWall"), CubeMesh, SceneRoot, FVector(940.0f, -500.0f, 205.0f), FVector(7.6f, 0.24f, 4.1f));

	AddBoxPart(TEXT("Suite_BedFrame"),    CubeMesh, SceneRoot, FVector(1050.0f, 180.0f, 28.0f), FVector(2.2f, 2.6f, 0.56f));
	AddBoxPart(TEXT("Suite_WeaponRack"),  CubeMesh, SceneRoot, FVector(920.0f, -430.0f, 110.0f), FVector(2.4f, 0.45f, 2.2f));
	AddBoxPart(TEXT("Suite_ElixirBar"),   CubeMesh, SceneRoot, FVector(1220.0f, -180.0f, 55.0f), FVector(0.8f, 2.2f, 1.1f));
}

void AMADemoTrainingRoom::BuildNorthernSyndicateAlcove()
{
	if (!CubeMesh) return;

	// North Syndicate Alcove (-5.6m..+5.6m in X, +5.6m..+12.6m in Y)
	AddBoxPart(TEXT("North_Floor"), CubeMesh, SceneRoot, FVector(0.0f, 910.0f, -25.0f), FVector(11.4f, 7.0f, 0.5f));
	AddBoxPart(TEXT("North_Ceil"),  CubeMesh, SceneRoot, FVector(0.0f, 910.0f, 420.0f), FVector(11.4f, 7.0f, 0.4f));
	AddBoxPart(TEXT("North_BackWall"),  CubeMesh, SceneRoot, FVector(0.0f, 1260.0f, 205.0f), FVector(11.4f, 0.24f, 4.1f));
	AddBoxPart(TEXT("North_WestWall"),  CubeMesh, SceneRoot, FVector(-560.0f, 910.0f, 205.0f), FVector(0.24f, 7.0f, 4.1f));
	AddBoxPart(TEXT("North_EastWall"),  CubeMesh, SceneRoot, FVector(560.0f, 910.0f, 205.0f), FVector(0.24f, 7.0f, 4.1f));

	AddBoxPart(TEXT("North_ContrabandSafe"), CubeMesh, SceneRoot, FVector(340.0f, 1140.0f, 75.0f), FVector(1.2f, 0.9f, 1.5f));
}

void AMADemoTrainingRoom::BuildPunchingBag()
{
	PunchingBagPivot = CreateDefaultSubobject<USceneComponent>(TEXT("PunchingBagPivot"));
	PunchingBagPivot->SetupAttachment(SceneRoot);
	PunchingBagPivot->SetRelativeLocation(FVector(-240.0f, 140.0f, 405.0f));

	UStaticMesh* BagMesh = CylinderMesh ? CylinderMesh.Get() : CubeMesh.Get();
	if (!BagMesh) return;

	PunchingBagChain = AddBoxPart(TEXT("PunchingBagChain"), BagMesh, PunchingBagPivot, FVector(0.0f, 0.0f, -65.0f), FVector(0.06f, 0.06f, 1.3f));
	PunchingBagBody  = AddBoxPart(TEXT("PunchingBagBody"),  BagMesh, PunchingBagPivot, FVector(0.0f, 0.0f, -190.0f), FVector(0.45f, 0.45f, 1.35f));
}

void AMADemoTrainingRoom::BuildRoomLights()
{
	AddRoomLight(TEXT("CentralMainLight"), FVector(0.0f, 0.0f, 380.0f), FLinearColor(0.82f, 0.90f, 1.0f), 4200.0f, 1100.0f);
	AddRoomLight(TEXT("StudyArcaneLight"), FVector(-940.0f, 0.0f, 360.0f), FLinearColor(0.32f, 0.86f, 0.82f), 3600.0f, 950.0f);
	AddRoomLight(TEXT("SuiteWarmLight"),   FVector(940.0f, 0.0f, 340.0f),  FLinearColor(1.0f, 0.72f, 0.45f), 3600.0f, 950.0f);
	AddRoomLight(TEXT("NorthCrimsonLight"),FVector(0.0f, 910.0f, 350.0f),  FLinearColor(0.95f, 0.32f, 0.28f), 3400.0f, 900.0f);
}

void AMADemoTrainingRoom::AddWallWithDoorway(
	const FName& Prefix, const FVector& Center, float SpanLength, float Height, float Thickness,
	float DoorWidth, float DoorHeight, bool bAlongX)
{
	const float SideLen = (SpanLength - DoorWidth) * 0.5f;
	const float SideOffset = (DoorWidth + SideLen) * 0.5f;
	const float LintelH = Height - DoorHeight;

	const FVector SideScale = bAlongX
		? FVector(SideLen / 100.0f, Thickness / 100.0f, Height / 100.0f)
		: FVector(Thickness / 100.0f, SideLen / 100.0f, Height / 100.0f);
	const FVector LintelScale = bAlongX
		? FVector(DoorWidth / 100.0f, Thickness / 100.0f, LintelH / 100.0f)
		: FVector(Thickness / 100.0f, DoorWidth / 100.0f, LintelH / 100.0f);

	const FVector Axis = bAlongX ? FVector(1, 0, 0) : FVector(0, 1, 0);
	AddBoxPart(*FString::Printf(TEXT("%s_SegA"), *Prefix.ToString()), CubeMesh, SceneRoot, Center - Axis * SideOffset + FVector(0, 0, Height * 0.5f), SideScale);
	AddBoxPart(*FString::Printf(TEXT("%s_SegB"), *Prefix.ToString()), CubeMesh, SceneRoot, Center + Axis * SideOffset + FVector(0, 0, Height * 0.5f), SideScale);
	AddBoxPart(*FString::Printf(TEXT("%s_Lintel"), *Prefix.ToString()), CubeMesh, SceneRoot, Center + FVector(0, 0, DoorHeight + LintelH * 0.5f), LintelScale);
}

UStaticMeshComponent* AMADemoTrainingRoom::AddBoxPart(const FName& Name, UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& Scale)
{
	UStaticMeshComponent* Comp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Comp->SetupAttachment(Parent);
	Comp->SetStaticMesh(Mesh);
	Comp->SetRelativeLocation(Location);
	Comp->SetRelativeScale3D(Scale);
	return Comp;
}

UPointLightComponent* AMADemoTrainingRoom::AddRoomLight(const FName& Name, const FVector& Location, const FLinearColor& Color, float Intensity, float Radius)
{
	UPointLightComponent* Light = CreateDefaultSubobject<UPointLightComponent>(Name);
	Light->SetupAttachment(SceneRoot);
	Light->SetRelativeLocation(Location);
	Light->SetLightColor(Color);
	Light->SetIntensity(Intensity);
	Light->SetAttenuationRadius(Radius);
	return Light;
}
