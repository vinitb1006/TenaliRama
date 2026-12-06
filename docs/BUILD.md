# Building & Running

## Requirements

- Windows 10/11 x64
- Unreal Engine **5.4** (Epic Games Launcher, free)
- Visual Studio 2022 with the **Game development with C++** workload (Windows 10/11 SDK + Unreal Engine installer component)

## Editor build (fastest)

1. Double-click `TenaliRamaWit.uproject`.
2. Confirm the build prompt (compiles the `TenaliRamaWit` C++ module).
3. In the editor: **Tools → Execute Python Script → `Tools/build_chapter1_level.py`**.
   This creates and saves `/Game/Maps/Chapter1_Vijayanagara` — the playable Chapter 1 city.
4. Open that map (if not auto-opened) and press **Play**.

## Command-line build

```bat
:: Development Editor build
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" TenaliRamaWitEditor Win64 Development -project="%CD%\TenaliRamaWit.uproject" -waitmutex

:: Package a shipping Windows build
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="%CD%\TenaliRamaWit.uproject" -noP4 -platform=Win64 -clientconfig=Shipping -cook -allmaps -build -stage -pak -archive -archivedirectory="%CD%\Builds\Windows"
```

The packaged build includes `Content/Data/*.json` automatically (see `DirectoriesToAlwaysStageAsUFS` in `Config/DefaultGame.ini`).

## Console builds

See [CONSOLES.md](CONSOLES.md) — console toolchains require licensed platform SDKs and are documented there step by step.

## Troubleshooting

- **"Modules are missing or out of date"** → right-click `TenaliRamaWit.uproject` → *Generate Visual Studio project files*, then build in VS or reopen.
- **NPCs stand still** → the level needs navmesh; re-run `Tools/build_chapter1_level.py` (it spawns `NavMeshBoundsVolume`).
- **Dialogue shows "no conversation"** → `Content/Data/dialogue_chapter1.json` must exist relative to `Content/`; it is loaded at runtime.
