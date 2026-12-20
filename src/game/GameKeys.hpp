#pragma once

#include "core/PluginContext.hpp"

#include <vector>

// The keys the player gave the game's own functions, read through SPF. With
// the "always" consume policy our keybinds hide theirs from the game, so a
// key used by both stops working there without a word.
namespace motioncab::game_keys {

// The names (the game's own, as translation keys) of the game functions using
// the same key as this binding. Empty for a combination, a controller, or when
// SPF can't read the game's keys. Read again every second at most.
std::vector<const char *> UsedFor(const PluginContext &ctx, const char *action,
                                  int binding);

} // namespace motioncab::game_keys
