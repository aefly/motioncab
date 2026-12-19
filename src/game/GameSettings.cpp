#include "GameSettings.hpp"

#include "SPF_Config_API.h"
#include "SPF_GameSettings_API.h"
#include "settings/TruckSettings.hpp"

#include <chrono>
#include <cmath>
#include <string>

namespace motioncab::game_settings {

namespace {

// All of them are off at 0.
constexpr Option kOptions[] = {
    {"g_bumps", "ui.game_settings.uneven_surfaces", true},
    // No warning: at a 0% factor, it does nothing.
    {"g_cam_steering", nullptr, false},
    {"g_cam_steering_value", "ui.game_settings.steering_factor", true},
    {"g_cam_steering_reverse", "ui.game_settings.steering_reverse", false},
    {"g_cam_blinker", "ui.game_settings.blinker_rotation", false},
    {"g_cam_physics", "ui.game_settings.physical_movement", false},
    {"g_cam_physics_value", "ui.game_settings.physical_factor", true},
    {"g_camera_horizon_lock", "ui.game_settings.horizon_lock", false},
    {"g_cam_auto_center_delay", "ui.game_settings.auto_center", false},
};

// Names between commas, the ends included: ",g_bumps,g_cam_physics,".
constexpr const char *kDismissedKey = "ui.dismissed_game_settings";

constexpr const char *kManagedKey = "ui.manage_game_settings";

constexpr std::chrono::seconds kRefreshInterval{1};

struct Cache {
  std::vector<const Option *> warnings;
  std::chrono::steady_clock::time_point read_at{};
  bool valid = false;
};
Cache g_cache;

std::string Dismissed(const PluginContext &ctx) {
  char buf[512] = "";
  ctx.core->config->Cfg_GetString(ctx.config_handle, kDismissedKey, "", buf,
                                  sizeof(buf));
  return buf;
}

bool IsDismissed(const std::string &dismissed, const Option &option) {
  return dismissed.find("," + std::string(option.name) + ",") !=
         std::string::npos;
}

// An option that can't be read isn't worth a warning.
bool IsOn(const SPF_GameSettings_API *api, const Option &option) {
  float value = 0.0f;
  return api->GSet_GetFloat(option.name, &value) && std::fabs(value) > 0.001f;
}

} // namespace

const std::vector<const Option *> &Warnings(const PluginContext &ctx) {
  const auto now = std::chrono::steady_clock::now();
  if (g_cache.valid && now - g_cache.read_at < kRefreshInterval)
    return g_cache.warnings;
  g_cache.warnings.clear();
  g_cache.read_at = now;
  g_cache.valid = true;

  const SPF_GameSettings_API *api = ctx.core ? ctx.core->gameSettings : nullptr;
  if (!api || !ctx.core->config || !ctx.config_handle || !api->GSet_IsReady())
    return g_cache.warnings;
  const std::string dismissed = Dismissed(ctx);
  for (const Option &option : kOptions) {
    if (option.title_key && !IsDismissed(dismissed, option) &&
        IsOn(api, option))
      g_cache.warnings.push_back(&option);
  }
  return g_cache.warnings;
}

void DismissWarnings(const PluginContext &ctx) {
  if (!ctx.core || !ctx.core->config || !ctx.config_handle)
    return;
  std::string dismissed = Dismissed(ctx);
  for (const Option *option : g_cache.warnings) {
    if (IsDismissed(dismissed, *option))
      continue;
    if (dismissed.empty())
      dismissed = ",";
    dismissed += std::string(option->name) + ",";
  }
  ctx.core->config->Cfg_SetString(ctx.config_handle, kDismissedKey,
                                  dismissed.c_str());
  g_cache.valid = false;
}

bool IsManaged(const PluginContext &ctx) {
  return ctx.core && ctx.core->config && ctx.config_handle &&
         ctx.core->config->Cfg_GetBool(ctx.config_handle, kManagedKey, false);
}

void ApplyManaged(const PluginContext &ctx) {
  const SPF_GameSettings_API *api = ctx.core ? ctx.core->gameSettings : nullptr;
  if (!api || !api->GSet_IsReady() || !IsManaged(ctx))
    return;
  for (const Option &option : kOptions) {
    if (IsOn(api, option) &&
        !api->GSet_SetInt(PluginContext::kPluginName, option.name, 0,
                          SPF_GSET_SCOPE_SESSION))
      ctx.LogFmt(SPF_LOG_WARN, "SPF refused to turn off '%s'.", option.name);
  }
  g_cache.valid = false;
}

void SetManaged(const PluginContext &ctx, bool managed) {
  if (!ctx.core || !ctx.core->config || !ctx.config_handle)
    return;
  ctx.core->config->Cfg_SetBool(ctx.config_handle, kManagedKey, managed);
  g_cache.valid = false;
  if (managed) {
    // With no truck, the profile may not be loaded yet: the next world load
    // does it.
    if (truck_settings::HasTruck())
      ApplyManaged(ctx);
    return;
  }
  const SPF_GameSettings_API *api = ctx.core->gameSettings;
  if (!api)
    return;
  for (const Option &option : kOptions)
    api->GSet_Restore(PluginContext::kPluginName, option.name);
}

std::optional<bool> UsesMph(const PluginContext &ctx) {
  const SPF_GameSettings_API *api = ctx.core ? ctx.core->gameSettings : nullptr;
  int mph = 0;
  if (!api || !api->GSet_IsReady() || !api->GSet_GetInt("g_mph", &mph))
    return std::nullopt;
  return mph != 0;
}

} // namespace motioncab::game_settings
