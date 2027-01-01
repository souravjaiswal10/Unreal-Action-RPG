"""Unreal Engine 5.8 portfolio documentation generator.

Run this script inside the Unreal Editor Python environment.

What it generates
-----------------
Documentation/Generated/
    README.md                     Index and navigation
    Blueprints/<category>/*.md    Human-readable Blueprint/ability reports
    NativeCpp/ClassIndex.md       Best-effort reflected C++ class inventory
    Reports/GenerationReport.md   Counts, warnings and limitations
    Diagnostics/                 Optional low-level node/pin reports

Design principles
-----------------
* The default output is written inside the project's Git-tracked Documentation folder.
* Main Markdown pages describe roles, inheritance, graph behaviour and dependencies.
* Raw node/pin dumps are disabled by default and can be enabled for debugging only.
* Graph summaries are deliberately conservative: they describe observable structure,
  not guessed gameplay intent. Assets needing human interpretation are flagged.
* Native C++ scanning is an inventory aid, not a full C++ parser.

Tested by static syntax validation only in this delivery environment. Run it in the
specific UE 5.8 editor and review the generated report before committing it.
"""

import os
import re
import shutil
import traceback
import unreal

# -----------------------------------------------------------------------------
# Configuration
# -----------------------------------------------------------------------------

# Only document Blueprint assets owned by this project folder. Assets in /Game/Characters,
# /Game/ParagonBoris, /Game/Mixamo, etc. are outside this scope and will not be documented.
TARGET_FOLDER = "/Game/SwordGame"
ASSET_NAME_FILTER = ""  # Set to an exact name for a one-asset test; blank scans the full SwordGame folder.
OUTPUT_DIR = os.path.join(unreal.Paths.project_dir(), "Documentation", "Generated")

# Optional exclusions for imported/third-party folders that have been copied INSIDE
# /Game/SwordGame. Package paths must be Unreal long package paths, not filesystem paths.
# Example: ["/Game/SwordGame/ThirdParty", "/Game/SwordGame/Imported"]
EXCLUDED_PACKAGE_PATH_PREFIXES = []

# On a full scan, clear generated Blueprint pages first so pages from an earlier /Game-wide
# scan do not remain in the output. This only clears the script-owned Generated/Blueprints
# and Generated/Diagnostics folders. A filtered one-asset run does not clear them.
CLEAN_GENERATED_BLUEPRINT_OUTPUT_ON_FULL_SCAN = True

INCLUDE_RAW_NODE_DIAGNOSTICS = False  # Keep detailed pin dumps out of portfolio pages.
GENERATE_NATIVE_CPP_INDEX = True
INCLUDE_EMPTY_BLUEPRINT_PAGES = True
MAX_SEMANTIC_ACTIONS_PER_GRAPH = 18
MAX_DEPENDENCIES_PER_PAGE = 80

GAS_PROPERTIES = [
    "ability_tags",
    "cancel_abilities_with_tag",
    "block_abilities_with_tag",
    "activation_owned_tags",
    "activation_required_tags",
    "activation_blocked_tags",
    "source_required_tags",
    "source_blocked_tags",
    "target_required_tags",
    "target_blocked_tags",
    "cost_gameplay_effect_class",
    "cooldown_gameplay_effect_class",
    "instancing_policy",
    "net_execution_policy",
    "net_security_policy",
    "replication_policy",
    "b_retrace_instanced_abilities",
    "b_server_respects_remote_ability_cancellation",
]

SKIP_MRO_NAMES = {"ObjectBase", "StructBase", "_WrapperBase", "object"}

# These are phrased as observed operations, not claims about full game design.
NODE_SEMANTICS = [
    (("callparentfunction", "parent:"), "delegates execution to the inherited parent implementation"),
    (("applygameplayeffecttoowner", "apply gameplay effect to owner"), "applies a Gameplay Effect to the ability owner"),
    (("applygameplayeffecttotarget", "apply gameplay effect to target"), "applies a Gameplay Effect to a target"),
    (("applygameplayeffect", "apply gameplay effect"), "applies a Gameplay Effect"),
    (("commitability", "commit ability"), "commits the ability (including configured cost/cooldown handling)"),
    (("endability", "end ability"), "ends the Gameplay Ability"),
    (("cancelability", "cancel ability"), "cancels the Gameplay Ability"),
    (("playmontageandwait", "play montage and wait"), "plays an animation montage and waits for its completion or interruption"),
    (("play montage", "montage play"), "plays an animation montage"),
    (("wait gameplay event", "wait gameplay event"), "waits for a Gameplay Event"),
    (("send gameplay event", "send gameplay event"), "sends a Gameplay Event"),
    (("wait delay", "k2node_delay", "delay"), "waits for a delay before continuing execution"),
    (("spawn system attached", "spawn niagara attached"), "spawns a Niagara system attached to a component"),
    (("spawn system at location", "spawn niagara at location"), "spawns a Niagara system at a world location"),
    (("activate system", "activate niagara"), "activates a Niagara system or component"),
    (("spawn emitter", "particle system"), "spawns a particle effect"),
    (("play sound", "spawn sound"), "plays a sound effect"),
    (("apply radial damage",), "applies radial damage"),
    (("apply point damage",), "applies point damage"),
    (("apply damage",), "applies damage to an actor"),
    (("sphere trace", "line trace", "box trace", "capsule trace"), "performs a collision trace for hit detection"),
    (("begin overlap", "end overlap", "component overlap", "actor overlap"), "handles an overlap/collision event"),
    (("hit", "on component hit"), "handles a hit event"),
    (("set timer", "k2node_settimer"), "starts a timer"),
    (("spawn actor",), "spawns an Actor"),
    (("destroy actor",), "destroys an Actor"),
    (("set actor location", "teleport"), "changes the Actor's location or performs a teleport operation"),
    (("get ability system component",), "retrieves an Ability System Component"),
    (("branch", "k2node_ifthenelse"), "branches execution based on a condition"),
    (("switch on", "k2node_switch"), "routes execution through a switch condition"),
    (("cast to", "k2node_dynamiccast"), "casts an object to a specific class before using class-specific functionality"),
    (("add loose gameplay tag", "add gameplay tag"), "adds a Gameplay Tag"),
    (("remove loose gameplay tag", "remove gameplay tag"), "removes a Gameplay Tag"),
    (("get data",), "reads data used by the graph"),
]

EVENT_DESCRIPTIONS = [
    (("activateability",), "Gameplay Ability activation entry point"),
    (("onendability",), "Gameplay Ability termination entry point"),
    (("beginplay",), "Actor initialization entry point"),
    (("endplay",), "Actor shutdown/teardown entry point"),
    (("tick",), "per-frame update entry point"),
    (("componentbeginoverlap", "actorbeginoverlap", "begin overlap"), "overlap event entry point"),
    (("componentendoverlap", "actorendoverlap", "end overlap"), "overlap-end event entry point"),
    (("input",), "input event entry point"),
    (("animnotify",), "animation notification entry point"),
]


# -----------------------------------------------------------------------------
# General helpers
# -----------------------------------------------------------------------------

def log(message):
    unreal.log("[PortfolioDocs] " + str(message))


def warn(message):
    unreal.log_warning("[PortfolioDocs] " + str(message))


def safe_call(label, fn, default=None):
    try:
        return fn()
    except Exception as exc:
        warn("{}: {}".format(label, exc))
        return default


def safe_get_prop(obj, prop_name, default=None):
    if obj is None:
        return default
    try:
        value = obj.get_editor_property(prop_name)
        return default if value is None else value
    except Exception:
        return default


def obj_name(obj, fallback="Unknown"):
    if obj is None:
        return fallback
    return safe_call("get_name", lambda: obj.get_name(), fallback) or fallback


def obj_class_name(obj, fallback="Unknown"):
    if obj is None:
        return fallback
    cls = safe_call("get_class", lambda: obj.get_class(), None)
    return obj_name(cls, fallback)


def md_escape(value):
    text = str(value).replace("|", "\\|").replace("\r", " ").replace("\n", " ")
    return text.strip()


def code(value):
    return "`{}`".format(md_escape(value))


def clean_enum(value):
    text = str(value).strip()
    # UE enum string forms commonly look like EnumType.VALUE or <EnumType.VALUE: 1>.
    text = text.strip("<>")
    if "." in text:
        text = text.split(".")[-1]
    if "::" in text:
        text = text.split("::")[-1]
    if ":" in text:
        text = text.split(":", 1)[0]
    return text.strip(" >")


def safe_relpath(target, start):
    return os.path.relpath(target, start).replace("\\", "/")


def ensure_dir(path):
    os.makedirs(path, exist_ok=True)


def sanitize_filename(value):
    return re.sub(r"[^A-Za-z0-9_.-]+", "_", str(value)).strip("._") or "Asset"


def format_property_value(value):
    if value is None:
        return ""
    if hasattr(value, "gameplay_tags"):
        try:
            tags = [str(tag.tag_name) for tag in value.gameplay_tags]
            return ", ".join(tags) if tags else "None"
        except Exception:
            pass
    if isinstance(value, (list, tuple, set)):
        values = [format_property_value(item) for item in value]
        return ", ".join(item for item in values if item)
    if hasattr(value, "get_name"):
        return obj_name(value)
    return str(value)


def is_true_like(value):
    return str(value).lower() in ("true", "1", "yes")


# -----------------------------------------------------------------------------
# Blueprint classification and relationships
# -----------------------------------------------------------------------------

def is_gameplay_ability(generated_class):
    if not generated_class:
        return False
    try:
        if hasattr(unreal, "GameplayAbility"):
            return bool(unreal.MathLibrary.class_is_child_of(generated_class, unreal.GameplayAbility))
    except Exception:
        pass
    try:
        py_type = unreal.get_type_from_class(generated_class)
        return bool(py_type and any("GameplayAbility" in cls.__name__ for cls in py_type.__mro__))
    except Exception:
        return False


def get_parent_class(blueprint):
    return safe_call("get_blueprint_parent_class", lambda: blueprint.get_blueprint_parent_class(), None)


def get_parent_blueprint(parent_class):
    if not parent_class:
        return None
    result = safe_call(
        "get_blueprint_for_class",
        lambda: unreal.BlueprintEditorLibrary.get_blueprint_for_class(parent_class),
        None,
    )
    if isinstance(result, tuple):
        return result[0] if result else None
    return result


def get_parent_details(blueprint):
    parent_class = get_parent_class(blueprint)
    parent_name = obj_name(parent_class, "None")
    parent_bp = get_parent_blueprint(parent_class)
    parent_bp_path = ""
    if parent_bp:
        parent_bp_path = safe_call("parent blueprint path", lambda: parent_bp.get_path_name(), "")
    return parent_name, parent_bp_path


def classify_blueprint(package_path, asset_name, is_ga):
    lower = package_path.lower()
    name_lower = asset_name.lower()
    if is_ga or "/abilities/" in lower or "gameplayability" in name_lower:
        return "Abilities"
    if "/gameplayeffects/" in lower or name_lower.startswith("ge_"):
        return "Effects"
    if "/characters/" in lower or "character" in name_lower or "enemy" in name_lower or "player" in name_lower:
        return "Characters"
    if "/combat/" in lower or "/weapons/" in lower or "weapon" in name_lower or "sword" in name_lower:
        return "Combat"
    if "/animation/" in lower or name_lower.startswith(("abp_", "an_", "am_", "bs_")):
        return "Animation"
    if "/ui/" in lower or "/widget" in lower or name_lower.startswith("w_"):
        return "UI"
    if "/vfx/" in lower or "/niagara/" in lower or "effect" in name_lower or "aura" in name_lower:
        return "VFX"
    return "Blueprints"


def normalize_package_root(path):
    return str(path or "").rstrip("/")


def is_within_package_root(package_path, root=None):
    """Return True only for the exact root package path or its descendants."""
    root = normalize_package_root(root or TARGET_FOLDER)
    package_path = str(package_path or "")
    return bool(root and (package_path == root or package_path.startswith(root + "/")))


def is_excluded_package_path(package_path):
    package_path = str(package_path or "")
    for prefix in EXCLUDED_PACKAGE_PATH_PREFIXES:
        prefix = normalize_package_root(prefix)
        if prefix and (package_path == prefix or package_path.startswith(prefix + "/")):
            return True
    return False


def get_asset_relationships(asset_registry, package_path, dep_options):
    """Return only dependencies/referencers owned by TARGET_FOLDER.

    External assets can still be referenced by a Blueprint at runtime, but their package
    paths are deliberately omitted from this project documentation inventory.
    """
    deps = safe_call("get_dependencies", lambda: asset_registry.get_dependencies(package_path, dep_options), []) or []
    refs = safe_call("get_referencers", lambda: asset_registry.get_referencers(package_path, dep_options), []) or []
    in_scope_deps = {
        str(item) for item in deps
        if is_within_package_root(str(item)) and not is_excluded_package_path(str(item))
    }
    in_scope_refs = {
        str(item) for item in refs
        if is_within_package_root(str(item)) and not is_excluded_package_path(str(item))
    }
    return sorted(in_scope_deps), sorted(in_scope_refs)


# -----------------------------------------------------------------------------
# Blueprint variables, functions, events and components
# -----------------------------------------------------------------------------

def get_blueprint_variables(blueprint, generated_class):
    rows = []
    cdo = safe_call("get_default_object", lambda: unreal.get_default_object(generated_class), None) if generated_class else None
    descriptors = safe_get_prop(blueprint, "new_variables", []) or []
    for descriptor in descriptors:
        try:
            name = str(descriptor.var_name)
            var_type = str(descriptor.var_type.pin_category)
            subcategory = safe_get_prop(descriptor.var_type, "pin_sub_category", "")
            if subcategory:
                var_type += ":" + str(subcategory)
            category = safe_call(
                "get variable category",
                lambda n=name: unreal.BlueprintEditorLibrary.get_blueprint_variable_category(blueprint, n),
                "",
            )
            replication = safe_call(
                "get variable replication",
                lambda n=name: unreal.BlueprintEditorLibrary.get_blueprint_variable_replication(blueprint, n),
                None,
            )
            replication_text = clean_enum(replication) if replication is not None else "Not reported"
            default_value = safe_get_prop(cdo, name, None)
            default_text = format_property_value(default_value) if default_value is not None else "Not exposed"
            rows.append({
                "name": name,
                "type": var_type,
                "category": str(category) if category else "",
                "replication": replication_text,
                "default": default_text,
            })
        except Exception as exc:
            warn("Variable metadata skipped: {}".format(exc))
    return rows


def get_implemented_members(blueprint, method_name):
    method = getattr(unreal.BlueprintEditorLibrary, method_name, None)
    if not method:
        return []
    items = safe_call(method_name, lambda: method(blueprint), []) or []
    rows = []
    for item in items:
        try:
            implemented = bool(safe_get_prop(item, "is_implemented", False))
            if not implemented:
                continue
            name = str(safe_get_prop(item, "name", obj_name(item)))
            description = safe_get_prop(item, "description", "")
            description = str(description) if description else ""
            rows.append((name, description))
        except Exception:
            continue
    return sorted(set(rows), key=lambda row: row[0].lower())


def get_event_dispatchers(blueprint):
    result = safe_call(
        "list_event_dispatchers",
        lambda: unreal.BlueprintEditorLibrary.list_event_dispatchers(blueprint),
        [],
    ) or []
    return sorted(set(str(item) for item in result))


def get_scs_components(blueprint):
    """Return Blueprint-added SCS components; inherited/native components are not exhaustive here."""
    scs = safe_get_prop(blueprint, "simple_construction_script", None)
    if not scs:
        return []
    nodes = safe_call("SCS get_all_nodes", lambda: scs.get_all_nodes(), []) or []
    rows = []
    for node in nodes:
        template = safe_get_prop(node, "component_template", None)
        variable_name = safe_get_prop(node, "variable_name", obj_name(node))
        comp_class = obj_class_name(template, "UnknownComponent") if template else "UnknownComponent"
        rows.append((str(variable_name), comp_class))
    return sorted(set(rows), key=lambda row: row[0].lower())


# -----------------------------------------------------------------------------
# Graph inspection and human-readable interpretation
# -----------------------------------------------------------------------------

def get_node_title(node):
    title = safe_call(
        "get_node_title",
        lambda: unreal.BlueprintEditorLibrary.get_node_title(node),
        "",
    )
    if title:
        return str(title).strip()
    return obj_name(node, "Unnamed node")


def get_node_class(node):
    return obj_class_name(node, "UnknownNode")


def is_comment_node(node):
    return "comment" in get_node_class(node).lower()


def semantic_for_node(node):
    title = get_node_title(node)
    cls = get_node_class(node)
    haystack = (title + " " + cls).lower().replace("_", " ")
    compact = haystack.replace(" ", "")

    if "k2node_callparentfunction" in compact or title.lower().startswith("parent:"):
        method = title.split(":", 1)[1].strip() if ":" in title else "parent function"
        return "Calls the inherited parent implementation of `{}`.".format(method)

    for patterns, description in NODE_SEMANTICS:
        if any(pattern.replace("_", " ").lower() in haystack or pattern.replace("_", "").lower() in compact for pattern in patterns):
            # Prefer a specific label for common branch/cast nodes.
            return description[0].upper() + description[1:] + "."

    # Use native node class names only for broad, understandable categories.
    if "k2node_event" in compact:
        event_name = title.replace("Event ", "").strip()
        return "Defines the `{}` event entry point.".format(event_name)
    if "k2node_custom_event" in compact:
        return "Defines a custom event entry point named `{}`.".format(title)
    if "k2node_functionentry" in compact:
        return "Defines the entry point for the `{}` function graph.".format(title)
    if "k2node_callfunction" in compact or "k2node_callfunction" in cls.lower():
        return "Calls `{}`.".format(title)
    if "k2node_variableget" in compact or "k2node_variableset" in compact:
        return None  # Individual variable reads/writes add noise to portfolio prose.
    if "k2node_knot" in compact or "reroute" in compact:
        return None
    return None


def get_pin_lib_connections(node):
    """Return output-pin connections as (out pin label, target node, target input pin label, pin type)."""
    results = []
    pin_lib = getattr(unreal, "BlueprintGraphPinLibrary", None)
    if not pin_lib or not hasattr(node, "list_all_pins"):
        return results
    pins = safe_call("list_all_pins", lambda: node.list_all_pins(), []) or []
    for pin in pins:
        direction = str(safe_call("get_pin_direction", lambda p=pin: pin_lib.get_pin_direction(p), "")).lower()
        if "output" not in direction and "egpd_output" not in direction:
            continue
        pin_type = str(safe_call("get_pin_type_display_string", lambda p=pin: pin_lib.get_pin_type_display_string(p), "")).lower()
        pin_name = str(safe_call("get_pin_name", lambda p=pin: pin_lib.get_pin_name(p), ""))
        is_exec = "exec" in pin_type or pin_name.lower() in ("then", "execute", "completed", "success", "failure", "else")
        if not is_exec:
            continue
        linked = safe_call("list_connected_pins", lambda p=pin: pin_lib.list_connected_pins(p), []) or []
        for other_pin in linked:
            target = safe_call("get_owning_node", lambda p=other_pin: pin_lib.get_owning_node(p), None)
            if target is None:
                continue
            target_pin_name = str(safe_call("target pin name", lambda p=other_pin: pin_lib.get_pin_name(p), ""))
            results.append((pin_name, target, target_pin_name, pin_type))
    return results


def get_data_forwarding(source_node, target_node):
    """Describe event output parameters visibly wired into a parent/function call."""
    pin_lib = getattr(unreal, "BlueprintGraphPinLibrary", None)
    if not pin_lib or not hasattr(target_node, "list_all_pins"):
        return []
    source_name = obj_name(source_node)
    forwarded = []
    try:
        target_pins = target_node.list_all_pins() or []
    except Exception:
        return []
    for target_pin in target_pins:
        direction = str(safe_call("target pin direction", lambda p=target_pin: pin_lib.get_pin_direction(p), "")).lower()
        if "input" not in direction and "egpd_input" not in direction:
            continue
        target_pin_name = str(safe_call("target pin name", lambda p=target_pin: pin_lib.get_pin_name(p), ""))
        connected = safe_call("target data links", lambda p=target_pin: pin_lib.list_connected_pins(p), []) or []
        for source_pin in connected:
            owner = safe_call("source data owner", lambda p=source_pin: pin_lib.get_owning_node(p), None)
            if owner is None or obj_name(owner) != source_name:
                continue
            source_pin_name = str(safe_call("source data pin name", lambda p=source_pin: pin_lib.get_pin_name(p), ""))
            if source_pin_name and target_pin_name:
                forwarded.append((source_pin_name, target_pin_name))
    return forwarded


def summarize_event_title(title):
    clean = title.replace("Event ", "").strip()
    lower = clean.lower()
    for patterns, description in EVENT_DESCRIPTIONS:
        if any(pattern in lower for pattern in patterns):
            return description
    if clean:
        return "event entry point (`{}`)".format(clean)
    return "event entry point"


def graph_comment_text(graph_editor):
    comments = []
    comment_nodes = safe_call("list_comment_nodes", lambda: graph_editor.list_comment_nodes(), []) or []
    for comment in comment_nodes:
        text = safe_call(
            "get_comment_text",
            lambda c=comment: unreal.BlueprintEditorLibrary.get_comment_text(c),
            "",
        )
        if text and str(text).strip():
            comments.append(str(text).strip())
    return comments


def walk_execution_flow(start_node, edges, visited=None, depth=0, max_depth=16):
    """Summarise an exec-connected path as readable operations, not pin metadata."""
    if visited is None:
        visited = set()
    if start_node is None or depth >= max_depth:
        return [], []

    key = obj_name(start_node)
    if key in visited:
        return [], []
    visited = set(visited)
    visited.add(key)

    node_class = get_node_class(start_node).lower()
    node_title = get_node_title(start_node)
    action = semantic_for_node(start_node)
    actions = [action.rstrip(".")] if action else []
    branches = []
    outgoing = edges.get(key, [])

    is_branch = "k2node_ifthenelse" in node_class or "branch" in node_title.lower()
    if is_branch and len(outgoing) > 1:
        for output_pin, target, target_pin, pin_type in outgoing:
            child_actions, child_branches = walk_execution_flow(
                target, edges, visited, depth + 1, max_depth
            )
            label = str(output_pin or "Branch")
            if label.lower() in ("then", "true"):
                label = "True"
            elif label.lower() in ("else", "false"):
                label = "False"
            if child_actions:
                branches.append("On the **{}** path: {}.".format(label, " → ".join(child_actions)))
            else:
                branches.append("On the **{}** path, execution continues to `{}`.".format(label, get_node_title(target)))
            branches.extend(child_branches)
        return actions, branches

    if len(outgoing) == 1:
        _, target, _, _ = outgoing[0]
        child_actions, child_branches = walk_execution_flow(
            target, edges, visited, depth + 1, max_depth
        )
        actions.extend(child_actions)
        branches.extend(child_branches)
    elif len(outgoing) > 1:
        # Multiple exec outputs are meaningful even when the node is not a Branch node.
        for output_pin, target, _, _ in outgoing:
            child_actions, child_branches = walk_execution_flow(
                target, edges, visited, depth + 1, max_depth
            )
            label = str(output_pin or "Output")
            if child_actions:
                branches.append("From **{}**: {}.".format(label, " → ".join(child_actions)))
            branches.extend(child_branches)

    # Deduplicate repeated descriptions while retaining their order.
    unique_actions = []
    seen_actions = set()
    for item in actions:
        if item.lower() not in seen_actions:
            seen_actions.add(item.lower())
            unique_actions.append(item)
    return unique_actions, branches


def analyze_graph(graph):
    graph_name = obj_name(graph, "UnnamedGraph")
    graph_editor = safe_call(
        "get_graph_editor",
        lambda: unreal.BlueprintGraphEditor.get_graph_editor(graph),
        None,
    )
    if not graph_editor:
        return {
            "name": graph_name,
            "nodes": [],
            "summaries": [],
            "events": [],
            "comments": [],
            "warning": "Graph editor API did not return an editor for this graph.",
            "raw": [],
        }

    nodes = safe_call("list_all_nodes", lambda: graph_editor.list_all_nodes(), []) or []
    nodes = [node for node in nodes if not is_comment_node(node)]
    edges = {}
    for node in nodes:
        edges[obj_name(node)] = get_pin_lib_connections(node)

    event_nodes = []
    for node in nodes:
        cls = get_node_class(node).lower()
        if "k2node_event" in cls or "k2node_custom_event" in cls:
            event_nodes.append(node)

    summaries = []
    seen_summary = set()
    for event_node in event_nodes:
        event_title = get_node_title(event_node)
        event_name = event_title.replace("Event ", "").strip()
        event_desc = summarize_event_title(event_title)
        outgoing = edges.get(obj_name(event_node), [])
        unique_targets = []
        for edge in outgoing:
            if edge[1] not in unique_targets:
                unique_targets.append(edge[1])

        if not unique_targets:
            sentence = "The `{}` event is the {}. No outgoing execution connection was detected by the exporter.".format(
                event_name, event_desc
            )
            if sentence not in seen_summary:
                summaries.append(sentence)
                seen_summary.add(sentence)
            continue

        for target in unique_targets:
            target_cls = get_node_class(target).lower()
            target_title = get_node_title(target)
            if "callparentfunction" in target_cls or target_title.lower().startswith("parent:"):
                method = target_title.split(":", 1)[1].strip() if ":" in target_title else "parent function"
                sentence = "When `{}` fires, execution is forwarded to the inherited `{}` implementation.".format(
                    event_name, method
                )
                forwarded = get_data_forwarding(event_node, target)
                if forwarded:
                    param_pairs = []
                    for source_pin, target_pin in forwarded:
                        if source_pin.lower() == target_pin.lower():
                            param_pairs.append("`{}`".format(source_pin))
                        else:
                            param_pairs.append("`{}` into `{}`".format(source_pin, target_pin))
                    sentence += " The event parameter {} is also passed to the parent call.".format(
                        ", ".join(param_pairs)
                    )
                if sentence not in seen_summary:
                    summaries.append(sentence)
                    seen_summary.add(sentence)
            else:
                flow_actions, flow_branches = walk_execution_flow(target, edges)
                if flow_actions:
                    sentence = "When `{}` fires, the observed execution path is: {}.".format(
                        event_name, " → ".join(flow_actions)
                    )
                else:
                    sentence = "`{}` is the {} and connects to `{}`.".format(
                        event_name, event_desc, target_title
                    )
                if sentence not in seen_summary:
                    summaries.append(sentence)
                    seen_summary.add(sentence)
                for branch in flow_branches:
                    if branch not in seen_summary:
                        summaries.append(branch)
                        seen_summary.add(branch)

    # Summarise distinct, meaningful operations without exposing every node/pin.
    action_lines = []
    action_seen = set()
    for node in nodes:
        cls = get_node_class(node).lower()
        if "k2node_event" in cls or "k2node_custom_event" in cls:
            continue
        description = semantic_for_node(node)
        if not description:
            continue
        key = description.lower()
        if key not in action_seen:
            action_lines.append(description)
            action_seen.add(key)
        if len(action_lines) >= MAX_SEMANTIC_ACTIONS_PER_GRAPH:
            break

    if not event_nodes:
        for node in nodes:
            cls = get_node_class(node).lower()
            if "k2node_functionentry" in cls:
                title = get_node_title(node)
                flow_actions, flow_branches = walk_execution_flow(node, edges)
                if flow_actions:
                    summaries.append("The `{}` function graph contains this observed execution flow: {}.".format(
                        title, " → ".join(flow_actions)
                    ))
                else:
                    summaries.append("The `{}` function graph has an explicit function entry point.".format(title))
                summaries.extend(flow_branches)
                break

    comments = graph_comment_text(graph_editor)
    return {
        "name": graph_name,
        "nodes": nodes,
        "summaries": summaries,
        "actions": action_lines,
        "events": [get_node_title(node) for node in event_nodes],
        "comments": comments,
        "warning": "",
        "edges": edges,
    }


# -----------------------------------------------------------------------------
# Markdown page generation
# -----------------------------------------------------------------------------

def relative_asset_link(current_file, asset_file):
    rel = safe_relpath(asset_file, os.path.dirname(current_file))
    return rel


def format_asset_links(paths, current_file, package_to_file, limit=MAX_DEPENDENCIES_PER_PAGE):
    lines = []
    for package_path in paths[:limit]:
        short = package_path.split("/")[-1]
        target = package_to_file.get(package_path)
        if target:
            link = relative_asset_link(current_file, target)
            lines.append("- [{}]({}) — {}".format(short, link, code(package_path)))
        else:
            lines.append("- {}".format(code(package_path)))
    if len(paths) > limit:
        lines.append("- *{} additional assets omitted from this page.*".format(len(paths) - limit))
    return lines or ["- *None detected within the scanned project path.*"]


def build_gas_rows(generated_class):
    rows = []
    cdo = safe_call("get default object for GAS", lambda: unreal.get_default_object(generated_class), None) if generated_class else None
    if not cdo:
        return rows
    for prop in GAS_PROPERTIES:
        value = safe_get_prop(cdo, prop, None)
        if value is None:
            continue
        text = format_property_value(value)
        # Keep explicit false values for settings that are useful to understand.
        if text == "":
            continue
        rows.append((prop.replace("_", " ").title(), text))
    return rows


def get_class_inheritance_text(blueprint, parent_name, parent_bp_path):
    if not parent_name or parent_name == "None":
        return "No parent class reported."
    if parent_bp_path:
        parent_package = parent_bp_path.split(".")[0]
        if is_within_package_root(parent_package) and not is_excluded_package_path(parent_package):
            return "Blueprint child of {} (parent asset: {}).".format(code(parent_name), code(parent_package))
        return (
            "Direct parent class: {}. Its Blueprint asset is outside the configured "
            "documentation scope and is intentionally not included."
        ).format(code(parent_name))
    return "Direct parent class: {}. This is reported from the Blueprint class metadata.".format(code(parent_name))


def build_blueprint_page(record, package_to_file):
    blueprint = record["blueprint"]
    asset_name = record["name"]
    package_path = record["package_path"]
    category = record["category"]
    page_path = record["page_path"]
    parent_name = record["parent_name"]
    parent_bp_path = record["parent_bp_path"]

    variables = record["variables"]
    functions = record["functions"]
    events = record["events"]
    dispatchers = record["dispatchers"]
    components = record["components"]
    graph_reports = record["graphs"]
    dependencies = record["dependencies"]
    referencers = record["referencers"]
    gas_rows = record["gas_rows"]

    md = [
        "# {}".format(asset_name),
        "",
        "**Asset type:** {}  ".format(category),
        "**Asset path:** {}  ".format(code(package_path)),
        "**Direct parent:** {}  ".format(code(parent_name)),
        "",
        "> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.",
        "",
        "---",
        "",
        "## 1. Asset Overview",
        "",
        "This page documents the Blueprint asset `{}` and its visible editor-side structure.".format(asset_name),
        "",
        get_class_inheritance_text(blueprint, parent_name, parent_bp_path),
        "",
    ]

    if parent_bp_path:
        parent_package = parent_bp_path.split(".")[0]
        if is_within_package_root(parent_package) and not is_excluded_package_path(parent_package):
            parent_target = package_to_file.get(parent_package)
            if parent_target:
                md.append("Parent Blueprint documentation: [{}]({})".format(
                    parent_package.split("/")[-1], relative_asset_link(page_path, parent_target)
                ))
                md.append("")
        else:
            md.append("*The parent Blueprint is outside the configured documentation scope and is not linked or documented here.*")
            md.append("")

    md.extend(["## 2. Implementation Summary", ""])
    total_nodes = sum(len(graph.get("nodes", [])) for graph in graph_reports)
    md.append("The exporter found **{} graph(s)** and **{} graph node(s)** in this Blueprint.".format(len(graph_reports), total_nodes))
    md.append("")

    summary_sentences = []
    for graph in graph_reports:
        summary_sentences.extend(graph.get("summaries", []))
    if summary_sentences:
        for sentence in summary_sentences:
            md.append("- " + sentence)
    else:
        md.append("- No high-level execution sequence could be summarised automatically. Review the graph sections below and add a developer-authored explanation where appropriate.")
    md.append("")

    all_actions = []
    seen_actions = set()
    for graph in graph_reports:
        for action in graph.get("actions", []):
            if action.lower() not in seen_actions:
                seen_actions.add(action.lower())
                all_actions.append(action)
    if all_actions:
        md.append("**Observed gameplay/engine operations:**")
        md.append("")
        md.extend(["- " + action for action in all_actions])
        md.append("")

    md.extend(["## 3. Blueprint Structure", ""])
    md.append("### Implemented Events")
    md.append("")
    if events:
        for name, description in events:
            line = "- {}".format(code(name))
            if description:
                line += " — {}".format(md_escape(description))
            md.append(line)
    else:
        md.append("- *No implemented Blueprint events reported by the editor API.*")
    md.append("")

    md.append("### Implemented Functions")
    md.append("")
    if functions:
        for name, description in functions:
            line = "- {}".format(code(name))
            if description:
                line += " — {}".format(md_escape(description))
            md.append(line)
    else:
        md.append("- *No implemented Blueprint function graphs reported by the editor API.*")
    md.append("")

    md.append("### Event Dispatchers")
    md.append("")
    if dispatchers:
        md.extend(["- {}".format(code(item)) for item in dispatchers])
    else:
        md.append("- *No Blueprint event dispatchers reported.*")
    md.append("")

    md.append("### Blueprint-Added Components")
    md.append("")
    if components:
        md.append("| Component variable | Component class |")
        md.append("| :--- | :--- |")
        for name, cls in components:
            md.append("| {} | {} |".format(code(name), code(cls)))
        md.append("")
        md.append("*This list reports components found in the Blueprint's Simple Construction Script. It may not include native components or inherited components.*")
    else:
        md.append("- *No Blueprint-added Simple Construction Script components were returned.*")
    md.append("")

    md.append("### Blueprint Variables")
    md.append("")
    if variables:
        md.append("| Variable | Type | Category | Replication | Default value |")
        md.append("| :--- | :--- | :--- | :--- | :--- |")
        for var in variables:
            md.append("| {} | {} | {} | {} | {} |".format(
                code(var["name"]), code(var["type"]), md_escape(var["category"] or "—"),
                md_escape(var["replication"]), md_escape(var["default"]),
            ))
        md.append("")
    else:
        md.append("- *No custom Blueprint variables reported.*")
        md.append("")

    if gas_rows:
        md.extend(["## 4. Gameplay Ability System Configuration", "", "| Setting | Reported value |", "| :--- | :--- |"])
        for label, value in gas_rows:
            md.append("| **{}** | {} |".format(md_escape(label), code(value)))
        md.append("")

    md.extend(["## 5. Graphs and Behaviour", ""])
    if graph_reports:
        for graph in graph_reports:
            md.append("### {}".format(graph["name"]))
            md.append("")
            if graph.get("warning"):
                md.append("*{}*".format(md_escape(graph["warning"])))
                md.append("")
                continue
            md.append("- **Nodes inspected:** {}".format(len(graph.get("nodes", []))))
            if graph.get("events"):
                event_names = [name.replace("Event ", "") for name in graph["events"]]
                md.append("- **Event entry points:** {}".format(", ".join(code(name) for name in event_names)))
            md.append("")
            if graph.get("summaries"):
                md.append("**Observed flow:**")
                md.append("")
                md.extend(["- " + item for item in graph["summaries"]])
                md.append("")
            if graph.get("actions"):
                md.append("**Recognised operations:**")
                md.append("")
                md.extend(["- " + item for item in graph["actions"]])
                md.append("")
            if graph.get("comments"):
                md.append("**Blueprint graph comments:**")
                md.append("")
                md.extend(["- {}".format(md_escape(item)) for item in graph["comments"]])
                md.append("")
            if not graph.get("summaries") and not graph.get("actions") and not graph.get("comments"):
                md.append("*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*")
                md.append("")
    else:
        md.append("*No editable Blueprint graphs were returned by the editor API.*")
        md.append("")

    if gas_rows:
        md.extend(["## 6. Gameplay Ability Notes", ""])
        md.append("The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.")
        md.append("")

    md.extend(["## {}. Asset Relationships".format(7 if gas_rows else 6), "", "### Dependencies", ""])
    md.extend(format_asset_links(dependencies, page_path, package_to_file))
    md.extend(["", "### Referencers", ""])
    md.extend(format_asset_links(referencers, page_path, package_to_file))
    md.append("")
    md.append("*Relationship lists are restricted to `{}`. References to assets outside this folder, including engine and third-party content, are intentionally omitted.*".format(TARGET_FOLDER))
    md.append("")

    md.extend(["---", "", "## Developer Review Notes", ""])
    md.append("This page is generated to provide an implementation inventory. Before using it as a definitive technical specification, review the Blueprint in Unreal Editor and add project-specific explanations for the following where applicable:")
    md.append("")
    md.extend([
        "- What gameplay responsibility does this asset own?",
        "- Which behaviour is inherited from a parent Blueprint or native C++ class?",
        "- Which gameplay events, effects, tags, tasks, montages or VFX are important to its behaviour?",
        "- What cleanup, cancellation or edge-case handling is implemented?",
        "- Which implementation decisions were added or modified independently from the course material?",
    ])
    md.append("")
    md.append("*The exporter does not infer designer intent, validate gameplay correctness, or prove that a referenced asset is exercised at runtime.*")

    ensure_dir(os.path.dirname(page_path))
    with open(page_path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(md).rstrip() + "\n")


def write_raw_diagnostic(graph_reports, asset_name, output_path):
    """Optional low-level diagnostic export. Disabled by default."""
    lines = ["# {} – Raw Blueprint Graph Diagnostics".format(asset_name), "", "> Internal diagnostic output. Not intended for the public portfolio homepage.", ""]
    pin_lib = getattr(unreal, "BlueprintGraphPinLibrary", None)
    for graph in graph_reports:
        lines.extend(["## {}".format(graph["name"]), ""])
        for node in graph.get("nodes", []):
            lines.append("### {}".format(get_node_title(node)))
            lines.append("- Node class: {}".format(code(get_node_class(node))))
            if pin_lib and hasattr(node, "list_all_pins"):
                pins = safe_call("diagnostic pins", lambda n=node: n.list_all_pins(), []) or []
                for pin in pins:
                    name = safe_call("diag pin name", lambda p=pin: pin_lib.get_pin_name(p), "?")
                    ptype = safe_call("diag pin type", lambda p=pin: pin_lib.get_pin_type_display_string(p), "")
                    lines.append("- Pin: {} ({})".format(code(name), code(ptype)))
            lines.append("")
    ensure_dir(os.path.dirname(output_path))
    with open(output_path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


# -----------------------------------------------------------------------------
# Native C++ inventory (best effort, not a semantic parser)
# -----------------------------------------------------------------------------

def strip_cpp_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//.*", "", text)
    return text


def extract_reflected_names(header_text, macro_name, kind):
    """Best-effort extraction of UPROPERTY/UFUNCTION names from a header."""
    clean = strip_cpp_comments(header_text)
    names = []
    # Capture a UFUNCTION declaration through its argument list and trailing semicolon.
    if kind == "function":
        pattern = re.compile(
            r"UFUNCTION\s*(?:\([^)]*\))?\s*(?:virtual\s+)?[^;{}]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:const\s*)?(?:override\s*)?(?:final\s*)?(?:=\s*0\s*)?;",
            re.S,
        )
    else:
        pattern = re.compile(
            r"UPROPERTY\s*(?:\([^)]*\))?\s*[^;{}]*?\b([A-Za-z_]\w*)\s*(?:=[^;]*)?;",
            re.S,
        )
    for match in pattern.finditer(clean):
        name = match.group(1)
        if name and name not in names:
            names.append(name)
    return names


def scan_native_cpp(source_dir):
    records = []
    if not os.path.isdir(source_dir):
        return records

    class_pattern = re.compile(
        r"(?:UCLASS|USTRUCT)\s*(?:\([^)]*\))?\s*(?:class|struct)\s+(?:(?:[A-Za-z0-9_]+_API)\s+)?([A-Za-z_]\w*)\s*(?::\s*public\s+([A-Za-z_]\w*))?",
        re.S,
    )

    for root, _, files in os.walk(source_dir):
        for filename in files:
            if not filename.lower().endswith(".h"):
                continue
            header_path = os.path.join(root, filename)
            try:
                with open(header_path, "r", encoding="utf-8", errors="ignore") as handle:
                    header_text = handle.read()
            except Exception:
                continue
            clean = strip_cpp_comments(header_text)
            class_matches = list(class_pattern.finditer(clean))
            for match in class_matches:
                class_name = match.group(1)
                parent_name = match.group(2) or "Not parsed"
                records.append({
                    "class_name": class_name,
                    "parent_name": parent_name,
                    "header": os.path.relpath(header_path, source_dir).replace("\\", "/"),
                    "functions": extract_reflected_names(header_text, "UFUNCTION", "function"),
                    "properties": extract_reflected_names(header_text, "UPROPERTY", "property"),
                    "has_uclass": "UCLASS" in clean,
                    "has_ustruct": "USTRUCT" in clean,
                })
    return sorted(records, key=lambda item: item["class_name"].lower())


def write_native_cpp_index(source_dir, output_path):
    records = scan_native_cpp(source_dir)
    ensure_dir(os.path.dirname(output_path))
    lines = [
        "# Native C++ Class Inventory",
        "",
        "This file is a best-effort inventory generated by scanning the project's `Source` headers. It is not a full C++ parser and does not explain function behaviour or prove that a reflected function is called at runtime.",
        "",
        "**Classes/structs detected:** {}".format(len(records)),
        "",
    ]
    if records:
        lines.extend([
            "| Type | Parent | Header | UFUNCTION declarations | UPROPERTY declarations |",
            "| :--- | :--- | :--- | :---: | :---: |",
        ])
        for item in records:
            lines.append("| {} | {} | {} | {} | {} |".format(
                code(item["class_name"]), code(item["parent_name"]), code(item["header"]),
                len(item["functions"]), len(item["properties"]),
            ))
        lines.append("")
        for item in records:
            lines.extend(["## {}".format(item["class_name"]), "", "- **Parent:** {}".format(code(item["parent_name"])), "- **Header:** {}".format(code(item["header"]))])
            if item["functions"]:
                lines.append("- **Reflected functions:** {}".format(", ".join(code(name) for name in item["functions"])))
            else:
                lines.append("- **Reflected functions:** *None detected by the scanner.*")
            if item["properties"]:
                lines.append("- **Reflected properties:** {}".format(", ".join(code(name) for name in item["properties"])))
            else:
                lines.append("- **Reflected properties:** *None detected by the scanner.*")
            lines.append("")
    else:
        lines.append("No UCLASS/USTRUCT declarations were detected under the project's `Source` directory.")
        lines.append("")

    lines.extend([
        "## Interpretation notes",
        "",
        "- `UFUNCTION` and `UPROPERTY` entries are reflected declarations found in headers; the scanner does not determine Blueprint call sites or runtime call frequency.",
        "- A function exposed with `BlueprintCallable`, `BlueprintImplementableEvent` or `BlueprintNativeEvent` has different behaviour; inspect its full declaration and implementation before documenting its role.",
        "- Generated class wrappers and Blueprint subclasses are documented separately in the Blueprint asset pages.",
    ])
    with open(output_path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    return records


# -----------------------------------------------------------------------------
# Main generation pass
# -----------------------------------------------------------------------------

def reset_generated_folder(folder_path):
    """Clear a generator-owned output folder to prevent stale pages from surviving."""
    if os.path.isdir(folder_path):
        shutil.rmtree(folder_path)
    ensure_dir(folder_path)


def main():
    blueprint_root = os.path.join(OUTPUT_DIR, "Blueprints")
    cpp_root = os.path.join(OUTPUT_DIR, "NativeCpp")
    report_root = os.path.join(OUTPUT_DIR, "Reports")
    diagnostics_root = os.path.join(OUTPUT_DIR, "Diagnostics")
    ensure_dir(OUTPUT_DIR)
    if CLEAN_GENERATED_BLUEPRINT_OUTPUT_ON_FULL_SCAN and not ASSET_NAME_FILTER:
        # Remove stale pages created by previous scans (for example, an earlier /Game scan).
        reset_generated_folder(blueprint_root)
        reset_generated_folder(diagnostics_root)
    else:
        for folder in (blueprint_root, diagnostics_root):
            ensure_dir(folder)
    for folder in (cpp_root, report_root):
        ensure_dir(folder)

    log("Scanning only '{}' and its descendants...".format(TARGET_FOLDER))
    if EXCLUDED_PACKAGE_PATH_PREFIXES:
        log("Additional excluded package folders: {}".format(", ".join(EXCLUDED_PACKAGE_PATH_PREFIXES)))
    asset_registry = unreal.AssetRegistryHelpers.get_asset_registry()
    asset_data_list = asset_registry.get_assets_by_path(TARGET_FOLDER, recursive=True) or []
    dep_options = unreal.AssetRegistryDependencyOptions(
        include_soft_package_references=True,
        include_hard_package_references=True,
        include_searchable_names=False,
        include_soft_management_references=False,
        include_hard_management_references=False,
    )

    records = []
    skipped_non_blueprints = 0
    skipped_excluded_paths = 0
    failed_assets = []

    # Pass 1: identify assets and compute output paths before writing cross-links.
    # get_assets_by_path(TARGET_FOLDER) is already scoped by Asset Registry; the explicit
    # check below protects against unexpected path results and enforces folder boundaries.
    for asset_data in asset_data_list:
        package_path = str(asset_data.package_name)
        if not is_within_package_root(package_path):
            skipped_excluded_paths += 1
            continue
        if is_excluded_package_path(package_path):
            skipped_excluded_paths += 1
            continue
        if ASSET_NAME_FILTER and str(asset_data.asset_name) != ASSET_NAME_FILTER:
            continue
        asset = safe_call("load asset {}".format(asset_data.asset_name), lambda a=asset_data: a.get_asset(), None)
        if asset is None or not isinstance(asset, unreal.Blueprint):
            skipped_non_blueprints += 1
            continue
        try:
            asset_name = str(asset_data.asset_name)
            generated_class = safe_call("generated class {}".format(asset_name), lambda a=asset: a.generated_class(), None)
            is_ga = is_gameplay_ability(generated_class)
            category = classify_blueprint(package_path, asset_name, is_ga)
            relative_package = package_path[len(TARGET_FOLDER):].strip("/")
            parts = relative_package.split("/") if relative_package else [asset_name]
            # Preserve Content subfolders beneath the semantic category. Filename includes asset name.
            subfolders = parts[:-1]
            page_dir = os.path.join(blueprint_root, category, *subfolders)
            page_filename = sanitize_filename(asset_name) + ".md"
            page_path = os.path.join(page_dir, page_filename)
            parent_name, parent_bp_path = get_parent_details(asset)
            dependencies, referencers = get_asset_relationships(asset_registry, package_path, dep_options)
            variables = get_blueprint_variables(asset, generated_class)
            functions = get_implemented_members(asset, "list_functions")
            events = get_implemented_members(asset, "list_events")
            dispatchers = get_event_dispatchers(asset)
            components = get_scs_components(asset)
            graphs = safe_call(
                "list_graphs {}".format(asset_name),
                lambda a=asset: unreal.BlueprintEditorLibrary.list_graphs(a),
                [],
            ) or []
            graph_reports = [analyze_graph(graph) for graph in graphs]
            gas_rows = build_gas_rows(generated_class) if is_ga else []
            records.append({
                "blueprint": asset,
                "name": asset_name,
                "package_path": package_path,
                "category": category,
                "page_path": page_path,
                "parent_name": parent_name,
                "parent_bp_path": parent_bp_path,
                "dependencies": dependencies,
                "referencers": referencers,
                "variables": variables,
                "functions": functions,
                "events": events,
                "dispatchers": dispatchers,
                "components": components,
                "graphs": graph_reports,
                "gas_rows": gas_rows,
            })
        except Exception as exc:
            failed_assets.append((str(asset_data.asset_name), str(exc)))
            warn("Asset skipped '{}': {}".format(asset_data.asset_name, exc))

    package_to_file = {record["package_path"]: record["page_path"] for record in records}

    # Pass 2: write all Blueprint pages.
    for record in records:
        if INCLUDE_EMPTY_BLUEPRINT_PAGES or record["graphs"] or record["variables"] or record["dependencies"]:
            build_blueprint_page(record, package_to_file)
            if INCLUDE_RAW_NODE_DIAGNOSTICS:
                diagnostic_path = os.path.join(diagnostics_root, sanitize_filename(record["name"]) + "_Raw.md")
                write_raw_diagnostic(record["graphs"], record["name"], diagnostic_path)

    # Build indexes by category and root README.
    categories = {}
    for record in records:
        categories.setdefault(record["category"], []).append(record)

    root_lines = [
        "# Generated Unreal Project Documentation",
        "",
        "Generated from `{}` by `Content/Python/generate_bp_gas_wiki.py`.".format(TARGET_FOLDER),
        "",
        "> Scope: only Blueprint assets whose package paths are inside `{}` are documented. Assets elsewhere in `/Game` (for example shared, marketplace or imported content outside this folder) are excluded.".format(TARGET_FOLDER),
        "> Additional excluded folders: {}.".format(", ".join(code(path) for path in EXCLUDED_PACKAGE_PATH_PREFIXES) if EXCLUDED_PACKAGE_PATH_PREFIXES else "None configured"),
        "",
        "> These pages are a generated technical inventory. They describe observed asset metadata and conservative graph patterns; human review is required for full gameplay intent.",
        "",
        "## Blueprint Index",
        "",
        "| Category | Blueprint assets |",
        "| :--- | :---: |",
    ]
    for category in sorted(categories):
        category_dir = os.path.join(blueprint_root, category)
        index_path = os.path.join(category_dir, "index.md")
        ensure_dir(category_dir)
        cat_lines = ["# {} Blueprints".format(category), "", "| Asset | Parent class | Graphs | Variables |", "| :--- | :--- | :---: | :---: |"]
        for record in sorted(categories[category], key=lambda item: item["name"].lower()):
            relative = safe_relpath(record["page_path"], category_dir)
            cat_lines.append("| [{}]({}) | {} | {} | {} |".format(
                record["name"], relative, code(record["parent_name"]), len(record["graphs"]), len(record["variables"])
            ))
        with open(index_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(cat_lines) + "\n")
        root_rel = safe_relpath(index_path, OUTPUT_DIR)
        root_lines.append("| [{}]({}) | {} |".format(category, root_rel, len(categories[category])))

    root_lines.extend([
        "",
        "## Native C++ Inventory",
        "",
        "- [Native C++ Class Index](NativeCpp/ClassIndex.md)",
        "",
        "## Generation Report",
        "",
        "- [Report, counts and warnings](Reports/GenerationReport.md)",
        "",
    ])
    with open(os.path.join(OUTPUT_DIR, "README.md"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(root_lines) + "\n")

    cpp_records = []
    if GENERATE_NATIVE_CPP_INDEX:
        source_dir = os.path.join(unreal.Paths.project_dir(), "Source")
        cpp_records = write_native_cpp_index(source_dir, os.path.join(cpp_root, "ClassIndex.md"))

    # Generation report.
    total_graphs = sum(len(record["graphs"]) for record in records)
    total_variables = sum(len(record["variables"]) for record in records)
    total_ga = sum(1 for record in records if record["gas_rows"] or record["category"] == "Abilities")
    report_lines = [
        "# Documentation Generation Report",
        "",
        "| Metric | Count |",
        "| :--- | ---: |",
        "| Blueprint assets documented | {} |".format(len(records)),
        "| Graphs inspected | {} |".format(total_graphs),
        "| Blueprint variables listed | {} |".format(total_variables),
        "| Ability-category Blueprints | {} |".format(total_ga),
        "| Native C++ reflected classes/structs detected | {} |".format(len(cpp_records)),
        "| Non-Blueprint assets skipped | {} |".format(skipped_non_blueprints),
        "| Assets with generation errors | {} |".format(len(failed_assets)),
        "| Assets skipped by explicit path exclusions / scope guard | {} |".format(skipped_excluded_paths),
        "",
        "**Documentation scope:** `{}` and descendants only.".format(TARGET_FOLDER),
        "**Additional excluded package prefixes:** {}.".format(", ".join(EXCLUDED_PACKAGE_PATH_PREFIXES) if EXCLUDED_PACKAGE_PATH_PREFIXES else "None"),
        "**Asset name filter:** `{}` (empty means all Blueprint assets under the target folder).".format(ASSET_NAME_FILTER or "None"),
        "",
        "## Output Locations",
        "",
        "- `Blueprints/` — human-readable Blueprint and ability pages, grouped by category.",
        "- `NativeCpp/ClassIndex.md` — best-effort native C++ reflected class inventory.",
        "- `README.md` — generated documentation navigation page.",
        "- `Reports/GenerationReport.md` — this report.",
        "- `Diagnostics/` — optional low-level reports; disabled by default.",
        "",
        "## Interpretation and Limitations",
        "",
        "- Graph summaries are conservative descriptions based on graph names, node titles, node classes and visible execution connections.",
        "- The generator does not prove runtime execution, determine gameplay intent, or infer correctness from graph topology.",
        "- Complex branches, loops, latent flows, macros, delegates, interface calls and custom C++ nodes may require manual review.",
        "- Component inventory covers Blueprint Simple Construction Script components; native and inherited components may not be included.",
        "- Native C++ scanning is a lightweight header inventory, not a full parser; inspect source before writing implementation claims.",
        "- Only assets under `{}` are in scope. Dependencies, referencers and parent Blueprint links outside that folder are intentionally omitted.".format(TARGET_FOLDER),
        "- The folder boundary is the primary ownership filter. If third-party/imported Blueprint assets have been copied inside this folder, add their package prefixes to `EXCLUDED_PACKAGE_PATH_PREFIXES` at the top of the script.",
        "- This exporter does not reliably infer provenance from the fact that an asset was migrated/copied into the project; use explicit excluded package prefixes for imported content kept inside the project folder.",
        "- Add developer-authored explanations for important gameplay systems before using these pages as interview documentation.",
        "",
    ]
    if failed_assets:
        report_lines.extend(["## Assets With Errors", ""])
        for name, error in failed_assets:
            report_lines.append("- **{}:** {}".format(md_escape(name), md_escape(error)))
        report_lines.append("")

    with open(os.path.join(report_root, "GenerationReport.md"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(report_lines) + "\n")

    log("Documentation generation completed.")
    log("Blueprints documented: {}".format(len(records)))
    log("Graphs inspected: {}".format(total_graphs))
    log("Native C++ declarations detected: {}".format(len(cpp_records)))
    log("Output directory: {}".format(OUTPUT_DIR))


try:
    main()
except Exception:
    log("FATAL ERROR:\n{}".format(traceback.format_exc()))
    raise
