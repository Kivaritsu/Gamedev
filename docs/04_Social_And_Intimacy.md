# Social, Corruption & 3D FPP Intimate Interactions

## 1. 6-Axis NPC Relationship & Psychology Model (`FNPCRelationshipState`)
Every major NPC tracks:
- **Affinity (0–100):** Personal warmth and liking.
- **Trust (0–100):** Willingness to share hidden faction secrets.
- **Respect (-100 to 100):** Recognition of combat prowess and cultivation rank.
- **Attraction (0–100):** Romantic and sexual interest.
- **Corruption (0–100):** Degree to which the NPC's principles have been eroded or twisted by the player.
- **Submission / Fear (0–100):** Compliance driven by intimidation, leverage, or force.

## 2. Intimate & Coercive Interaction Approaches (`EIntimacyApproach`)
All scenes stage via `AIntimacyStageActor` with paired 3D FPP skeletal montages (with `Full3DAnimated` / `FadeToBlack` toggle):
1. **Consensual:** High `Attraction` + `Trust`; builds Affinity/Trust and unlocks voluntary **Dual Cultivation** bonuses.
2. **Seduction / Manipulation:** Uses charm, leverage, or `[Mind]` persuasion to lower defenses.
3. **Corrupted:** Triggered once an NPC's `Corruption` crosses key thresholds, opening dark/twisted loyalty and secret access.
4. **Forced / Coercive:** Taking someone by force or intimidation in this dark dystopian setting—spikes **DistrictHeat**, damages Affinity/Trust, raises `SubmissionFear`, and can trigger retaliation, escape attempts, or long-term psychological corruption arcs.
