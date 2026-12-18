# Project: Modern Awakening

First-person story-driven action RPG in Unreal Engine 5 set in a modern urban world with both public and hidden supernatural entities and organizations.

## Workspace Layout
- `docs/` — Modular living design documentation (`00_Project_Overview.md` through `05_City_Mode_Architecture.md`).
- `Config/` — Engine configuration including `DefaultGameplayTags.ini`.
- `Data/` — Seed JSON definitions (`Gifts_Seed.json`, `Techniques_Seed.json`, `NPCs_Seed.json`) mirroring the C++ schemas.
- `Source/ModernAwakening/` — UE5 C++ core module:
  - `Core/` — `MAGameplayTags.*`, `MADemoGameMode.*`, and `UTimeOfDaySubsystem` (24h Dawn/Day/Dusk/Midnight clock & ambient cultivation boost).
  - `Character/MAAttributeSet.*` & `Character/MAPlayerCharacter.*` — GAS vitals/stats and RDR2/GTA V-inspired weighted FPP motion, strike, dodge, parry/block.
  - `Cultivation/` — `UGiftDefinition`, `UTechniqueDefinition`, and `UCultivationComponent` (Eastern Dantian vs. Western Heart Circle, training XP, gift synergy multipliers, realm bottlenecks, hidden Dual-Core unlock).
  - `SocialAndIntimacy/` — `RelationshipTypes.h` (6-axis NPC state + `FPlayerInfamyState`), `UDialogueComponent`, `AMANPCCharacter`, and `UIntimacyComponent`.
  - `World/` — `AMADemoTrainingRoom` (4-room safehouse interior), `AMACityDistrictActor` (6-district city layout), `UFactionManagerSubsystem` (public rep vs. hidden intel & bribery), and `AMADemoAlleyBlockout`.
- `Tools/Blender/` — `build_demo_assets.py` (4-room interior + rigged NPCs) and `build_city_sector.py` (6-district city sector blockout).

## Opening in Unreal Engine 5
1. Right-click `ModernAwakening.uproject` and select **Generate Visual Studio project files** (targeting Unreal Engine 5.4+).
2. Build `ModernAwakeningEditor` (`Development Editor | Win64`).
3. Import `Content/Models/VesperaVance.fbx` and `Content/Models/DemoTrainingRoom.fbx` into UE5 `Content/Models/`.
4. Create Blueprint `UGiftDefinition` and `UTechniqueDefinition` DataAssets in `Content/Data/` using `Data/Gifts_Seed.json` and `Data/Techniques_Seed.json` as reference values.
