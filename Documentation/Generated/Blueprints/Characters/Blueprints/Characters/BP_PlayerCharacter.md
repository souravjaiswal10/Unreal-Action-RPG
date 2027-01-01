# BP_PlayerCharacter

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`  
**Direct parent:** `PlayerCharacter`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_PlayerCharacter` and its visible editor-side structure.

Direct parent class: `PlayerCharacter`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **17 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Calls `GetAbilitySystemComponent`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SetAbilityLevel`.
- Calls `AddToAbilityLevel`.
- Plays an animation montage.
- Calls `SetOverlayMaterial`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.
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

- **Nodes inspected:** 16
- **Event entry points:** `BeginPlay`, `ActorBeginOverlap`, `Tick`

**Observed flow:**

- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Calls `GetAbilitySystemComponent`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SetAbilityLevel`.
- Calls `AddToAbilityLevel`.
- Plays an animation montage.
- Calls `SetOverlayMaterial`.

## 6. Asset Relationships

### Dependencies

- [GA_ActivateAura](../../../Abilities/AbilitySystem/Abilities/GA_ActivateAura.md) — `/Game/SwordGame/AbilitySystem/Abilities/GA_ActivateAura`
- [GA_Aura_Heal](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_Heal.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_Heal`
- [GA_Aura_Magic](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_Magic.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_Magic`
- [GA_Aura_PowerUp](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_PowerUp.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_PowerUp`
- [GA_Death_Player](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Death_Player.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Death_Player`
- [GA_EndOfPlay](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_EndOfPlay.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_EndOfPlay`
- [GA_PlayerImpactCues](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_PlayerImpactCues.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_PlayerImpactCues`
- [GA_Primary](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Primary.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Primary`
- [GA_Secondary](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Secondary.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Secondary`
- [GA_TeleportTo](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_TeleportTo.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_TeleportTo`
- [GA_Tertiary](../../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_Tertiary.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Tertiary`
- [GE_InitializeAttributes](../../../Effects/AbilitySystem/GameplayEffects/GE_InitializeAttributes.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/GE_InitializeAttributes`
- [GE_ResetAttributes](../../../Effects/AbilitySystem/GameplayEffects/GE_ResetAttributes.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/GE_ResetAttributes`
- [ABP_Mannequin](ABP_Mannequin.md) — `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Attack`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Equip`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_PowerUp`
- [BP_WidgetComponent](../../../UI/Blueprints/UI/BP_WidgetComponent.md) — `/Game/SwordGame/Blueprints/UI/BP_WidgetComponent`
- [WBP_PlayerStatsWidget](../UI/WBP_PlayerStatsWidget.md) — `/Game/SwordGame/Blueprints/UI/WBP_PlayerStatsWidget`
- `/Game/SwordGame/FX/VisualEffects/Shield/M_Overlay_Shield`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_Aura`
- `/Game/SwordGame/Inputs/InputAbilities/IA_Abilities_LevelUp`

### Referencers

- [ABP_Mannequin](ABP_Mannequin.md) — `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin`
- [BP_GameMode](../../../Blueprints/GameMode/BP_GameMode.md) — `/Game/SwordGame/GameMode/BP_GameMode`
- [BP_Game_Mode](../../../Blueprints/GameMode/BP_Game_Mode.md) — `/Game/SwordGame/GameMode/BP_Game_Mode`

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
