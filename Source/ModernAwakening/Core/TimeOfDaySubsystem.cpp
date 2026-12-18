#include "Core/TimeOfDaySubsystem.h"

void UTimeOfDaySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentPhase = ComputePhase(CurrentTimeHours);
}

void UTimeOfDaySubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float DeltaHours = (DeltaTime / 60.0f) * GameHoursPerRealMinute;
	SetTimeOfDayHours(CurrentTimeHours + DeltaHours);
}

TStatId UTimeOfDaySubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UTimeOfDaySubsystem, STATGROUP_Tickables);
}

void UTimeOfDaySubsystem::SetTimeOfDayHours(float NewHours)
{
	CurrentTimeHours = FMath::Fmod(NewHours, 24.0f);
	if (CurrentTimeHours < 0.0f)
	{
		CurrentTimeHours += 24.0f;
	}

	const ECityTimePhase NextPhase = ComputePhase(CurrentTimeHours);
	if (NextPhase != CurrentPhase)
	{
		CurrentPhase = NextPhase;
		OnTimePhaseChanged.Broadcast(CurrentPhase);
	}
}

float UTimeOfDaySubsystem::GetAmbientCultivationMultiplier() const
{
	switch (CurrentPhase)
	{
	case ECityTimePhase::Midnight: return 1.40f;
	case ECityTimePhase::Dusk:     return 1.15f;
	case ECityTimePhase::Dawn:     return 1.10f;
	default:                       return 1.00f;
	}
}

ECityTimePhase UTimeOfDaySubsystem::ComputePhase(float Hours) const
{
	if (Hours >= 5.0f && Hours < 8.0f)   return ECityTimePhase::Dawn;
	if (Hours >= 8.0f && Hours < 18.0f)  return ECityTimePhase::Day;
	if (Hours >= 18.0f && Hours < 21.0f) return ECityTimePhase::Dusk;
	return ECityTimePhase::Midnight;
}
