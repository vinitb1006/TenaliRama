# Platforms: Windows PC & Consoles

## Why Unreal Engine 5 is the correct stack for this game

| Requirement | UE5 answer |
|---|---|
| GTA-class realistic visuals | Lumen/Nanite, MetaHumans, Megascans — the actual tooling of modern AAA games |
| Native Windows PC | DX12, SM6 — already configured in `Config/DefaultEngine.ini` |
| PlayStation / Xbox | First-party SDKs compile UE5 directly; our code is 100% engine C++ with no Windows-only dependencies |
| Nintendo Switch | UE5 supports Switch; scale down Nanite/Lumen via scalability settings |
| Performance headroom | Console scalability cvars tuned below |

## Windows (primary target)

Already fully configured:
- DX12 + SM6 shaders, Lumen hardware ray tracing, virtual shadow maps
- Packaging: `BuildCookRun` command in [BUILD.md](BUILD.md) produces a standalone `.exe` build

## PlayStation 5 / Xbox Series X|S

1. **Register as a licensed developer**: [playstation.com/partners](https://partners.playstation.net/) (PS) / [xbox.com/developers ID@Xbox](https://www.xbox.com/en-US/developers/id) (Xbox). Both are free to apply; approval takes weeks-months.
2. Once approved you get platform SDKs + the corresponding UE5 platform plugin (encrypted, per-license). Drop them into `Engine/Platforms/`.
3. Build the same project: `-platform=PS5` or `-platform=XboxSeriesX` in the `BuildCookRun` command. **No source changes are needed** — all gameplay is in `Source/TenaliRamaWit/` using only engine modules.
4. Input: Enhanced Input abstracts controllers. Add gamepad mappings in `SetupRuntimeInput()` (`TenaliRamaPlayerController.cpp`) — e.g. `EKeys::Gamepad_FaceButton_Bottom` for interact, `Gamepad_RightThumbstick` for look.

## Nintendo Switch

- UE5 supports Switch; disable Lumen hardware ray tracing and Nanite for the Switch target via scalability (` Scalability.ini` per-platform).
- The dialog/quest systems are pure C++ + JSON — they run unchanged.

## Portability guarantees already in the codebase

- **No Windows-only APIs.** Save system uses `UGameplayStatics::SaveGameToSlot` (works on every platform; console cert requires it be mapped to the platform's user-storage service, which UE does).
- **All content is data.** Dialogue, quests, riddles live in `Content/Data/*.json`, staged via `DirectoriesToAlwaysStageAsUFS`.
- **No engine-plugin lock-in.** Only first-party plugins (EnhancedInput, Water, Landmass).

## Store checklist (later)

- Steam: direct from Epic pack + Steamworks SDK
- Epic Games Store: direct
- PSN / Xbox: requires cert pass (TRC/XR) — the save system and controller support above are the two big cert-relevant pieces, both handled by engine defaults
