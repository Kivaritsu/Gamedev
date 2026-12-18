#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoAlleyBlockout.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class UPointLightComponent;
class UDirectionalLightComponent;

/**
 * Procedural UE5 architectural blockout actor creating the corrupted dystopian alley walls,
 * pilasters, streetlamps, multi-story building towers, overhead skybridge, shrine, archive kiosk,
 * and moody urban lighting.
 */
UCLASS()
class MODERNAWAKENING_API AMADemoAlleyBlockout : public AActor
{
	GENERATED_BODY()

public:
	AMADemoAlleyBlockout();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Blockout")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lighting")
	TObjectPtr<UDirectionalLightComponent> MoonDirectionalLight;

private:
	void BuildAlleyGeometry();
	void BuildLightingAndLamps();
	UStaticMeshComponent* AddStructureBox(const FName& Name, const FVector& Location, const FVector& Scale);
	UPointLightComponent* AddAccentLight(const FName& Name, const FVector& Location, const FLinearColor& Color, float Intensity, float AttenuationRadius);
};
