# GA_Primary

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Primary`  
**Direct parent:** `PrimaryGameplayAbility`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_Primary` and its visible editor-side structure.

Direct parent class: `PrimaryGameplayAbility`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **52 graph node(s)** in this Blueprint.

- `ActivateAbility` is the Gameplay Ability activation entry point and connects to `Reroute Node`.
- From **then_0**: Applies a Gameplay Effect.
- From **then_1**: Casts an object to a specific class before using class-specific functionality.
- From **CastFailed**: Calls `PrintString`.
- From **then_2**: Plays an animation montage and waits for its completion or interruption.
- From **then**: Calls `MontageJumpToSection`.
- From **OnCompleted**: Ends the Gameplay Ability.
- From **OnInterrupted**: Ends the Gameplay Ability.
- From **OnCancelled**: Ends the Gameplay Ability.
- From **then**: Calls `PrintString` → Calls `AttackEnd` → Handles a hit event → Calls `SendGameplayEvents` → Applies a Gameplay Effect.
- From **else**: Calls `AttackEnd` → Handles a hit event → Calls `SendGameplayEvents` → Applies a Gameplay Effect.
- When `OnEndAbility` fires, the observed execution path is: Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.

**Observed gameplay/engine operations:**

- Ends the Gameplay Ability.
- Plays an animation montage and waits for its completion or interruption.
- Calls `DrawDebugSphere`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetActorForwardVector`.
- Calls `Get Actor Location`.
- Calls `AttackEnd`.
- Calls `PrintString`.
- Handles a hit event.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Applies a Gameplay Effect.
- Calls `MakeOutgoingSpec`.
- Calls `GetAbilitySystemComponent`.
- Calls `SendGameplayEvents`.
- Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `GetAttackSection`.
- Calls `MontageJumpToSection`.

## 3. Blueprint Structure

### Implemented Events

- `K2_ActivateAbility` — The main function that defines what an ability does.  -Child classes will want to override this  -This function graph should call CommitAbility  -This function graph should call EndAbility   Latent/async actions are ok in this graph. Note that Commit and EndAbility calling requirements speak to the K2_ActivateAbility graph.  In C++, the call to K2_ActivateAbility() may return without CommitAbility or EndAbility having been called. But it is expected that this  will only occur when latent/async actions are pending. When K2_ActivateAbility logically finishes, then we will expect Commit/End to have been called.
- `K2_OnEndAbility` — Blueprint event, will be called if an ability ends normally or abnormally

### Implemented Functions

- *No implemented Blueprint function graphs reported by the editor API.*

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 4. Gameplay Ability System Configuration

| Setting | Reported value |
| :--- | :--- |
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D6A01FFAE0) {gameplay_tags: ((TagName="Tags.Abilities.Primary"))}>` |
| **Cancel Abilities With Tag** | `None` |
| **Block Abilities With Tag** | `None` |
| **Activation Owned Tags** | `None` |
| **Activation Required Tags** | `None` |
| **Activation Blocked Tags** | `None` |
| **Source Required Tags** | `None` |
| **Source Blocked Tags** | `None` |
| **Target Required Tags** | `None` |
| **Target Blocked Tags** | `None` |
| **Instancing Policy** | `<GameplayAbilityInstancingPolicy.INSTANCED_PER_ACTOR: 1>` |
| **Net Execution Policy** | `<GameplayAbilityNetExecutionPolicy.LOCAL_PREDICTED: 0>` |
| **Net Security Policy** | `<GameplayAbilityNetSecurityPolicy.CLIENT_OR_SERVER: 0>` |
| **Replication Policy** | `<GameplayAbilityReplicationPolicy.REPLICATE_NO: 0>` |

## 5. Graphs and Behaviour

### EventGraph

- **Nodes inspected:** 52
- **Event entry points:** `ActivateAbility`, `OnEndAbility`

**Observed flow:**

- `ActivateAbility` is the Gameplay Ability activation entry point and connects to `Reroute Node`.
- From **then_0**: Applies a Gameplay Effect.
- From **then_1**: Casts an object to a specific class before using class-specific functionality.
- From **CastFailed**: Calls `PrintString`.
- From **then_2**: Plays an animation montage and waits for its completion or interruption.
- From **then**: Calls `MontageJumpToSection`.
- From **OnCompleted**: Ends the Gameplay Ability.
- From **OnInterrupted**: Ends the Gameplay Ability.
- From **OnCancelled**: Ends the Gameplay Ability.
- From **then**: Calls `PrintString` → Calls `AttackEnd` → Handles a hit event → Calls `SendGameplayEvents` → Applies a Gameplay Effect.
- From **else**: Calls `AttackEnd` → Handles a hit event → Calls `SendGameplayEvents` → Applies a Gameplay Effect.
- When `OnEndAbility` fires, the observed execution path is: Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.

**Recognised operations:**

- Ends the Gameplay Ability.
- Plays an animation montage and waits for its completion or interruption.
- Calls `DrawDebugSphere`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetActorForwardVector`.
- Calls `Get Actor Location`.
- Calls `AttackEnd`.
- Calls `PrintString`.
- Handles a hit event.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Applies a Gameplay Effect.
- Calls `MakeOutgoingSpec`.
- Calls `GetAbilitySystemComponent`.
- Calls `SendGameplayEvents`.
- Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `GetAttackSection`.
- Calls `MontageJumpToSection`.

**Blueprint graph comments:**

- Play Attack Montage
- Hit React Debug Sphere
- Primary Attack End
- Apply Block Hit React
- Remove Block HitReact
- Cache Player Character and Attack Section Name

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- [GE_BlockHitReact](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_BlockHitReact.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_BlockHitReact`
- [GE_Player_Damage](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_Player_Damage.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_Player_Damage`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Attack`

### Referencers

- [GA_Aura_PowerUp](GA_Aura_PowerUp.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_PowerUp`
- [BP_PlayerCharacter](../../../../Characters/Blueprints/Characters/BP_PlayerCharacter.md) — `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`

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
