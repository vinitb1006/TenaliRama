# Code Architecture

Unreal Engine 5.4, C++ module `TenaliRamaWit`. No Blueprints are required to run — everything works from C++ + JSON, and every hook is also Blueprint-accessible for content iteration.

```
Source/TenaliRamaWit/
├── TenaliRamaWitGameMode.{h,cpp}      Spawns the player pawn/controller
├── TenaliRamaCharacter.{h,cpp}        Third-person player: camera, movement, interaction sphere
├── TenaliRamaPlayerController.{h,cpp} Enhanced Input (runtime-built), HUD + dialogue UI, F5/F9 save
├── TenaliRamaNPC.{h,cpp}              NPC base: navmesh wandering, implements ITRInteractable
├── Interaction/TRInteractable.h       Interface: Interact() + GetInteractPrompt()
├── Dialogue/TRDialogueTypes.{h,cpp}   FDialogueNode / FDialogueChoice / FDialogueConversation + UTRDialogueAsset
├── Dialogue/TRDialogueComponent.{h,cpp}  Conversation runtime: loads JSON, applies wit/flags, drives UI
├── Quests/TRQuestTypes.{h,cpp}        FQuestDefinition / FQuestObjective (+ UTRQuestAsset)
├── Quests/TRQuestSubsystem.{h,cpp}    GameInstance subsystem: loads quest JSON, tracks objectives
├── Save/TRWitSaveGame.h               USaveGame snapshot (wit, flags, quests, transform)
├── Save/TRWitSaveSubsystem.{h,cpp}    Wit Points + story flags + save/load (GameInstance lifetime)
├── World/TRQuestTrigger.{h,cpp}       Volume that raises a story flag on player entry
└── UI/TRHUDWidget.{h,cpp}, UI/TRDialogueWidget.{h,cpp}  Pure C++ UMG (no WBP assets needed)
```

## Data flow (one full loop)

1. Player presses **E** near an NPC → `ATenaliRamaCharacter::HandleInteract` → `ITRInteractable::Execute_Interact` on the nearest actor in the interaction sphere.
2. `ATenaliRamaNPC` → `UTRDialogueComponent::BeginConversation` → parses `Content/Data/dialogue_chapter1.json` for the NPC's `ConversationID`.
3. Each node is pushed to `ATenaliRamaPlayerController::ShowDialogueNode` → `UTRDialogueWidget` renders the line + visible choices (wit-gated ones filtered).
4. A choice click → `UTRDialogueComponent::ChooseOption` → `UWitSaveSubsystem::AddWitPoints` / `SetStoryFlag`.
5. `UWitQuestSubsystem` (subscribed to `OnStoryFlagSet`) matches flags against the active quest's objectives → advances → broadcasts `OnCurrentObjectiveChanged` → HUD updates.
6. `ATRQuestTrigger` volumes raise positional flags (`GatesReached`, `PalaceCourtyard`).
7. **F5** serialises everything into `UWitSaveGame`; **F9** restores it, replays flags and repositions the player.

## Extending

- **New chapter content**: add conversations/objectives to the JSON files — no recompile.
- **New mechanics** (inventory, wit duels, crowd system): new subsystems on `UGameInstance`, same pattern as the two existing ones.
- **Realistic visuals**: swap placeholder meshes; the gameplay code never touches visuals (see [ASSETS.md](ASSETS.md)).
