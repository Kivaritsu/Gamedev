# Manual Real-Time FPP Combat & GAS Design

## 1. Combat Philosophy
Combat is **100% manual and real-time** from a true first-person perspective:
- No auto-lock combat or passive stat-roll hit resolution.
- Timing, spacing, directional facing, and resource management decide fights.

## 2. Core Player Actions (Enhanced Input -> GAS)
| Action | Input Behavior | Resource & State Tags | Outcome |
| :--- | :--- | :--- | :--- |
| **Light Attack** | Tap Primary | Low `Stamina` | Fast combo chain / quick spell bolt |
| **Heavy Attack** | Hold Primary | Medium `Stamina` or `Essence` | Posture-breaking strike / charged spell / TK slam |
| **Block** | Hold Secondary | Continuous `Stamina` drain on hit | Mitigates physical/light magic damage (`Combat.State.Blocking`) |
| **Timed Parry** | Tap Secondary right before hit | Refunds `Stamina` on success | Triggers hitstop, reflects `Poise` damage, opens riposte (`Combat.State.Parrying`) |
| **Directional Dodge** | Input + Direction | Fixed `Stamina` | Burst movement + brief i-frames (`Combat.State.Dodging`) |
| **Technique Skills** | Hotkeys 1–4 | `Essence` / `Stamina` + Cooldown | Active skills unlocked by cultivated Techniques |

## 3. Core GAS Attributes (`UMAAttributeSet`)
- **Vitals:** `Health` / `MaxHealth`, `Stamina` / `MaxStamina`, `Essence` / `MaxEssence`, `Poise` / `MaxPoise`
- **Core RPG Stats:** `Strength`, `Agility`, `Intelligence`, `Willpower`, `Perception`, `Precision`, `Vitality`
