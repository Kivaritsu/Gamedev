#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "MAAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * Core RPG and real-time combat GAS AttributeSet shared by the player and NPC combatants.
 */
UCLASS()
class MODERNAWAKENING_API UMAAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UMAAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// --- Vitals ---
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, MaxStamina)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData Essence;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Essence)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData MaxEssence;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, MaxEssence)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData Poise;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Poise)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Vitals")
	FGameplayAttributeData MaxPoise;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, MaxPoise)

	// --- Core RPG Stats ---
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Strength)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Agility;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Agility)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Intelligence)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Willpower;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Willpower)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Perception;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Perception)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Precision;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Precision)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stats")
	FGameplayAttributeData Vitality;
	ATTRIBUTE_ACCESSORS(UMAAttributeSet, Vitality)

private:
	/** Clamps a vital attribute to [0, MaxAttributeValue] uniformly. */
	void ClampVitalAttribute(const FGameplayAttribute& TargetAttr, FGameplayAttributeData& VitalData, float MaxVal) const;
};
