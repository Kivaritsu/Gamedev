#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MADemoGameMode.generated.h"

/**
 * Phase 1 Demo Mode GameMode spawning AMAPlayerCharacter, alley blockout structures,
 * and Vespera Vance if not already placed in the map.
 */
UCLASS()
class MODERNAWAKENING_API AMADemoGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMADemoGameMode();

protected:
	virtual void BeginPlay() override;
};
