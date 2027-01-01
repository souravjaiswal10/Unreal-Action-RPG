# BP_WidgetComponent

**Asset type:** UI  
**Asset path:** `/Game/SwordGame/Blueprints/UI/BP_WidgetComponent`  
**Direct parent:** `GASWidgetComponent`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_WidgetComponent` and its visible editor-side structure.

Direct parent class: `GASWidgetComponent`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **2 graph node(s)** in this Blueprint.

- The `Begin Play` event is the event entry point (`Begin Play`). No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveBeginPlay` — Blueprint implementable event for when the component is beginning play, called before its owning actor's BeginPlay or when the component is dynamically created if the Actor has already BegunPlay.
- `ReceiveTick` — Event called every frame if tick is enabled

### Implemented Functions

- *No implemented Blueprint function graphs reported by the editor API.*

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### EventGraph

- **Nodes inspected:** 2
- **Event entry points:** `Begin Play`, `Tick`

**Observed flow:**

- The `Begin Play` event is the event entry point (`Begin Play`). No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- [BP_PlayerCharacter](../../../Characters/Blueprints/Characters/BP_PlayerCharacter.md) — `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`
- [BP_Base_Enemy](../../../Characters/Blueprints/Characters/Enemies/BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`
- [BP_Enemy_Melee](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Melee.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Melee`
- [BP_Enemy_Warrok](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Warrok.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Warrok`
- [BP_Enemy_ranged](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_ranged.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_ranged`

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
