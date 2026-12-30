#pragma once

#include "effects/manual/cabin_walk/CabinLayouts.hpp"

#include <string_view>

namespace motioncab {

// Null if the truck has none.
const CabinLayout *FindCabinPreset(std::string_view key);

} // namespace motioncab
