#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "CityDistrictActor.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct FCityBuildingSpec
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName BuildingName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag DistrictTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Scale = FVector(10.0f, 10.0f, 24.0f);
};

/**
 * World-Partition-ready City Mode sector blockout spawning the 6 dystopian districts:
 * Safehouse Exterior, Neon Plaza, Hunter Bureau, Aether Corp R&D Tower, Black Market, and Outskirts Shrine.
 */
UCLASS()
class MODERNAWAKENING_API AMACityDistrictActor : public AActor
{
	GENERATED_BODY()

public:
	AMACityDistrictActor();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "City")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

private:
	void BuildCityGridAndAvenues();
	void BuildSixDistrictLandmarks();
	UStaticMeshComponent* AddCityBlock(const FName& Name, const FVector& Location, const FVector& Scale);
};
