#include "Character/MAAttributeSet.h"
#include "GameplayEffectExtension.h"

UMAAttributeSet::UMAAttributeSet()
{
	InitMaxHealth(100.0f);
	InitHealth(100.0f);
	InitMaxStamina(100.0f);
	InitStamina(100.0f);
	InitMaxEssence(50.0f);
	InitEssence(50.0f);
	InitMaxPoise(100.0f);
	InitPoise(100.0f);

	InitStrength(10.0f);
	InitAgility(10.0f);
	InitIntelligence(10.0f);
	InitWillpower(10.0f);
	InitPerception(10.0f);
	InitPrecision(10.0f);
	InitVitality(10.0f);
}

void UMAAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
	else if (Attribute == GetEssenceAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxEssence());
	}
	else if (Attribute == GetPoiseAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxPoise());
	}
}

void UMAAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	const FGameplayAttribute& EvaluatedAttr = Data.EvaluatedData.Attribute;
	if (EvaluatedAttr == GetHealthAttribute())
	{
		ClampVitalAttribute(EvaluatedAttr, Health, GetMaxHealth());
	}
	else if (EvaluatedAttr == GetStaminaAttribute())
	{
		ClampVitalAttribute(EvaluatedAttr, Stamina, GetMaxStamina());
	}
	else if (EvaluatedAttr == GetEssenceAttribute())
	{
		ClampVitalAttribute(EvaluatedAttr, Essence, GetMaxEssence());
	}
	else if (EvaluatedAttr == GetPoiseAttribute())
	{
		ClampVitalAttribute(EvaluatedAttr, Poise, GetMaxPoise());
	}
}

void UMAAttributeSet::ClampVitalAttribute(const FGameplayAttribute& TargetAttr, FGameplayAttributeData& VitalData, float MaxVal) const
{
	const float Current = VitalData.GetCurrentValue();
	const float Clamped = FMath::Clamp(Current, 0.0f, MaxVal);
	if (!FMath::IsNearlyEqual(Current, Clamped))
	{
		VitalData.SetCurrentValue(Clamped);
	}
}
