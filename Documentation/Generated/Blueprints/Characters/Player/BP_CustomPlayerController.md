# BP_CustomPlayerController

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Player/BP_CustomPlayerController`  
**Direct parent:** `CustomPlayerController`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_CustomPlayerController` and its visible editor-side structure.

Direct parent class: `CustomPlayerController`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **3 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

### Implemented Functions

- `UserConstructionScript`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### UserConstructionScript

- **Nodes inspected:** 1

**Observed flow:**

- The `Construction Script` function graph has an explicit function entry point.

### EventGraph

- **Nodes inspected:** 2
- **Event entry points:** `BeginPlay`, `Tick`

**Observed flow:**

- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 6. Asset Relationships

### Dependencies

- `/Game/SwordGame/Inputs/IMC_Abilities`
- `/Game/SwordGame/Inputs/IMC_Movement`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_Aura`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_Primary`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_Secondary`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_TeleportTo`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_Tertiary`
- `/Game/SwordGame/Inputs/InputActions/IA_Equip_Weapon`
- `/Game/SwordGame/Inputs/InputActions/IA_Jump_Player`
- `/Game/SwordGame/Inputs/InputActions/IA_Look_Player`
- `/Game/SwordGame/Inputs/InputActions/IA_Move_Player`

### Referencers

- [BP_GameMode](../../Blueprints/GameMode/BP_GameMode.md) — `/Game/SwordGame/GameMode/BP_GameMode`
- [BP_Game_Mode](../../Blueprints/GameMode/BP_Game_Mode.md) — `/Game/SwordGame/GameMode/BP_Game_Mode`

*Relationship lists are restricted to `/Game/SwordGame`. References to assets outside this folder, including engine and third-party content, are intentionally omitted.*

---

## Developer Review Notes

This page is generated to provide an implementation inventory. Before using it as a definitive technical specification, review the Blueprint in Unreal Editor and add project-specific explanations for the following where applicable:

- What gameplay responsibility does this asset own?
- Which behaviour is inherited from a parent Blueprint or native C++ class?
- Which gameplay events, effects, tags, tasks, montages or VFX are important to its behaviour?
- What cleanup, cancellation or edge-case handling is implemented?
- Which implementation decisions were added or modified independently from the course material?

*The exporter does not infer designer intent, validate gameplay correctness, or prove that a referenced asset is exercised at runtime.*
