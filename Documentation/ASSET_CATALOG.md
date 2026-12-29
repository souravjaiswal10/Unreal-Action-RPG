# SwordGame Asset Catalog

## Gameplay Ability System

### Gameplay Abilities

Abilities coordinate player and enemy actions. Their graphs typically activate effects, send gameplay events, play montages, or trigger gameplay cues. Names and folder organization identify their intended role; the precise costs, tags, timings, and ability graph behavior are configured in each asset.

#### Shared abilities — `AbilitySystem/Abilities`

- `GA_ActivateAura` — shared aura activation ability, likely coordinating the selected aura effect or cue.
- `GA_Death` — shared death ability for death-related gameplay handling.
- `GA_ListenForHealthChange` — ability asset associated with listening for health attribute updates.

#### Enemy ability support — `AbilitySystem/Abilities/EnemyAbilities`

- `GA_HitReact_Ability` — shared enemy hit-reaction ability base or common hit-reaction logic.
- `GA_SearchForTargets` — enemy target-search behavior. Its native parent periodically finds the closest living player, moves toward that player, and attempts an attack when the target is reached.

#### Enemy attack abilities — `AbilitySystem/Abilities/EnemyAbilities/Attack`

- `GA_Attack_Ability_Melee` — attack ability for the standard melee enemy archetype.
- `GA_Attack_Ability_Mutant` — mutant attack ability.
- `GA_Attack_Ability_Paladin` — paladin attack ability.
- `GA_Attack_Ability_Ranged` — ranged enemy attack ability.
- `GA_Attack_Ability_Vampire` — vampire attack ability.
- `GA_Attack_Ability_Warrok` — Warrok attack ability.

These archetype-specific assets are intended to connect each enemy's attack animation and trace event to the appropriate damage/effect setup.

#### Enemy death abilities — `AbilitySystem/Abilities/EnemyAbilities/Death`

- `GA_Death_Ability_Melee` — death handling and animation setup for the melee enemy.
- `GA_Death_Ability_Mutant` — death handling and animation setup for the mutant enemy.
- `GA_Death_Ability_Paladin` — death handling and animation setup for the paladin enemy.
- `GA_Death_Ability_Ranged` — death handling and animation setup for the ranged enemy.
- `GA_Death_Ability_Vampire` — death handling and animation setup for the vampire enemy.
- `GA_Death_Ability_Warrok` — death handling and animation setup for the Warrok enemy.

#### Enemy hit-reaction abilities — `AbilitySystem/Abilities/EnemyAbilities/HitReact`

- `GA_HitReact_Ability_Melee` — melee enemy hit reaction.
- `GA_HitReact_Ability_Mutant` — mutant enemy hit reaction.
- `GA_HitReact_Ability_Paladin` — paladin enemy hit reaction.
- `GA_HitReact_Ability_Ranged` — ranged enemy hit reaction.
- `GA_HitReact_Ability_Vampire` — vampire enemy hit reaction.
- `GA_HitReact_Ability_Warrok` — Warrok enemy hit reaction.

These variants can select character-specific hit-reaction animations or responses while sharing the native hit-direction and event infrastructure.

#### Player abilities — `AbilitySystem/Abilities/PlayerAbilities`

- `GA_Aura_Heal` — player healing aura ability.
- `GA_Aura_Magic` — player magic aura ability.
- `GA_Aura_PowerUp` — player power-up aura ability.
- `GA_Death_Player` — player death and death-response ability.
- `GA_EndOfPlay` — end-of-play or game-ending ability.
- `GA_Equip_Weapon` — player weapon equip/unequip ability.
- `GA_PlayerImpactCues` — player impact response ability, likely routing incoming impacts to gameplay cues.
- `GA_Primary` — primary weapon attack ability; the native base provides a weapon trace helper and impact-field hook.
- `GA_Secondary` — secondary attack/ability; associated cost, cooldown, damage, montage, and cue assets are cataloged below.
- `GA_TeleportTo` — player teleport ability associated with a teleport destination, cost, cooldown, and cue.
- `GA_Tertiary` — tertiary attack ability. Its native class supports spawning an orbiting axe, applying the tertiary effect, and sending a completion event.

### Gameplay Cues — `AbilitySystem/GameplayCues`

Gameplay Cues provide audiovisual responses to gameplay events and effects. Their exact emitters, durations, and parameters are defined in each cue graph.

- `GCN_Base_Aura` — shared or base aura cue behavior.
- `GCN_Heal_Aura` — visual/audio cue for the healing aura.
- `GCN_Magic_Aura` — visual/audio cue for the magic aura.
- `GCN_PowerUp_Aura` — visual/audio cue for the power-up aura.
- `GCN_TeleportTo` — cue associated with teleport activation or arrival.
- `GCN_WeaponAura` — weapon aura presentation.
- `GC_Attack_Secondary` — cue for the secondary attack.
- `GC_Attack_Tertiary` — cue for the tertiary attack.
- `GC_Attack_Tertiary_Looping` — looping presentation used during the tertiary attack.
- `GC_Burst_Impact` — burst-style impact response.
- `GC_FootSteps` — footstep cue, likely used to trigger step audio or surface response.
- `GC_HitReact` — hit-reaction cue for impact presentation.

### Gameplay Effects — `AbilitySystem/GameplayEffects`

Gameplay Effects apply or modify Ability System attributes and tags. Exact durations, stacking, magnitudes, and modifiers are asset-specific.

#### Shared effects

- `GE_AddHealth` — shared health-restoration effect.
- `GE_AddMana` — shared mana-restoration effect.
- `GE_Death` — shared death-related effect.
- `GE_InitializeAttributes` — initial attribute setup applied during character initialization.
- `GE_ResetAttributes` — resets attributes using the configured effect rules.

#### Enemy damage effects — `AbilitySystem/GameplayEffects/Enemy`

- `GE_Enemy_Damage_Melee` — damage effect for melee enemy attacks.
- `GE_Enemy_Damage_Mutant` — damage effect for mutant attacks.
- `GE_Enemy_Damage_Paladin` — damage effect for paladin attacks.
- `GE_Enemy_Damage_Ranged` — damage effect for ranged attacks.
- `GE_Enemy_Damage_Vampire` — damage effect for vampire attacks.
- `GE_Enemy_Damage_Warrok` — damage effect for Warrok attacks.

#### Player effects — `AbilitySystem/GameplayEffects/Player`

- `GE_AddHealth` — player health-restoration effect.
- `GE_AddMana` — player mana-restoration effect.
- `GE_Aura_Heal` — healing aura effect.
- `GE_Aura_Magic` — magic aura effect.
- `GE_Aura_PowerUp` — power-up aura effect.
- `GE_BlockHitReact` — effect associated with preventing or blocking hit reactions.
- `GE_Cooldown_Effects` — cooldown for the effects/aura ability group.
- `GE_Cooldown_Secondary` — secondary ability cooldown.
- `GE_Cooldown_TeleportTo` — teleport ability cooldown.
- `GE_Cooldown_Tertiary` — tertiary ability cooldown.
- `GE_Cost_Secondary` — resource cost for the secondary ability.
- `GE_Cost_TeleportTo` — resource cost for teleport.
- `GE_Cost_Tertiary` — resource cost for the tertiary ability.
- `GE_Player_Damage` — general damage effect applied to the player.
- `GE_Player_Secondary_damage` — damage effect associated with the player's secondary attack.
- `GE_Player_Tertiary_Damage` — damage effect associated with the player's tertiary attack.
- `GE_TeleportTo` — teleport-related gameplay effect.
- `GE_Tertiary` — effect applied by the tertiary ability, including the effect application path exposed by its native ability class.

#### Player damage curve table — `AbilitySystem/GameplayEffects/Player/CurveTables`

- `CT_PlayerDamage` — curve table intended to provide damage values over a parameter such as level or progression. Check the table's row names and curve keys in the editor for the exact scaling scheme.

## Blueprints and Animation Assets

The original Blueprint guide is expanded here to include every asset in `Blueprints`, including animation sequences, montages, Blend Spaces, and rigs in addition to Blueprint classes.

### Character Blueprints — `Blueprints/Characters`

- `BP_PlayerCharacter` — player character Blueprint based on the native player character. Configures visuals, animation, weapon/montage references, and other instance defaults; the native parent provides camera, weapon state, PlayerState-based Ability System, and respawn behavior.
- `ABP_Mannequin` — general mannequin Animation Blueprint asset.
- `ABP_Mannequin_IK` — mannequin animation setup with IK-oriented support.
- `ABP_Mannequin_MainStates` — mannequin animation state graph for character states and locomotion.

### Player animation sequences — `Blueprints/Characters/Animations`

These animation sequence assets provide character motion that can be assembled into montages or used by Animation Blueprints. Intended uses below follow their names; verify skeleton compatibility and montage section setup in the editor.

- `RTG_Death_From_The_Back` — death animation from a rear impact.
- `RTG_Dying` — dying/death motion.
- `RTG_Falling_Back_Death` — falling-back death motion.
- `RTG_Hurricane_Kick` — hurricane-kick combat animation.
- `RTG_Magic_Heal` — magic-heal motion.
- `RTG_Standing_1H_Magic_Attack_03` — standing one-handed magic attack.
- `RTG_Standing_2H_Magic_Area_Attack_02` — standing two-handed magic area attack.
- `RTG_Standing_2H_Magic_Attack_01` — standing two-handed magic attack.
- `RTG_Standing_Death_Backward_01` — standing backward death motion.
- `RTG_Standing_Disarm_Over_Shoulder` — over-the-shoulder weapon disarm motion.
- `RTG_Standing_Idle` — standing idle motion.
- `RTG_Standing_Melee_Attack_360_High` — high 360-degree melee attack.
- `RTG_Standing_Melee_Attack_Downward` — downward melee attack.
- `RTG_Standing_Melee_Attack_Horizontal` — horizontal melee attack.
- `RTG_Standing_React_Death_Forward` — forward death-reaction motion.
- `RTG_Standing_React_Large_From_Back` — large hit reaction from behind.
- `RTG_Standing_React_Large_From_Front` — large hit reaction from the front.
- `RTG_Standing_React_Large_From_Left` — large hit reaction from the left.
- `RTG_Standing_React_Large_From_Right` — large hit reaction from the right.
- `RTG_Standing_Run_Forward` — forward running locomotion.
- `RTG_Standing_Taunt_Battlecry` — standing taunt/battle cry.
- `RTG_Standing_Torch_Melee_Attack_01` — melee attack motion for a torch stance.
- `RTG_Standing_Walk_Forward` — forward walking locomotion.
- `RTG_Sword_And_Shield_Death` — death motion for a sword-and-shield stance.
- `RTG_Sword_And_Shield_Power_Up` — power-up motion for a sword-and-shield stance.
- `RTG_Unarmed_Equip_Over_Shoulder` — unarmed-to-equipped shoulder draw motion.
- `RTG_Unarmed_Idle` — unarmed idle motion.

### Player animation montages — `Blueprints/Characters/Animations/AnimMontages`

Montages organize one or more animation sections for gameplay-triggered actions. They are named for the action they support; gameplay abilities and character Blueprint defaults determine when they play.

- `AM_Attack` — primary attack montage.
- `AM_Attack_Secondary` — secondary attack montage.
- `AM_Attack_Secondary_02` — alternate/second secondary attack montage.
- `AM_Death` — player death montage.
- `AM_Equip` — weapon equip/unequip montage.
- `AM_Heal` — healing montage.
- `AM_HitReact` — player hit-reaction montage.
- `AM_Magic` — magic ability montage.
- `AM_Magic_Heal_Montage` — magic healing montage.
- `AM_PowerUp` — power-up montage.
- `AM_Tertiary` — tertiary ability montage.

### Enemy Blueprints — `Blueprints/Characters/Enemies`

- `BP_Base_Enemy` — enemy Blueprint foundation. Its native parent supplies a replicated Ability System and attribute set, hit responses, enemy AI helpers, startup abilities, attribute setup, weapon spawning, and optional pickup drops on death.
- `BP_Enemy_Melee` — standard close-range melee archetype.
- `BP_Enemy_Mutant` — mutant archetype.
- `BP_Enemy_Paladin` — paladin archetype.
- `BP_Enemy_ranged` — ranged archetype.
- `BP_Enemy_Vampire` — vampire archetype.
- `BP_Enemy_Warrok` — Warrok archetype.

The archetypes inherit common enemy behavior and provide their own mesh, animation, weapon, montage, timing, and ability defaults. Those values should be checked in the Blueprint defaults.

### Enemy Animation Blueprints — `Blueprints/Characters/Enemies/Animations`

- `ABP_Enemy_Melee` — melee enemy animation graph.
- `ABP_Enemy_Mutant` — mutant enemy animation graph.
- `ABP_Enemy_Paladin` — paladin enemy animation graph.
- `ABP_Enemy_Ranged` — ranged enemy animation graph.
- `ABP_Enemy_Vampire` — vampire enemy animation graph.
- `ABP_Enemy_Warrok` — Warrok enemy animation graph.
- `Launched` — launched-state animation asset used for enemy launch reactions.
- `LaunchLand` — landing animation asset for the launch/knockback sequence.

The native enemy exposes a Blueprint event for attack timeline length; its target-search ability uses the returned duration when scheduling attack attempts.

### Enemy attack montages — `Blueprints/Characters/Enemies/Animations/AnimMontages/Attack`

#### Melee

- `Melee/AM_Attack_Melee` — melee attack montage.
- `Melee/AM_Attack_Melee_02` — alternate melee attack montage.
- `Melee/AM_Attack_Melee_03` — alternate melee attack montage.
- `Melee/AM_Attack_Melee_04` — alternate melee attack montage.
- `Melee/AM_Attack_Melee_05` — alternate melee attack montage.
- `Melee/AM_Attack_Melee_06` — alternate melee attack montage.

#### Mutant

- `Mutant/AM_Attack_Mutant_01` — mutant attack montage.
- `Mutant/AM_Attack_Mutant_02` — alternate mutant attack montage.
- `Mutant/AM_Attack_Mutant_03` — alternate mutant attack montage.

#### Paladin

- `Paladin/AM_Attack_Paladin` — paladin attack montage.
- `Paladin/AM_Attack_Paladin_Combo_02` — paladin combo variation.
- `Paladin/AM_Attack_Paladin_Combo_03` — paladin combo variation.
- `Paladin/AM_RootMotion_1` — paladin root-motion attack/action montage.
- `Paladin/AM_RootMotion_2` — paladin root-motion attack/action variation.
- `Paladin/AM_RootMotion_3` — paladin root-motion attack/action variation.

#### Ranged

- `Ranged/AM_Attack_Ranged` — ranged enemy attack montage.

#### Vampire

- `Vampire/AM_Attack_Vampire_01` — vampire attack montage.
- `Vampire/AM_Attack_Vampire_02` — alternate vampire attack montage.
- `Vampire/AM_Attack_Vampire_03` — alternate vampire attack montage.
- `Vampire/AM_Attack_Vampire_04` — alternate vampire attack montage.

#### Warrok

- `Warrok/AM_Attack_Warrok_01` — Warrok attack montage.
- `Warrok/AM_Attack_Warrok_02` — alternate Warrok attack montage.
- `Warrok/AM_Attack_Warrok_03` — alternate Warrok attack montage.

### Enemy locomotion Blend Spaces — `Blueprints/Characters/Enemies/Animations/AnimMontages/BlendSpaces`

Blend Spaces blend movement animations according to input parameters such as speed and direction. Check each asset's axes and sample points in the editor.

- `BS_1D_Mutant` — one-dimensional mutant locomotion blend.
- `BS_1D_Paladin` — one-dimensional paladin locomotion blend.
- `BS_Mutant` — mutant locomotion blend space.
- `BS_Paladin` — paladin locomotion blend space.
- `BS_Vampire` — vampire locomotion blend space.
- `BS_Warrok` — Warrok locomotion blend space.

### Enemy death montages — `Blueprints/Characters/Enemies/Animations/AnimMontages/Death`

- `AM_Death_Melee` — melee enemy death montage.
- `AM_Death_Mutant` — mutant death montage.
- `AM_Death_Paladin` — paladin death montage.
- `AM_Death_Ranged` — ranged enemy death montage.
- `AM_Death_Vampire` — vampire death montage.
- `AM_Death_Warrok` — Warrok death montage.

### Enemy hit-reaction montages — `Blueprints/Characters/Enemies/Animations/AnimMontages/HitReact`

- `AM_Enemy_Melee` — melee enemy hit-reaction montage.
- `AM_Enemy_Ranged` — ranged enemy hit-reaction montage.
- `AM_HitReact_Mutant` — mutant hit-reaction montage.
- `AM_HitReact_Paladin` — paladin hit-reaction montage.
- `AM_HitReact_Vampire` — vampire hit-reaction montage.
- `AM_HitReact_Warrok` — Warrok hit-reaction montage.

### Character rigs — `Blueprints/Characters/Rigs`

- `CR_Foot_IK` — control rig asset for foot IK or foot-placement adjustments.
- `IK_Manny_Rigs` — IK rig asset for the Manny character skeleton, intended to support retargeting or IK workflows.

### Breakables — `Blueprints/Breakables`

- `BP_Base_Breakable` — shared Chaos breakable actor. Its native parent spawns one random configured treasure on break, disables pawn collision, and schedules the actor for removal.
- `BP_Breakable` — breakable variant with its own presentation/defaults.
- `BP_Breakable_Pot` — pot-style breakable.
- `BP_Breakable_Pot_2` — pot-style breakable variant.
- `BP_Breakable_Pot_3` — pot-style breakable variant.
- `BP_Breakable_Pot_4` — pot-style breakable variant.
- `BP_Breakable_Pot_5` — pot-style breakable variant.

Assign treasure classes in the appropriate parent or child defaults to configure possible drops.

### Items and treasures — `Blueprints/Items`

- `BP_Item` — reusable native item actor with mesh, proximity overlap, optional effect, and hovering motion.
- `PickUps/BP_Base_Treasure` — shared treasure pickup. The native treasure class adds the configured value to the shared total when collected and destroys itself.
- `PickUps/BP_Treasure_Bracelett` — bracelet treasure visual/value variant.
- `PickUps/BP_Treasure_Emerald` — emerald treasure visual/value variant.
- `PickUps/BP_Treasure_Gold` — gold treasure visual/value variant.
- `PickUps/BP_Treasure_Ruby` — ruby treasure visual/value variant.
- `PickUps/BP_Treasure_Sapphire` — sapphire treasure visual/value variant.
- `PickUps/BP_Treasure_SoulStone` — soul-stone treasure visual/value variant.
- `PickUps/BP_Treasure_Statue` — statue treasure visual/value variant.

Variants inherit treasure collection behavior; their mesh, effects, and values are asset defaults.

### Weapons — `Blueprints/Items/Weapons`

- `BP_Weapon` — shared native weapon actor. Supports socket attachment, pickup UI, a melee overlap box, trace points, and a Blueprint impact-field hook.
- `BP_Weapon_1a` — weapon mesh/presentation variant using the shared weapon behavior.
- `BP_Weapon_1d` — weapon mesh/presentation variant using the shared weapon behavior.
- `BP_Weapon_Axe` — axe weapon variant using the shared weapon behavior.
- `Movement/BP_Orbit_Axe` — orbiting axe actor Blueprint. Its native parent replicates server-driven orbital movement and destroys the axe after the configured orbit completes.

### Animation notifies — `Blueprints/Notifies`

The five attack-trace notify states run a sphere sweep from a configured skeletal-mesh socket during their notify window. They send archetype-specific gameplay events to living players with an Ability System; the event carries hit context.

- `AN_Melee_Attack` — standard melee trace event.
- `AN_Mutant_Attack` — mutant trace event.
- `AN_Paladin_Attack` — paladin trace event.
- `AN_Vampire_Attack` — vampire trace event.
- `AN_Warrok_Attack` — Warrok trace event.
- `AN_SendEventToActor` — event-oriented notify intended to send a gameplay event to an actor; target/tag logic is asset-specific.
- `AN_TriggerGameplayCue` — cue-oriented notify intended to trigger a Gameplay Cue during an animation; cue parameters are asset-specific.

Use socket names that exist on the selected skeleton and place each trace notify across the active attack frames.

### Field system — `Blueprints/FieldSystems`

- `BP_FieldSystem` — field-system Blueprint associated with impact-field behavior. The native primary-attack trace calls the weapon's Blueprint `CreateFields` event at the impact location; confirm the event's use of this field asset in the weapon Blueprint.

### Pawn, target, and UI Blueprints — `Blueprints/Pawn`, `Blueprints/TargetPoints`, `Blueprints/UI`

- `Pawn/BP_PlayerPawn` — simple native pawn with capsule root and skeletal mesh; distinct from the gameplay player character Blueprint.
- `TargetPoints/BP_TeleportPoint` — teleport destination marker asset; destination selection is governed by its referencing ability/Blueprint logic.
- `UI/BP_WidgetComponent` — widget component using the native GAS attribute-binding component to connect matching attribute widgets to current/max attribute values.
- `UI/WBP_HealthBar` — health display widget; intended to bind health and maximum health.
- `UI/WBP_ManaBar` — mana display widget; intended to bind mana and maximum mana.
- `UI/WBP_PickUp_Prompt` — weapon pickup prompt shown to a locally controlled player when the weapon has a pickup widget configured.
- `UI/WBP_PlayerStatsWidget` — player statistics presentation widget; exact displayed values are defined by its widget graph.

## Effects, Audio, and Camera Assets

### Camera and soul effects — `FX`

- `BP_Death_CameraShake` — camera shake asset for death or death-impact presentation.
- `BP_Impact_CameraShake` — camera shake asset for impact feedback.
- `M_Soul` — material used to render a soul-related effect or object.
- `NS_Burst` — Niagara burst effect for a short one-shot visual.
- `NS_Soul` — Niagara effect associated with a soul visual.

### Footstep audio — `FX/AudioEffects/MetaSounds`

- `Sfx_FootSteps` — MetaSound asset for footstep audio; surface selection/parameters are configured in its graph and calling cue.

### Shared visual effects — `FX/VisualEffects`

- `M_Overlay_Base` — base material for character/effect overlays.

#### Force field materials — `FX/VisualEffects/EnergyShields/Material`

- `M_ForceField` — parent material for the force-field/shield appearance.
- `MI_ForceField` — material instance configuring the force-field material.

#### Healing visuals — `FX/VisualEffects/Heal`

- `MI_Overlay_Heal` — healing overlay material instance.
- `NS_Heal_Particles` — sustained or active healing particle system.
- `NS_Heal_Particle_Release` — healing particle release/burst system.

#### Magic visuals — `FX/VisualEffects/Magic`

- `MI_Overlay_Magic` — magic overlay material instance.
- `NS_Magic_Particles` — magic particle system.
- `NS_Magic_Particle_Release` — magic particle release/burst system.

#### Power-up visuals — `FX/VisualEffects/PowerUp`

- `MI_Overlay_PowerUp` — power-up overlay material instance.
- `NS_PowerUp` — active power-up particle system.
- `NS_PowerUpRelease` — power-up release/burst particle system.

#### Shield overlay — `FX/VisualEffects/Shield`

- `M_Overlay_Shield` — shield overlay material.

#### Vertical beam visuals — `FX/VisualEffects/VerticalBeam`

- `M_Fresnel` — Fresnel-based material used by the vertical beam effect.
- `MI_Fresnel` — configured Fresnel material instance.
- `M_Voronoi` — Voronoi-pattern material used by the beam effect.
- `MI_Voronoi` — configured Voronoi material instance.
- `NS_VerticalBeam` — Niagara vertical beam effect.
- `T_Voronoi01` — texture input for the Voronoi beam material.

## Game Objects

### Gameplay object Blueprints — `GameObjects`

- `BP_Health_PickUp` — health pickup Blueprint based on the native pickup actor; exact health amount/effect is configured in the asset.
- `BP_Mana_PickUp` — mana pickup Blueprint; exact mana amount/effect is configured in the asset.
- `BP_Projectile` — projectile Blueprint based on the native projectile actor. The parent applies its configured damage effect to a living player on authoritative overlap and calls the impact-effects Blueprint hook.
- `Capsule_AC024037` — capsule mesh asset, likely used as collision/visual geometry; confirm its component usage in the referencing Blueprint.

#### Projectile meshes and material — `GameObjects/Mesh`

- `SM_Projectile` — static mesh for projectile presentation.
- `SM_Projectile_01` — alternate projectile static mesh.
- `Material/M_Projectile` — projectile surface material.

#### Destructible meshes — `GameObjects/Mesh/Destructibles`

These Chaos Geometry Collection assets provide destructible pottery geometry used by breakable actors.

- `GC_SM_ClayPot_01` — destructible clay pot geometry.
- `GC_SM_ClayPot_02` — alternate destructible clay pot geometry.
- `GC_SM_Urn_01a` — destructible urn geometry.
- `GC_SM_Urn_04a` — alternate destructible urn geometry.
- `GC_SM_WaterPot_01a` — destructible water pot geometry.

### Pickup Blueprints — `GameObjects/PickUps`

- `BP_Base_PickUps` — shared pickup Blueprint based on the native pickup actor.
- `BP_EndGame_PickUp` — pickup associated with ending or completing the game objective.
- `BP_Health_PickUp` — health-restoration pickup variant.
- `BP_Mana_PickUp` — mana-restoration pickup variant.
- `BP_PowerUp_PickUp` — power-up pickup variant.
- `BP_Teleport_PickUp` — teleport-related pickup variant.

Check each child Blueprint for its applied effect, value, interaction trigger, and any completion logic; those settings are asset-specific.

## Input Assets — `Inputs`

Enhanced Input Mapping Contexts connect input actions to player controls. The native custom player controller loads configured mapping contexts and binds its expected action properties; verify the mapping context's actual key assignments and that the corresponding action assets are assigned in the controller Blueprint.

### Mapping contexts

- `IMC_Abilities` — mapping context for ability and interaction inputs.
- `IMC_Movement` — mapping context for movement, look, and jump inputs.

### Ability actions — `InputAbilities`

- `IA_Abilities_Aura` — aura activation input.
- `IA_Abilities_LevelUp` — level-up input action.
- `IA_Abilities_Primary` — primary attack input.
- `IA_Abilities_Secondary` — secondary ability input.
- `IA_Abilities_TeleportTo` — teleport ability input.
- `IA_Abilities_Tertiary` — tertiary ability input.

### Movement/equipment actions — `InputActions`

- `IA_Equip_Weapon` — equip/unequip interaction input.
- `IA_Jump_Player` — player jump input.
- `IA_Look_Player` — camera look input.
- `IA_Move_Player` — player movement input.

## Player and Game Mode Blueprints

### Player controllers and state — `Player`

- `BP_CustomPlayerController` — Blueprint based on the native custom player controller. Connects Enhanced Input actions to movement, equipment, and gameplay ability tags; also implements a client quit-session RPC.
- `BP_EnemyController` — enemy AI controller Blueprint. Assign/use it to possess enemy characters and provide their AI controller setup; graph-specific perception/behavior should be verified in the asset.
- `BP_PlayerState` — player state Blueprint based on the native GAS player state. Owns the player's replicated Ability System, attributes, and soul count.

### Game modes — `GameMode`

- `BP_GameMode` — game-mode Blueprint asset; its specific map/default configuration should be verified in the editor.
- `BP_Game_Mode` — game-mode Blueprint configured as the project default in `Config/DefaultEngine.ini`. Its native game mode ends the match, asks remote clients to quit, and then closes the host or dedicated server after a short delay.

### Landscape paint layer infos — `Fab/Landscapes/Materials/LayerInfo`

Layer Info assets associate painted landscape layers with material layers and may contain paint/weight-blend settings.

- `CanyonRockyGround_LayerInfo` — layer configuration for canyon rocky ground.
- `DesertMudRocky_LayerInfo` — layer configuration for muddy/rocky desert ground.
- `DesertSand1_LayerInfo` — layer configuration for desert sand variant 1.
- `DesertSand2_LayerInfo` — layer configuration for desert sand variant 2.
- `RippledSand_LayerInfo` — layer configuration for rippled sand.
- `RockyGround_LayerInfo` — layer configuration for rocky ground.
- `RockySand_LayerInfo` — layer configuration for rocky sand.

## Altered Meshes — `AlteredMesh`

These static meshes provide project-specific or modified geometry, including sword variants intended for weapon Blueprint presentation.

- `SM_Cylinder` — cylinder static mesh, likely a simple reusable prop or effect mesh.
- `SM_Small_Cylinder` — smaller cylinder mesh variant.
- `Weapons/Swords/SM_Sword1a_alt` — altered sword 1a mesh.
- `Weapons/Swords/SM_Sword1b_alt` — altered sword 1b mesh.
- `Weapons/Swords/SM_Sword1d_alt` — altered sword 1d mesh.
- `Weapons/Swords/SM_Sword1e_alt` — altered sword 1e mesh.
- `Weapons/Swords/SM_Sword1f_alt` — altered sword 1f mesh.
- `Weapons/Swords/SM_Sword1g_alt` — altered sword 1g mesh.
- `Weapons/Swords/SM_Sword1h_alt` — altered sword 1h mesh.
- `Weapons/Swords/SM_Sword1k_alt` — altered sword 1k mesh.

## Coverage

The catalog enumerates all 318 `.uasset` files beneath `Content/SwordGame`. Native class descriptions reflect the project C++ code; asset-only details inferred from names are intentionally presented as intended roles rather than verified graph behavior.
