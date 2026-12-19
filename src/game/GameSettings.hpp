#pragma once

#include "core/PluginContext.hpp"

#include <optional>
#include <vector>

// The game's own settings, read through SPF: the camera options that fight with
// MotionCab's effects (the README's "Game Settings" table) and the speed unit.
namespace motioncab::game_settings {

struct Option {
  const char *name; // in the game's config.cfg
  // The game's own label, so players can find it. Null for an option turned off
  // when managed but not worth a warning.
  const char *title_key;
  bool percent; // the menu shows "0%" rather than "Disabled"
};

// The options the player should turn off, less the ones they dismissed.
// Empty when SPF can't read them. Read again every second at most.
const std::vector<const Option *> &Warnings(const PluginContext &ctx);

// For good, whatever the truck or the profile. An option that wasn't among
// the current warnings can still show up later.
void DismissWarnings(const PluginContext &ctx);

// Whether MotionCab turns these options off itself, the player having asked
// for it. Only for the session: SPF never saves it over the player's values.
bool IsManaged(const PluginContext &ctx);
// Turning it off gives the player's own values back.
void SetManaged(const PluginContext &ctx, bool managed);
// Once per world load, not every frame: an option the player turns back on in
// the game's menu stays on until the next one.
void ApplyManaged(const PluginContext &ctx);

// Whether the player set the game to mph. Empty when SPF can't read it.
std::optional<bool> UsesMph(const PluginContext &ctx);

} // namespace motioncab::game_settings
