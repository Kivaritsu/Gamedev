#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

/** Native Gameplay Tags shared across Gifts, Cultivation, Combat, Factions, Districts, and Intimacy. */
namespace MAGameplayTags
{
	// Innate Gifts
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gift_Sword);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gift_Mind);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gift_Magic);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gift_Physical);

	// Starter & Hidden Techniques
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_FlowingSteel);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_StillWater);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_UrbanLeyline);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_NinePulse);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_GreyVeil);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Technique_DualCoreScripture);

	// Cultivation Traditions
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Method_EasternDantian);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Method_WesternHeartCircle);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Method_HiddenDualCore);

	// Cultivation Realms
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Realm_Dormant);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Realm_Awakened);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Realm_Tempered);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Realm_Resonant);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cultivation_Realm_Transcendent);

	// Manual Combat States
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Combat_State_Blocking);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Combat_State_Parrying);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Combat_State_Dodging);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Combat_State_Staggered);

	// Social, Corruption & Intimacy States
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_State_Active);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_Buff_DualCultivation);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_Approach_Consensual);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_Approach_Seduction);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_Approach_Corrupted);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Intimacy_Approach_Forced);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(NPC_State_Corrupted);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(NPC_State_Subjugated);

	// Corrupted Public & Underworld Factions
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Faction_CityBureau);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Faction_SilverHaloGuild);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Faction_AetherCorpRND);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Faction_CrimsonSyndicate);

	// City Districts
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_SafehouseAlley);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_NeonPlaza);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_HunterBureau);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_AetherTower);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_BlackMarket);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(District_OutskirtsShrine);
}
