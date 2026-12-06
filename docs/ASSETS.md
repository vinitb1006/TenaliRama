# Making It Look Real — Asset Pipeline

The project ships with **placeholder figures** (engine primitive meshes) so it runs immediately. This document is the exact pipeline to reach GTA-grade realism. None of it requires code changes — visuals swap in through components and materials.

## 1. Characters: MetaHuman (free, Epic)

This is the single biggest realism jump — photoreal digital humans, free, made in Epic's browser-based tool.

1. Go to [metahuman.unrealengine.com](https://metahuman.unrealengine.com) (free Epic account).
2. Create **5 heroes** (enough for all speaking roles):
   - Tenali Rama — lean, early-30s, traditional dhoti/angavastram, bright expressive face (wit needs facial animation)
   - Emperor Krishnadevaraya — regal, gold-ornamented
   - Meenakshi — middle-aged merchant, silk sari
   - Gate Guard Bhima — heavy build, guard attire
   - Chief Priest Raghavacharya — austere, sacred thread
3. For each: export as **MetaHuman source**, download into the project via Quixel Bridge (MetaHumans are delivered into UE directly).
4. In UE: retarget to the **UE5 Manny/Quinn skeleton** (same skeleton our `ACharacter` classes use — zero code changes).
5. Replace visuals:
   - Player: select `PlaceholderBody`/`PlaceholderHead` in `ATenaliRamaCharacter` → hide them, drag the MetaHuman Blueprint into the character Blueprint child, attach to the capsule.
   - NPCs: same swap per-actor, or add a `USkeletalMeshComponent` swap on `ATenaliRamaNPC`.
6. Clothing: MetaHuman Creator outfits are Western by default — use **Marketplace cloth packs** (or Marvelous Designer for custom dhoti/sari) plus [Tailor-made Indian attire asset packs on Fab](https://www.fab.com).

Facial animation for dialogue: MetaHumans support **Live Link Face** (iPhone) and **audio-driven curves**. For Chapter 1, add lip-sync via the `Audio2Face`-style audio-driven animation or record with Live Link Face.

## 2. World: Quixel Megascans (free with UE)

The city of Vijayanagara (modern Hampi) is unusually lucky: Megascans contains authentic South Indian granite temple assets.

- Search Fab/Megascans for: **Hampi**, **granite temple**, **South Indian pillar**, **stone chariot**, **Gopuram**
- Hampi's real monuments (Virupaksha temple, Vittala temple stone chariot) are directly usable as reference and scan-adjacent assets
- Fabric stalls, pottery, brass utensils: scan packs exist; arrange per the blockout layout in `Tools/build_chapter1_level.py` (same positions, swap meshes)
- Terrain: use the **Water plugin + Landmass plugin** (already enabled in `TenaliRamaWit.uproject`) for the Tungabhadra riverbank the city sits on

## 3. Lighting for the "City of Victory" look

- Lumen GI + virtual shadow maps are already enabled (`Config/DefaultEngine.ini`)
- Target look: harsh Deccan sun (warm, high intensity), deep blue sky bounce, morning fog near the river (ExponentialHeightFog is spawned by the level script)
- Post-process: slight film grain + high contrast curve; Vijayanagara should feel golden and imposing

## 4. Animation

- **Locomotion**: free UE5 Manny locomotion set (walk/run/sprint/jump) — retargets to MetaHumans; for the player, keep the default `CharacterMovementComponent` settings already tuned in `TenaliRamaCharacter.cpp`
- **NPC wandering** already works via `AAIController::MoveToLocation`; add a locomotion state machine on the MetaHuman animation blueprint
- **Idle talk gestures**: free "Mo Cap Online" / Marketplace gesture packs for the court scenes

## 5. Recommended order of work

1. MetaHuman for Tenali Rama + 4 key NPCs → instant "this looks real" demo
2. Megascans for the bazaar row (highest screen-time area)
3. Palace granite set + throne hall
4. Cloth/sari packs for crowd NPCs
5. Crowd system (Mass Entity) for a living bazaar — GTA-style crowds
