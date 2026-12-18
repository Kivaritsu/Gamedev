#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoTrainingRoom.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class UPointLightComponent;

/**
 * Multi-room Safehouse & Underground Wing actor with 4 interconnected 3D rooms:
 * Central Training Hall (punching bag, bench), Western Arcane Study (shrine, archive, bookshelf),
 * Eastern Private Suite (bed intimacy anchor, weapon rack, elixir counter), and Northern Syndicate Alcove (contraband safe).
 */
UCLASS()
class MODERNAWAKENING_API AMADemoTrainingRoom : public AActor
{
	GENERATED_BODY()

public:
	AMADemoTrainingRoom();

	virtual void Tick(float DeltaTime) override;

	/** Strikes the suspended punching bag, triggering damped pendulum swing animation. */
	UFUNCTION(BlueprintCallable, Category = "Training|PunchingBag")
	void StrikePunchingBag(const FVector& ImpulseDirection);

	/** World transform of the Private Suite bed used as AIntimacyStageActor alignment anchor. */
	UFUNCTION(BlueprintPure, Category = "Rooms|Intimacy")
	FTransform GetPrivateSuiteBedTransform() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room|PunchingBag")
	TObjectPtr<USceneComponent> PunchingBagPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room|PunchingBag")
	TObjectPtr<UStaticMeshComponent> PunchingBagChain;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room|PunchingBag")
	TObjectPtr<UStaticMeshComponent> PunchingBagBody;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Room|PrivateSuite")
	TObjectPtr<USceneComponent> PrivateBedStageAnchor;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CylinderMesh;

private:
	void BuildCentralTrainingHall();
	void BuildWesternArcaneStudy();
	void BuildEasternPrivateSuite();
	void BuildNorthernSyndicateAlcove();
	void BuildPunchingBag();
	void BuildRoomLights();

	void AddWallWithDoorway(const FName& Prefix, const FVector& Center, float SpanLength, float Height, float Thickness, float DoorWidth, float DoorHeight, bool bAlongX);
	UStaticMeshComponent* AddBoxPart(const FName& Name, UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& Scale);
	UPointLightComponent* AddRoomLight(const FName& Name, const FVector& Location, const FLinearColor& Color, float Intensity, float Radius);

	FRotator BagAngle = FRotator::ZeroRotator;
	FVector2D BagAngularVel = FVector2D::ZeroVector;
};
