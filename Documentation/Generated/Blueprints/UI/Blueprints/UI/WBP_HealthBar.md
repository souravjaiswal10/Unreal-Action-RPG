# WBP_HealthBar

**Asset type:** UI  
**Asset path:** `/Game/SwordGame/Blueprints/UI/WBP_HealthBar`  
**Direct parent:** `GASAttributeWidget`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `WBP_HealthBar` and its visible editor-side structure.

Direct parent class: `GASAttributeWidget`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **3 graph(s)** and **79 graph node(s)** in this Blueprint.

- The `SetDamagePercent` function graph contains this observed execution flow: Branches execution based on a condition.
- On the **True** path: Calls `SetVisibility` → Calls `SetPercent`.
- On the **False** path: Calls `SetVisibility` → Calls `SetPercent`.
- The `SpawnDamageNumbers` function graph contains this observed execution flow: Branches execution based on a condition.
- From **then_0**: Branches execution based on a condition.
- From **then_0**: Calls `SpawnSystemAtLocation`.
- From **then_1**: Calls `Add Local Offset`.
- From **then_3**: Calls `SetTextureObject`.
- From **then_4**: Branches execution based on a condition.
- On the **True** path: Calls `Set Niagara Variable By String (LinearColor)`.
- On the **False** path: Calls `Set Niagara Variable By String (LinearColor)`.
- The `PreConstruct` event is the event entry point (`PreConstruct`). No outgoing execution connection was detected by the exporter.
- The `Construct` event is the event entry point (`Construct`). No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.
- When `On Attribute Change` fires, the observed execution path is: Calls `SetDamagePercent` → Calls `SpawnDamageNumbers`.

**Observed gameplay/engine operations:**

- Calls `SetPercent`.
- Calls `SafeDivide`.
- Branches execution based on a condition.
- Calls `SetVisibility`.
- Calls `Absolute (Float)`.
- Calls `Floor to Integer64`.
- Calls `To String (Integer64)`.
- Calls `GetCharacterArrayFromString`.
- Calls `Get Actor Location`.
- Calls `SpawnSystemAtLocation`.
- Calls `Add Local Offset`.
- Calls `GetOwningPlayer`.
- Calls `GetCameraRotation`.
- Calls `GetRightVector`.
- Calls `SetTextureObject`.
- Calls `String To Integer`.
- Calls `Set Niagara Variable By String (LinearColor)`.
- Calls `SetDamagePercent`.
- Calls `SpawnDamageNumbers`.

## 3. Blueprint Structure

### Implemented Events

- `BP_OnAttributeChange` — Blueprint hook for updating the displayed current and maximum values.
- `Construct` — Called after the underlying slate widget is constructed.  Depending on how the slate object is used this event may be called multiple times due to adding and removing from the hierarchy. If you need a true called-once-when-created event, use OnInitialized.
- `PreConstruct` — Called by both the game and the editor.  Allows users to run initial setup for their widgets to better preview the setup in the designer and since generally that same setup code is required at runtime, it's called there as well.  **WARNING** This is intended purely for cosmetic updates using locally owned data, you can not safely access any game related state, if you call something that doesn't expect to be run at editor time, you may crash the editor.  In the event you save the asset with blueprint code that causes a crash on evaluation.  You can turn off PreConstruct evaluation in the Widget Designer settings in the Editor Preferences.
- `Tick` — Ticks this widget.  Override in derived classes, but always call the parent implementation.  @param  MyGeometry The space allotted for this widget @param  InDeltaTime  Real time passed since last tick

### Implemented Functions

- `SetDamagePercent`
- `SpawnDamageNumbers`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### SetDamagePercent

- **Nodes inspected:** 8

**Observed flow:**

- The `SetDamagePercent` function graph contains this observed execution flow: Branches execution based on a condition.
- On the **True** path: Calls `SetVisibility` → Calls `SetPercent`.
- On the **False** path: Calls `SetVisibility` → Calls `SetPercent`.

**Recognised operations:**

- Calls `SetPercent`.
- Calls `SafeDivide`.
- Branches execution based on a condition.
- Calls `SetVisibility`.

### SpawnDamageNumbers

- **Nodes inspected:** 61

**Observed flow:**

- The `SpawnDamageNumbers` function graph contains this observed execution flow: Branches execution based on a condition.
- From **then_0**: Branches execution based on a condition.
- From **then_0**: Calls `SpawnSystemAtLocation`.
- From **then_1**: Calls `Add Local Offset`.
- From **then_3**: Calls `SetTextureObject`.
- From **then_4**: Branches execution based on a condition.
- On the **True** path: Calls `Set Niagara Variable By String (LinearColor)`.
- On the **False** path: Calls `Set Niagara Variable By String (LinearColor)`.

**Recognised operations:**

- Branches execution based on a condition.
- Calls `Absolute (Float)`.
- Calls `Floor to Integer64`.
- Calls `To String (Integer64)`.
- Calls `GetCharacterArrayFromString`.
- Calls `Get Actor Location`.
- Calls `SpawnSystemAtLocation`.
- Calls `Add Local Offset`.
- Calls `GetOwningPlayer`.
- Calls `GetCameraRotation`.
- Calls `GetRightVector`.
- Calls `SetTextureObject`.
- Calls `String To Integer`.
- Calls `Set Niagara Variable By String (LinearColor)`.

**Blueprint graph comments:**

- Old Value is not equal to zero
- Get Amount of Damage in String form.
- Spawn Number System
- Offset the digit
- Increase offset for next digit
- Set Number Texture

### EventGraph

- **Nodes inspected:** 10
- **Event entry points:** `PreConstruct`, `Construct`, `Tick`, `On Attribute Change`

**Observed flow:**

- The `PreConstruct` event is the event entry point (`PreConstruct`). No outgoing execution connection was detected by the exporter.
- The `Construct` event is the event entry point (`Construct`). No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.
- When `On Attribute Change` fires, the observed execution path is: Calls `SetDamagePercent` → Calls `SpawnDamageNumbers`.

**Recognised operations:**

- Calls `SetDamagePercent`.
- Calls `SpawnDamageNumbers`.

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- [BP_Base_Enemy](../../../Characters/Blueprints/Characters/Enemies/BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`
- [WBP_PlayerStatsWidget](../../../Characters/Blueprints/UI/WBP_PlayerStatsWidget.md) — `/Game/SwordGame/Blueprints/UI/WBP_PlayerStatsWidget`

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
