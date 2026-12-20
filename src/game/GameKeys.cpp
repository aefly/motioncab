#include "GameKeys.hpp"

#include "SPF_GameSettings_API.h"
#include "SPF_KeyBinds_API.h"
#include "settings/Keybinds.hpp"

#include <windows.h>

#include <chrono>
#include <string>
#include <string_view>

namespace motioncab::game_keys {

namespace {

struct Function {
  std::string_view name; // in the profile's controls.sii
  const char *title_key;
};

#define GAME_FUNCTION(name) {name, "ui.game_keys.function." name}

// What a driver can miss: no debug, menu, photo mode or replay keys.
constexpr Function kFunctions[] = {
    GAME_FUNCTION("dforward"),     GAME_FUNCTION("dbackward"),
    GAME_FUNCTION("dsteerleft"),   GAME_FUNCTION("dsteerright"),
    GAME_FUNCTION("gearup"),       GAME_FUNCTION("geardown"),
    GAME_FUNCTION("geardrive"),    GAME_FUNCTION("gearreverse"),
    GAME_FUNCTION("transemi"),     GAME_FUNCTION("tranpwrmode"),
    GAME_FUNCTION("engine"),       GAME_FUNCTION("engineelect"),
    GAME_FUNCTION("parkingbrake"), GAME_FUNCTION("handbrake"),
    GAME_FUNCTION("motorbrake"),   GAME_FUNCTION("engbraketog"),
    GAME_FUNCTION("engbrakeup"),   GAME_FUNCTION("engbrakedwn"),
    GAME_FUNCTION("engbrakeauto"), GAME_FUNCTION("trailerbrake"),
    GAME_FUNCTION("retarderup"),   GAME_FUNCTION("retarderdown"),
    GAME_FUNCTION("retarderauto"), GAME_FUNCTION("liftaxle"),
    GAME_FUNCTION("liftaxlet"),    GAME_FUNCTION("slideaxleman"),
    GAME_FUNCTION("frontsuspup"),  GAME_FUNCTION("frontsuspdwn"),
    GAME_FUNCTION("rearsuspup"),   GAME_FUNCTION("rearsuspdwn"),
    GAME_FUNCTION("suspreset"),    GAME_FUNCTION("trlrsuspup"),
    GAME_FUNCTION("trlrsuspdwn"),  GAME_FUNCTION("diflock"),
    GAME_FUNCTION("attach"),       GAME_FUNCTION("lblinker"),
    GAME_FUNCTION("rblinker"),     GAME_FUNCTION("flasher4way"),
    GAME_FUNCTION("light"),        GAME_FUNCTION("hblight"),
    GAME_FUNCTION("beacon"),       GAME_FUNCTION("cabinlight"),
    GAME_FUNCTION("lighthorn"),    GAME_FUNCTION("horn"),
    GAME_FUNCTION("airhorn"),      GAME_FUNCTION("wipers"),
    GAME_FUNCTION("wipersback"),   GAME_FUNCTION("cruiectrl"),
    GAME_FUNCTION("cruiectrlinc"), GAME_FUNCTION("cruiectrldec"),
    GAME_FUNCTION("cruiectrlres"), GAME_FUNCTION("accmode"),
    GAME_FUNCTION("embrake"),      GAME_FUNCTION("laneassmode"),
    GAME_FUNCTION("laneassist"),   GAME_FUNCTION("quicksave"),
    GAME_FUNCTION("quickload"),    GAME_FUNCTION("radio"),
    GAME_FUNCTION("radionext"),    GAME_FUNCTION("radioprev"),
    GAME_FUNCTION("radioup"),      GAME_FUNCTION("radiodown"),
    GAME_FUNCTION("radiotoggle"),  GAME_FUNCTION("radiofav"),
    GAME_FUNCTION("display"),      GAME_FUNCTION("tripreset"),
    GAME_FUNCTION("infotainment"), GAME_FUNCTION("parking_cams"),
    GAME_FUNCTION("dashmapzoom"),  GAME_FUNCTION("activate"),
    GAME_FUNCTION("menu"),         GAME_FUNCTION("rwinopen"),
    GAME_FUNCTION("rwinclose"),    GAME_FUNCTION("lwinopen"),
    GAME_FUNCTION("lwinclose"),    GAME_FUNCTION("winlshadeup"),
    GAME_FUNCTION("winlshadedwn"), GAME_FUNCTION("winrshadeup"),
    GAME_FUNCTION("winrshadedwn"), GAME_FUNCTION("entrdoors"),
    GAME_FUNCTION("showmirrors"),  GAME_FUNCTION("showhud"),
    GAME_FUNCTION("navmap"),       GAME_FUNCTION("gar_man"),
    GAME_FUNCTION("advmouse"),     GAME_FUNCTION("adjuster"),
    GAME_FUNCTION("services"),     GAME_FUNCTION("advetamode"),
    GAME_FUNCTION("advzoomin"),    GAME_FUNCTION("advzoomout"),
    GAME_FUNCTION("advoptions"),   GAME_FUNCTION("camreset"),
    GAME_FUNCTION("camcycle"),     GAME_FUNCTION("cam1"),
    GAME_FUNCTION("cam2"),         GAME_FUNCTION("cam3"),
    GAME_FUNCTION("cam4"),         GAME_FUNCTION("cam5"),
    GAME_FUNCTION("cam6"),         GAME_FUNCTION("cam7"),
    GAME_FUNCTION("cam8"),         GAME_FUNCTION("camrotate"),
    GAME_FUNCTION("camzoom"),      GAME_FUNCTION("looksteer"),
    GAME_FUNCTION("lookblink"),    GAME_FUNCTION("headreset"),
    GAME_FUNCTION("headtren"),     GAME_FUNCTION("eyepause"),
    GAME_FUNCTION("lookleft"),     GAME_FUNCTION("lookright"),
    GAME_FUNCTION("lookpos1"),     GAME_FUNCTION("lookpos2"),
    GAME_FUNCTION("lookpos3"),     GAME_FUNCTION("lookpos4"),
    GAME_FUNCTION("lookpos5"),     GAME_FUNCTION("lookpos6"),
    GAME_FUNCTION("screenshot"),   GAME_FUNCTION("photo_mode"),
    GAME_FUNCTION("chat_act"),     GAME_FUNCTION("quick_chat"),
    GAME_FUNCTION("mpptt"),
};

#undef GAME_FUNCTION

// SPF names a key by what the layout types, the game by where it sits on a US
// keyboard: an AZERTY player's A is the game's "q". The scan code links them.
struct LayoutKey {
  std::string_view spf_name;
  UINT virtual_key;
  std::string_view game_name;
  UINT scan_code;
};

constexpr LayoutKey kLayoutKeys[] = {
    {"A", 'A', "a", 0x1e},
    {"B", 'B', "b", 0x30},
    {"C", 'C', "c", 0x2e},
    {"D", 'D', "d", 0x20},
    {"E", 'E', "e", 0x12},
    {"F", 'F', "f", 0x21},
    {"G", 'G', "g", 0x22},
    {"H", 'H', "h", 0x23},
    {"I", 'I', "i", 0x17},
    {"J", 'J', "j", 0x24},
    {"K", 'K', "k", 0x25},
    {"L", 'L', "l", 0x26},
    {"M", 'M', "m", 0x32},
    {"N", 'N', "n", 0x31},
    {"O", 'O', "o", 0x18},
    {"P", 'P', "p", 0x19},
    {"Q", 'Q', "q", 0x10},
    {"R", 'R', "r", 0x13},
    {"S", 'S', "s", 0x1f},
    {"T", 'T', "t", 0x14},
    {"U", 'U', "u", 0x16},
    {"V", 'V', "v", 0x2f},
    {"W", 'W', "w", 0x11},
    {"X", 'X', "x", 0x2d},
    {"Y", 'Y', "y", 0x15},
    {"Z", 'Z', "z", 0x2c},
    {"1", '1', "key1", 0x02},
    {"2", '2', "key2", 0x03},
    {"3", '3', "key3", 0x04},
    {"4", '4', "key4", 0x05},
    {"5", '5', "key5", 0x06},
    {"6", '6', "key6", 0x07},
    {"7", '7', "key7", 0x08},
    {"8", '8', "key8", 0x09},
    {"9", '9', "key9", 0x0a},
    {"0", '0', "key0", 0x0b},
    {"-", VK_OEM_MINUS, "minus", 0x0c},
    {"=", VK_OEM_PLUS, "equal", 0x0d},
    {"[", VK_OEM_4, "lbracket", 0x1a},
    {"]", VK_OEM_6, "rbracket", 0x1b},
    {";", VK_OEM_1, "semicolon", 0x27},
    {"'", VK_OEM_7, "apostrophe", 0x28},
    {"`", VK_OEM_3, "grave", 0x29},
    {"\\", VK_OEM_5, "bslash", 0x2b},
    {",", VK_OEM_COMMA, "comma", 0x33},
    {".", VK_OEM_PERIOD, "period", 0x34},
    {"/", VK_OEM_2, "slash", 0x35},
};

struct FixedKey {
  std::string_view spf_name;
  std::string_view game_name;
};

constexpr FixedKey kFixedKeys[] = {
    {"Escape", "esc"},
    {"Space", "space"},
    {"Enter", "enter"},
    {"Backspace", "backspace"},
    {"Tab", "tab"},
    {"Page Up", "pgup"},
    {"Page Down", "pgdn"},
    {"End", "end"},
    {"Home", "home"},
    {"Insert", "ins"},
    {"Delete", "del"},
    {"Numpad +", "numplus"},
    {"Numpad -", "numminus"},
    {"Numpad *", "nummultiply"},
    {"Numpad /", "numslash"},
    {"Numpad .", "numperiod"},
    {"Left Arrow", "larrow"},
    {"Right Arrow", "rarrow"},
    {"Up Arrow", "uarrow"},
    {"Down Arrow", "darrow"},
    {"Numpad 0", "num0"},
    {"Numpad 1", "num1"},
    {"Numpad 2", "num2"},
    {"Numpad 3", "num3"},
    {"Numpad 4", "num4"},
    {"Numpad 5", "num5"},
    {"Numpad 6", "num6"},
    {"Numpad 7", "num7"},
    {"Numpad 8", "num8"},
    {"Numpad 9", "num9"},
    {"F1", "f1"},
    {"F2", "f2"},
    {"F3", "f3"},
    {"F4", "f4"},
    {"F5", "f5"},
    {"F6", "f6"},
    {"F7", "f7"},
    {"F8", "f8"},
    {"F9", "f9"},
    {"F10", "f10"},
    {"F11", "f11"},
    {"F12", "f12"},
    {"F13", "f13"},
    {"F14", "f14"},
    {"F15", "f15"},
    {"F16", "f16"},
    {"F17", "f17"},
    {"F18", "f18"},
    {"F19", "f19"},
    {"F20", "f20"},
    {"Left Control", "lctrl"},
    {"Right Control", "rctrl"},
    {"Left Shift", "lshift"},
    {"Right Shift", "rshift"},
    {"Left Alt", "lalt"},
    {"Right Alt", "ralt"},
    {"Pause", "pause"},
    {"Caps Lock", "caps"},
    {"Num Lock", "numlock"},
    {"Scroll Lock", "scrollock"},
    {"Print Screen", "prtscr"},
};

constexpr FixedKey kMouseButtons[] = {
    {"Left Mouse", "button_left"},
    {"Right Mouse", "button_right"},
    {"Middle Mouse", "button_middle"},
};

// "keyboard.f10", as in controls.sii. Empty for a key the game can't have.
std::string GameInput(SPF_BindingType type, std::string_view spf_name) {
  if (type == SPF_BINDING_MOUSE) {
    for (const FixedKey &button : kMouseButtons)
      if (button.spf_name == spf_name)
        return "mouse." + std::string(button.game_name);
    return {};
  }
  if (type != SPF_BINDING_KEYBOARD)
    return {};
  for (const FixedKey &key : kFixedKeys)
    if (key.spf_name == spf_name)
      return "keyboard." + std::string(key.game_name);
  for (const LayoutKey &key : kLayoutKeys) {
    if (key.spf_name != spf_name)
      continue;
    const UINT scan_code = MapVirtualKeyW(key.virtual_key, MAPVK_VK_TO_VSC);
    for (const LayoutKey &place : kLayoutKeys)
      if (place.scan_code == scan_code)
        return "keyboard." + std::string(place.game_name);
  }
  return {};
}

// Whether the key at `pos` needs Shift, Ctrl or Alt: it's then within a
// "modifier(shift_only, ...)".
bool NeedsModifier(std::string_view expression, size_t pos) {
  constexpr std::string_view kCall = "modifier(";
  int closed = 0;
  for (size_t i = pos; i-- > 0;) {
    if (expression[i] == ')')
      ++closed;
    if (expression[i] != '(')
      continue;
    if (closed > 0) {
      --closed;
      continue;
    }
    const std::string_view before = expression.substr(0, i + 1);
    const std::string_view inside = expression.substr(i + 1);
    if (before.ends_with(kCall) && !inside.starts_with("no_modifier") &&
        !inside.starts_with("no_cstm_mod"))
      return true;
  }
  return false;
}

// An expression reads like "keyboard.h?0 | joy.b9?0 | semantical.horn?0".
bool Uses(std::string_view expression, std::string_view input) {
  for (size_t pos = expression.find(input); pos != std::string_view::npos;
       pos = expression.find(input, pos + 1)) {
    const size_t end = pos + input.size();
    if (end < expression.size() && expression[end] == '?' &&
        !NeedsModifier(expression, pos))
      return true;
  }
  return false;
}

// Side Look's keys stand in for the game's own looks, on the same keys by
// default.
bool IsReplaced(std::string_view action, std::string_view function) {
  return action.starts_with("ManualLook.") &&
         (function.starts_with("lookpos") || function == "lookleft" ||
          function == "lookright");
}

// Only taken from the game while the player walks the cabin.
bool IsShared(std::string_view action) {
  for (const keybinds::Action &walk : keybinds::kWalkActions)
    if (action == walk.id)
      return true;
  return false;
}

// Each function's expression, in kFunctions' order.
const std::vector<std::string> &Expressions(const SPF_GameSettings_API *api) {
  constexpr std::chrono::seconds kRefreshInterval{1};
  static std::vector<std::string> s_expressions;
  static std::chrono::steady_clock::time_point s_read_at;
  const auto now = std::chrono::steady_clock::now();
  if (!s_expressions.empty() && now - s_read_at < kRefreshInterval)
    return s_expressions;
  s_read_at = now;
  s_expressions.clear();
  for (const Function &function : kFunctions) {
    char text[1024] = "";
    api->GSet_GetString(function.name.data(), text, sizeof(text));
    s_expressions.emplace_back(text);
  }
  return s_expressions;
}

} // namespace

std::vector<const char *> UsedFor(const PluginContext &ctx, const char *action,
                                  int binding) {
  const SPF_GameSettings_API *api = ctx.core ? ctx.core->gameSettings : nullptr;
  SPF_KeyBinds_API *kb = ctx.core ? ctx.core->keybinds : nullptr;
  if (!api || !kb || !ctx.keybinds_handle || IsShared(action))
    return {};

  char name[64] = "";
  kb->Kbind_GetBindingName(ctx.keybinds_handle, action, binding, name,
                           sizeof(name));
  const std::string input = GameInput(
      kb->Kbind_GetBindingType(ctx.keybinds_handle, action, binding), name);
  if (input.empty())
    return {};

  std::vector<const char *> used_for;
  const std::vector<std::string> &expressions = Expressions(api);
  for (size_t i = 0; i < expressions.size(); ++i)
    if (!IsReplaced(action, kFunctions[i].name) && Uses(expressions[i], input))
      used_for.push_back(kFunctions[i].title_key);
  return used_for;
}

} // namespace motioncab::game_keys
