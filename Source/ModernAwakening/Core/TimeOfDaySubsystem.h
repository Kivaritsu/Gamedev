#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TimeOfDaySubsystem.generated.h"

UENUM(BlueprintType)
enum class ECityTimePhase : uint8
{
	Dawn     UMETA(DisplayName = "Dawn"),
	Day      UMETA(DisplayName = "Day"),
	Dusk     UMETA(DisplayName = "Dusk"),
	Midnight UMETA(DisplayName = "Midnight")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimePhaseChanged, ECityTimePhase, NewPhase);

/**
 * Manages the 24-hour City Mode clock, ambient spirit/mana cultivation multipliers,
 * and Day/Night NPC schedule transitions.
 */
UCLASS()
class MODERNAWAKENING_API UTimeOfDaySubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	UFUNCTION(BlueprintCallable, Category = "City|Time")
	void SetTimeOfDayHours(float NewHours);

	UFUNCTION(BlueprintPure, Category = "City|Time")
	float GetCurrentTimeHours() const { return CurrentTimeHours; }

	UFUNCTION(BlueprintPure, Category = "City|Time")
	ECityTimePhase GetCurrentPhase() const { return CurrentPhase; }

	/** Nighttime amplifies ambient essence density for cultivating in outdoor city hotspots. */
	UFUNCTION(BlueprintPure, Category = "City|Time")
	float GetAmbientCultivationMultiplier() const;

	UPROPERTY(BlueprintAssignable, Category = "City|Time")
	FOnTimePhaseChanged OnTimePhaseChanged;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City|Time")
	float CurrentTimeHours = 21.5f;

	/** Game-hours per real-time minute (default: 1.0 game hour every 60 real seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City|Time")
	float GameHoursPerRealMinute = 1.0f;

private:
	ECityTimePhase ComputePhase(float Hours) const;
	ECityTimePhase CurrentPhase = ECityTimePhase::Midnight;
};
