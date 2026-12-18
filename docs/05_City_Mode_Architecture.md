# Full City Mode Architecture & Next Steps

## 1. 6-District Compact Open World (`AMACityDistrictActor`)
The interior 4-room Safehouse Compound connects seamlessly into a 6-district corrupted modern urban sector:

| District | Tag | Key Landmarks & Interactables | Factions & Threats |
| :--- | :--- | :--- | :--- |
| **1. Safehouse & Slum Alley** | `District.SafehouseAlley` | Safehouse Exterior Door (enters 4-room interior), Streetlamps, Alley Stash | Neutral / Syndicate spillover |
| **2. Neon Plaza & Celebrity Strip** | `District.NeonPlaza` | Silver Halo VIP Club, Celebrity Billboards, Extortion Booths | `Faction.SilverHaloGuild` |
| **3. Public Hunter Bureau & Dojo** | `District.HunterBureau` | Licensing Desk, Registered Dantian/Heart Circle Halls, Bribe Terminal | `Faction.CityBureau` |
| **4. Aether Corp R&D Tower** | `District.AetherTower` | Corporate Lobby, Security Gate, Restricted Lab Elevator | `Faction.AetherCorpRND` |
| **5. Black Market & Transit** | `District.BlackMarket` | Illicit Manual Broker, Contraband Fence, Syndicate Fixer | `Faction.CrimsonSyndicate` |
| **6. Contaminated Outskirts Shrine** | `District.OutskirtsShrine` | High-Density Spirit Node, Rogue Cultivator Combat Encounters, Hidden Dual-Core Fragment | Rogue Awakened & Hidden Entities |

## 2. Core City-Scale Subsystems
- **24-Hour Time-of-Day Cycle (`UTimeOfDaySubsystem`):** Transitions smoothly across `Dawn`, `Day`, `Dusk`, and `Midnight`. Nighttime grants a `1.40x` ambient cultivation density multiplier in outdoor hotspots and alters patrol visibility.
- **Dual-Layer Faction & Bribery Engine (`UFactionManagerSubsystem`):** Tracks `PublicReputation` vs. `HiddenAgendaIntel` per organization. When `DistrictHeat` crosses `25%` (`CorruptPatrols`) or `60%` (`SyndicateBounty`), players can fight, evade, or bribe corrupt Bureau officials (`TryBribeEnforcers`).
- **World Partition Streaming (UE5):** Each district is structured as a streamable World Partition cell around the central avenue (`64m × 64m` prototype sector scaling up to full city blocks).

## 3. Next Development Steps (City Mode Roadmap)
1. **City Sector Prototype (Done in WebGL + Blender + UE5 C++):** 6 district landmarks, Day/Night cycle, Faction HUD, Heat patrols, and real-time Outskirts combat.
2. **NPC Schedules & Crowd StateTrees:** Bind `UTimeOfDaySubsystem::OnTimePhaseChanged` to `AMANPCCharacter` StateTrees so Vespera, Kaelen, and Jax move between the Safehouse and their city districts by hour.
3. **Quest & Hidden Dual-Core Chain:** Connect hidden records across the Hunter Bureau archive, Aether Corp R&D server, and Outskirts Shrine to trigger `UCultivationComponent::UnlockHiddenDualCore`.
4. **Full Vehicle / Fast-Travel & Interior Level Streaming:** Add subway fast-travel nodes and async `LevelInstance` transitions between street exteriors and high-rise interiors.
