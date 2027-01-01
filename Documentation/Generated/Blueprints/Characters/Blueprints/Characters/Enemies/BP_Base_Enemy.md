# BP_Base_Enemy

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`  
**Direct parent:** `EnemyCharacter`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Base_Enemy` and its visible editor-side structure.

Direct parent class: `EnemyCharacter`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **4 graph(s)** and **31 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `SetFacingRotation` function graph contains this observed execution flow: Calls `Set Actor Rotation`.
- The `GetTimelineLength` function graph has an explicit function entry point.
- When `RotateToTarget` fires, the observed execution path is: Calls `SetFacingRotation`.
- `SetWarpTarget` is the event entry point (`SetWarpTarget`) and connects to `Get`.
- From **then**: Calls `PrintString` → Calls `AddOrUpdateWarpTargetFromTransform`.
- From **else**: Calls `PrintString`.

**Observed gameplay/engine operations:**

- Calls `Set Actor Rotation`.
- Calls `Get Actor Rotation`.
- Calls `Get Actor Location`.
- Calls `FindLookAtRotation`.
- Calls `ToQuaternion (Rotator)`.
- Calls `Slerp (Quat)`.
- Calls `ToRotator (Quat)`.
- Calls `GetTimelineLength`.
- Calls `SetFacingRotation`.
- Calls `AddOrUpdateWarpTargetFromTransform`.
- Calls `Get Actor Transform`.
- Calls `PrintString`.
- Calls `GetDisplayName`.

## 3. Blueprint Structure

### Implemented Events

- `RotateToTarget` — Blueprint hook for rotating toward the specified actor.
- `SetWarpTarget` — Blueprint hook for setting the motion-warp target.

### Implemented Functions

- `GetTimelineLength`
- `SetFacingRotation`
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

### SetFacingRotation

- **Nodes inspected:** 13

**Observed flow:**

- The `SetFacingRotation` function graph contains this observed execution flow: Calls `Set Actor Rotation`.

**Recognised operations:**

- Calls `Set Actor Rotation`.
- Calls `Get Actor Rotation`.
- Calls `Get Actor Location`.
- Calls `FindLookAtRotation`.
- Calls `ToQuaternion (Rotator)`.
- Calls `Slerp (Quat)`.
- Calls `ToRotator (Quat)`.

### GetTimelineLength

- **Nodes inspected:** 4

**Observed flow:**

- The `GetTimelineLength` function graph has an explicit function entry point.

**Recognised operations:**

- Calls `GetTimelineLength`.

### EventGraph

- **Nodes inspected:** 13
- **Event entry points:** `RotateToTarget`, `SetWarpTarget`

**Observed flow:**

- When `RotateToTarget` fires, the observed execution path is: Calls `SetFacingRotation`.
- `SetWarpTarget` is the event entry point (`SetWarpTarget`) and connects to `Get`.
- From **then**: Calls `PrintString` → Calls `AddOrUpdateWarpTargetFromTransform`.
- From **else**: Calls `PrintString`.

**Recognised operations:**

- Calls `SetFacingRotation`.
- Calls `AddOrUpdateWarpTargetFromTransform`.
- Calls `Get Actor Transform`.
- Calls `PrintString`.
- Calls `GetDisplayName`.

## 6. Asset Relationships

### Dependencies

- [GA_HitReact_Ability](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/GA_HitReact_Ability.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/GA_HitReact_Ability`
- [GE_InitializeAttributes](../../../../Effects/AbilitySystem/GameplayEffects/GE_InitializeAttributes.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/GE_InitializeAttributes`
- [GE_ResetAttributes](../../../../Effects/AbilitySystem/GameplayEffects/GE_ResetAttributes.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/GE_ResetAttributes`
- [BP_WidgetComponent](../../../../UI/Blueprints/UI/BP_WidgetComponent.md) — `/Game/SwordGame/Blueprints/UI/BP_WidgetComponent`
- [WBP_HealthBar](../../../../UI/Blueprints/UI/WBP_HealthBar.md) — `/Game/SwordGame/Blueprints/UI/WBP_HealthBar`
- [BP_Health_PickUp](../../../../Blueprints/GameObjects/PickUps/BP_Health_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Health_PickUp`
- [BP_Mana_PickUp](../../../../Blueprints/GameObjects/PickUps/BP_Mana_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Mana_PickUp`
- [BP_PowerUp_PickUp](../../../../Blueprints/GameObjects/PickUps/BP_PowerUp_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_PowerUp_PickUp`
- [BP_EnemyController](../../../Player/BP_EnemyController.md) — `/Game/SwordGame/Player/BP_EnemyController`

### Referencers

- [GA_SearchForTargets](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/GA_SearchForTargets.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/GA_SearchForTargets`
- [GA_Death](../../../../Abilities/AbilitySystem/Abilities/GA_Death.md) — `/Game/SwordGame/AbilitySystem/Abilities/GA_Death`
- [BP_Enemy_Melee](BP_Enemy_Melee.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Melee`
- [BP_Enemy_Mutant](BP_Enemy_Mutant.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Mutant`
- [BP_Enemy_Paladin](BP_Enemy_Paladin.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Paladin`
- [BP_Enemy_Vampire](BP_Enemy_Vampire.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Vampire`
- [BP_Enemy_Warrok](BP_Enemy_Warrok.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Warrok`
- [BP_Enemy_ranged](BP_Enemy_ranged.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_ranged`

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
