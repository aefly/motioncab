#!/usr/bin/env python3
"""Checks the localization files against the code and against en.json.

SPF loads a single language file per plugin, with no per-key fallback to
English, so a key missing from a translation shows up raw in-game. Fails
when:
- en.json lacks a key the code looks up (read from the C++ sources): for a
  setting, a settings group or effect, an effect's hint or a keybind, or
  written out in the code, or built there from one of BUILT_PREFIXES;
- the code builds keys from a prefix this script doesn't know;
- a file isn't valid JSON, lacks or adds keys compared to en.json, or uses
  different "{name}" placeholders than the English string.
"""

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOCALIZATION_DIR = ROOT / "localization"
SETTINGS_SCHEMA = ROOT / "src/settings/Settings.hpp"
KEYBINDS = ROOT / "src/settings/Keybinds.hpp"
EFFECT_TABS = ROOT / "src/ui/pages/EffectTabs.cpp"
CABIN_LAYOUT_PANEL = ROOT / "src/ui/pages/CabinLayoutPanel.cpp"
GAME_KEYS = ROOT / "src/game/GameKeys.cpp"
REFERENCE = "en.json"
PLACEHOLDER = re.compile(r"\{\w+\}")
# A whole key in a string literal. Under "settings.", most literals are config
# keys: only the shared strings ("settings.pauses") and the titles are text.
KEY_LITERAL = re.compile(
    r'"((?:ui|window|plugin)\.[\w.]*[^\W_]|settings\.(?:\w+|[\w.]+\.(?:title|desc|hint)))"'
)
# The start of a key, completed at runtime.
PREFIX_LITERAL = re.compile(r'"(ui\.[\w.]*[._])"')
LAYOUT = "ui.cabin_walk.layout."
GAME_FUNCTION = "ui.game_keys.function."
# Those built_keys() completes.
BUILT_PREFIXES = {
    LAYOUT,
    f"{LAYOUT}tip.",
    f"{LAYOUT}group.",
    f"{LAYOUT}aisle_step_",
    GAME_FUNCTION,
}
# Saved in settings.json, not text.
CONFIG_KEYS = {
    "ui.dismissed_game_settings",
    "ui.manage_game_settings",
    "ui.migrated_zoom_hold",
    "ui.windows.MotionCab.is_visible",
}


def flatten(node, prefix=""):
    out = {}
    for key, value in node.items():
        path = f"{prefix}{key}"
        if isinstance(value, dict):
            out.update(flatten(value, path + "."))
        else:
            out[path] = value
    return out


def load(path):
    try:
        return flatten(json.loads(path.read_text(encoding="utf-8")))
    except (json.JSONDecodeError, UnicodeDecodeError) as e:
        print(f"::error file={path}::invalid JSON: {e}")
        return None


def between(text, start, end):
    """The part of `text` from `start` to the next `end`."""
    begin = text.index(start)
    return text[begin : text.index(end, begin)]


def source_text(path):
    """A C++ source without its line comments, which may name keys too."""
    return re.sub(r"//.*", "", path.read_text(encoding="utf-8"))


def written_keys():
    """The keys written out in the code, and the prefixes it builds others from."""
    keys, prefixes = {}, {}
    for path in sorted((ROOT / "src").rglob("*.[ch]pp")):
        text = source_text(path)
        for key in KEY_LITERAL.findall(text):
            if key not in CONFIG_KEYS:
                keys.setdefault(key, path)
        for prefix in PREFIX_LITERAL.findall(text):
            prefixes.setdefault(prefix, path)
    return keys, prefixes


def found(pattern, text, path):
    """Every match, at least one: none means the code this reads has changed."""
    matches = re.findall(pattern, text, re.DOTALL)
    if not matches:
        sys.exit(f"::error file={path}::nothing matches {pattern!r} anymore")
    return matches


def built_keys():
    """The keys the code completes at runtime from BUILT_PREFIXES."""
    keys = {}
    functions = source_text(GAME_KEYS)
    for name in found(r'GAME_FUNCTION\("(\w+)"\)', functions, GAME_KEYS):
        keys[GAME_FUNCTION + name] = GAME_KEYS

    panel = source_text(CABIN_LAYOUT_PANEL)

    def names(pattern):
        for match in found(pattern, panel, CABIN_LAYOUT_PANEL):
            yield from re.findall(r"\w+", match)

    labels = set(names(r"\brows\(\{(.*?)\}\)"))
    # The two looks share their tips (see Tip() there).
    tips = {re.sub(r"^\w+_(yaw|pitch)$", r"\1", name) for name in labels}
    tips.update(names(r'DrawValueRow\(ui, walk, "(\w+)"'))
    tips.update(names(r'DrawUsableRow\(ui, walk, [^;]*?"(\w+)"\)'))
    for part in names(r"const char \*part : \{(.*?)\}"):
        labels.add(f"aisle_step_{part}")
        tips.add(f"aisle_step_{part}")
    groups = set(names(r'\btitle\("(\w+)"\)'))
    groups.update(names(r'std::pair\{Spot::\w+, "(\w+)"\}'))
    for kind, kind_names in (("", labels), ("tip.", tips), ("group.", groups)):
        for name in kind_names:
            keys[f"{LAYOUT}{kind}{name}"] = CABIN_LAYOUT_PANEL
    return keys


def required_keys():
    required = {"settings.enabled_desc": SETTINGS_SCHEMA}

    schema = between(
        SETTINGS_SCHEMA.read_text(encoding="utf-8"),
        "inline constexpr Setting kAll[] = {",
        "\n};",
    )
    setting_keys = re.findall(r'(?:Bool|Float|Speed)\("(settings\.[\w.]+)"', schema)
    for key in setting_keys:
        _, group, effect, name = key.split(".")
        # Groups and effects have their own title (Quick Settings tabs and
        # headers). Each setting has a title and description, except the
        # "enabled" toggles, which share ui.enabled and settings.enabled_desc.
        required[f"settings.{group}.title"] = SETTINGS_SCHEMA
        required[f"settings.{group}.{effect}.title"] = SETTINGS_SCHEMA
        if name != "enabled":
            required[f"{key}.title"] = SETTINGS_SCHEMA
            required[f"{key}.desc"] = SETTINGS_SCHEMA

    keybinds = KEYBINDS.read_text(encoding="utf-8")
    actions = re.findall(r"inline constexpr Action k\w+\{(.*?)\};", keybinds, re.DOTALL)
    for init in actions:
        loc_key = re.findall(r'"([^"]*)"', init)[3]  # group, name, id, loc_key
        required[f"{loc_key}.title"] = KEYBINDS
        required[f"{loc_key}.desc"] = KEYBINDS

    effects = between(
        EFFECT_TABS.read_text(encoding="utf-8"),
        "constexpr EffectUi kEffects[] = {",
        "\n};",
    )
    for prefix in re.findall(r'"(settings\.[\w.]+)",\s*true', effects):
        required[f"{prefix}.hint"] = EFFECT_TABS

    return required


def main():
    reference_path = LOCALIZATION_DIR / REFERENCE
    reference = load(reference_path)
    if reference is None:
        return 1

    failed = False
    written, prefixes = written_keys()
    for prefix, source in sorted(prefixes.items()):
        if prefix not in BUILT_PREFIXES:
            print(
                f"::error file={source}::keys built from '{prefix}' aren't "
                f"checked: add it to {Path(__file__).name}"
            )
            failed = True
    required = written | built_keys() | required_keys()
    for key, source in sorted(required.items()):
        if key not in reference:
            print(
                f"::error file={reference_path}::missing key '{key}', "
                f"used by {source.relative_to(ROOT)}"
            )
            failed = True

    for path in sorted(LOCALIZATION_DIR.glob("*.json")):
        if path.name == REFERENCE:
            continue
        strings = load(path)
        if strings is None:
            failed = True
            continue
        for key in sorted(reference.keys() - strings.keys()):
            print(f"::error file={path}::missing key '{key}'")
            failed = True
        for key in sorted(strings.keys() - reference.keys()):
            print(f"::error file={path}::unknown key '{key}' (not in en.json)")
            failed = True
        for key in sorted(reference.keys() & strings.keys()):
            expected = set(PLACEHOLDER.findall(str(reference[key])))
            actual = set(PLACEHOLDER.findall(str(strings[key])))
            if expected != actual:
                print(
                    f"::error file={path}::key '{key}' has placeholders "
                    f"{sorted(actual)}, expected {sorted(expected)}"
                )
                failed = True

    if not failed:
        print(
            "en.json has every key the code uses, and all translation files match it."
        )
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
