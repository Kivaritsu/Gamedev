# Living Game Design & UE5 Architecture Plan
**Working Title:** *Project: Modern Awakening* (TBD)  
**Engine & Stack:** Unreal Engine 5 (C++ Core + Blueprints + Gameplay Ability System)  
**Genre:** First-Person Story-Driven Action RPG / Dark Modern Supernatural Cultivation  
**Scope:** Small, High-Density Corrupted Urban Open World with Full 3D FPP Combat & Intimate/Coercive Interactions

---

## 1. Confirmed Foundation & World Pillars

1. **Tone & Setting — Crime-Heavy Corrupted Dystopian World:**  
   A gritty modern metropolis choked by street crime, corporate syndicates, and supernatural exploitation. Publicly celebrated pillars of society—**the government, famous guilds, and celebrity awakened elites**—project heroic images while running **corrupted, hidden agendas** (human trafficking/experimentation, rigged laws, illicit essence harvesting, cartel collusion).
2. **Dual-Tradition Cultivation (Eastern Dantian vs. Western Heart Mana Circle):**  
   Players are not restricted to Eastern martial cultivation. At character progression setup, they choose between **Eastern Cultivation (Dantian Core)** or **Western Magic Cultivation (Mana Circle over the Heart)**—and can train in *any* technique regardless of their Innate Gift (with synergy bonuses for matching gift categories).
3. **Secret Dual-Class Cultivation (Hidden Feature):**  
   A rare **Dual-Core Method (simultaneous Dantian + Heart Mana Circle)** exists in the game world. It is **never shown or offered in character creation or standard menus**—it can only be uncovered through **hidden records, forbidden archives, and high hidden conditions** (to be detailed later).
4. **Moral Freedom & Dark Player Agency:**  
   In a lawless, corrupted dystopia, the player can act as a vigilante, pragmatist, or predator—engaging in **criminal acts** (extortion, theft, hits, black-market smuggling) as well as **taking NPCs by force or systematically corrupting them**, triggering heat, notoriety, retaliation, and psychological/story consequences.

---

## 2. Character Setup: Innate Gifts & Cultivation Method

### 2.1 Step 1 — Choose 1 of 4 Innate Inborn Gifts
At New Game, the player selects **one Innate Gift** (`UGiftDefinition`), setting initial attribute modifiers, a signature combat mechanic, and dialogue/world tags:

| Innate Gift | Core Fantasy & Combat Focus | Primary Attributes | Signature Starter Mechanic |
| :--- | :--- | :--- | :--- |
| **Sword** | Manual bladework, directional/timed parries, blade aura | Agility, Precision, Edge | *Keen Edge*: Extended timed-parry window, posture break bonus, aura-slash waves |
| **Mind** | Telekinesis, mental pressure, sensory reading, illusions | Willpower, Perception, Spirit | *Third Eye*: Focus pulse, detect hidden entities/intent, telekinetic shove, mental coercion |
| **Magic** | Manual spell aiming, sigil casting, elemental reactions | Intelligence, Essence Pool, Resonance | *Arcane Conduit*: Free-aim spellcasting, mana channeling, elemental wards/detonations |
| **Physical** | Body tempering, heavy impact, grappling/unarmed, poise | Strength, Vitality, Stamina | *Iron Frame*: Hyper-armor frames on heavy attacks, high stagger resistance, rapid stamina regen |

### 2.2 Step 2 — Choose Cultivation Tradition & Any Starting Technique
Players choose their foundational **Cultivation Core**:
- **Eastern Martial Cultivation (`Cultivation.Method.EasternDantian`):** Refines Qi in the **Dantian** through meridians; advances through Cultivation Realms (*Dormant → Awakened → Tempered → Resonant → Transcendent*).
- **Western Arcane Cultivation (`Cultivation.Method.WesternHeartCircle`):** Engraves concentric **Mana Circles over the Heart**; advances through Circle Tiers (*1st Circle → 9th Circle* mapped across progression tiers).

**Freedom + Synergy Rule:**  
- A player with *any* Innate Gift (e.g., `Physical`) can freely choose *any* cultivation method (e.g., Western Heart Circle) or any starting training technique.
- Choosing a technique whose category aligns with the player's Innate Gift grants a **training synergy bonus** (default `1.5x` Technique XP & comprehension rate).

### 2.3 Hidden Feature — Dual-Class Cultivation (`Dantian + Heart Mana Circle`)
- **Visibility:** Completely hidden from New Game setup, public dojos, and standard UI.
- **Discovery:** Uncovered only by piecing together **hidden records** (redacted government vaults, ancient dual-scriptures, corrupted guild black-boxes) and fulfilling **strict hidden conditions** (to be defined in future development).
- **Payoff:** Unlocks simultaneous cultivation of **both Dantian Qi and Heart Mana Circles**, enabling hybrid abilities, dual-resource pools/conversions, and unique Dual-Class techniques.

---

## 3. Training, Grinding & Cultivation System

```mermaid
flowchart LR
    A["Choose Innate Gift (1 of 4)"] --> B["Choose Core Method: Eastern Dantian OR Western Heart Circle"]
    B --> C["Choose Any Starting Technique (Bonus XP if aligned with Gift)"]
    C --> D["Grind Training / Combat / Meditation / Dual Cultivation"]
    D --> E{"Bottleneck Reached?"}
    E -- No --> D
    E -- Yes --> F["Breakthrough Trial (Combat / Spirit Node / Elixir / Coerced or Consensual Dual Cultivation)"]
    F --> G["Advance Realm or Heart Circle"]
    D -. "Hidden Records + Secret Conditions" .-> H["UNLOCK HIDDEN DUAL-CLASS (Dantian + Heart Circle)"]
```

---

## 4. Core Gameplay Systems (UE5 Real-Time 3D FPP)

### 4.1 Manual Real-Time Combat System
- **Controls:** Full manual FPP action via **UE5 Enhanced Input + GAS**: light/heavy melee & spells, directional **dodge** (i-frames), **hold block**, and **timed parry** (stamina refund + posture break + riposte).
- **Dual-Tradition Expression:** Eastern techniques emphasize aura-infused strikes, meridian bursts, and body tempering; Western techniques emphasize Heart Circle chanting/sigil weaving, mana constructs, and spell layering.

### 4.2 Corrupted Dystopian Open World & Factions
A compact, crime-ridden urban sector (5–6 UE5 World Partition zones) ruled by rotten institutions:
1. **Safehouse / Slum Apartment:** Private cultivation, weapon/manual stash, captive/guest interactions, hiding from city heat.
2. **Neon Commercial Strip & Celebrity District:** Glitzy corporate/celebrity fronts hiding protection rackets and VIP underground clubs.
3. **Public Hunter Bureau & Registered Dojos/Academies:** Government-licensed training halls pushing biased curricula while suppressing dangerous records.
4. **Corporate Arcane Tower:** Western Heart Circle research labs conducting unethical human/monster trials behind philanthropy.
5. **Syndicate Alley & Black Market:** Illegal Eastern/Western manuals, stolen relics, bounty contracts, blackmail networks, and human trafficking rings.
6. **Contaminated Transit & Forgotten Shrine:** Lawless spirit/mana anomaly zone housing rogue beasts, hidden records, and forbidden cultivation sites.

### 4.3 Crime, Corruption & Social/Intimacy Mechanics
- **Player Crime & Infamy (`FPlayerInfamyState`):**
  - Track **District Heat / Wanted Level**, **Underworld Notoriety**, and **Corruption Alignment**.
  - Criminal actions (robbery, assassination, blackmail, illegal essence extraction, coercion) affect public vs. syndicate reactions and trigger ambushes or corrupt payoffs.
- **6-Axis NPC Relationship & Psychology Model (`FNPCRelationshipState`):**
  - *Affinity* (warmth), *Trust* (loyalty/secrets), *Respect* (prowess), *Attraction* (desire), plus **Corruption (0–100)** (how far the NPC's morals/principles have been broken or twisted by the player) and **Submission / Fear (0–100)** (coercive compliance).
- **3D FPP Intimate & Coercive Interactions (`UIntimacyComponent`):**
  - Supports multiple narrative approaches (`Consensual`, `SeductionOrManipulation`, `Corrupted`, `Forced`) all staged via `AIntimacyStageActor` paired 3D FPP skeletal montages (with a global `Full3DAnimated` / `FadeToBlack` setting).
  - **Consequences:** Coercive or forced acts spike **Crime Heat**, drop Trust/Affinity (unless paired with systematic **Corruption** or `[Mind]` conditioning), unlock fear/blackmail compliance or vengeful retaliation/bounty hunters, while consensual/corrupted bonds can feed into **Dual Cultivation** or blackmail leverage.

---

## 5. UE5 Technical Architecture Updates

- `Core/MAGameplayTags`: Tags for `Cultivation.Method.EasternDantian`, `Cultivation.Method.WesternHeartCircle`, `Cultivation.Method.HiddenDualCore`, `Intimacy.Approach.*`, `NPC.State.Corrupted`, `NPC.State.Subjugated`.
- `Cultivation/TechniqueDefinition`: Stores `CultivationMethodTag` (Eastern vs. Western vs. Dual), `AlignedGiftTag` (for training synergy bonus), and `bIsHiddenTechnique`.
- `Cultivation/CultivationComponent`: Tracks `PrimaryMethodTag`, `DantianTier`, `HeartCircleRank`, `bDualCoreUnlocked`, and exposes `UnlockHiddenDualCore(...)` gated behind secret conditions.
- `SocialAndIntimacy/RelationshipTypes` & `IntimacyComponent`: Tracks `Corruption`, `SubmissionFear`, `FPlayerInfamyState`, and `EIntimacyApproach` validation & aftermath.

---

## 6. Pending Details to Define Together Later
1. **Exact Hidden Conditions** for unlocking the Dual-Class (`Dantian + Heart Mana Circle`) system and where the hidden records are placed.
2. **Named Corrupt Entities:** Specific government officials, famous guilds, celebrity elites, and underworld syndicates.
3. **Corruption & Coercion Loop Details:** Exact mechanics for breaking/corrupting an NPC (blackmail, `[Mind]` abilities, prolonged captivity/dependency, or syndicate contracts) and their counter-reactions.
