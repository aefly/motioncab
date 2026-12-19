#include "SettingsWindow.hpp"

#include "SPF_Icons.h"
#include "core/PluginContext.hpp"
#include "game/GameSettings.hpp"
#include "settings/TruckSettings.hpp"
#include "ui/Widgets.hpp"
#include "ui/pages/AboutTab.hpp"
#include "ui/pages/EffectTabs.hpp"
#include "ui/pages/SettingsTab.hpp"
#include "util/Loc.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <string>
#include <string_view>

namespace motioncab::ui {

namespace {

struct TabInfo {
  const char *icon;
  const char *title_key;
  const char *id;
};

constexpr TabInfo kTabs[] = {
    {ICON_FA_VIDEO, "settings.driving.title", "driving"},
    {ICON_FA_ROAD, "settings.road.title", "road"},
    {ICON_FA_TRUCK, "settings.cabin.title", "cabin"},
    {ICON_FA_HAND, "settings.manual.title", "manual"},
    {ICON_FA_GEAR, "ui.tabs.settings", "settings"},
    {ICON_FA_CIRCLE_INFO, "ui.tabs.about", "about"},
};

constexpr size_t kTabCount = std::size(kTabs);

// The first ones, one per settings group.
constexpr size_t kEffectTabCount = 4;

std::string TabTitle(const TabInfo &tab) {
  return WithIcon(tab.icon, loc::Tr(tab.title_key));
}

// Has to match ImGui's TabBarLayout() to the pixel: a tab is its title plus
// FramePadding on both sides plus 1 px, ItemInnerSpacing apart.
struct TabMetrics {
  float width[kTabCount];
  float gap;
  float frame_pad_y;
  float total; // all tabs and the gaps between them
};

TabMetrics MeasureTabs(SPF_UI_API *ui) {
  SPF_Style_Handle *style = ui->UI_GetStyle();
  float pad_x = 0.0f, pad_y = 0.0f, spacing_x = 0.0f, spacing_y = 0.0f;
  ui->UI_Style_GetFramePadding(style, &pad_x, &pad_y);
  ui->UI_Style_GetItemSpacing(style, &spacing_x, &spacing_y);

  TabMetrics m{};
  // The SDK can't read ItemInnerSpacing.x, but SPF's style sets it to the
  // same 4 px as ItemSpacing.y, scaled the same way at every UI scale.
  m.gap = spacing_y;
  m.frame_pad_y = pad_y;
  m.total = m.gap * static_cast<float>(kTabCount - 1);
  for (size_t i = 0; i < kTabCount; ++i) {
    float text_w = 0.0f, text_h = 0.0f;
    ui->UI_CalcTextSize(TabTitle(kTabs[i]).c_str(), &text_w, &text_h);
    m.width[i] = text_w + pad_x * 2.0f + 1.0f;
    m.total += m.width[i];
  }
  return m;
}

// Spreads the spare room evenly so the tabs fill the bar. All 0 when they
// don't even fit: ImGui then shrinks them itself, for the one frame until
// FitWindowSize widens the window. Call right before UI_BeginTabBar.
std::array<float, kTabCount> StretchTabs(SPF_UI_API *ui, const TabMetrics &m) {
  std::array<float, kTabCount> widths{};
  float avail_x = 0.0f, avail_y = 0.0f;
  ui->UI_GetContentRegionAvail(&avail_x, &avail_y);
  const int spare = static_cast<int>(std::floor(avail_x - m.total));
  if (spare < 0)
    return widths;
  const int count = static_cast<int>(kTabCount);
  for (int i = 0; i < count; ++i) {
    const int extra_px = spare / count + (i < spare % count ? 1 : 0);
    widths[i] = m.width[i] + static_cast<float>(extra_px);
  }
  return widths;
}

// The "###" ID keeps the tab selected across a language switch. A stretched
// tab draws its title itself, since ImGui always left-aligns them.
bool BeginTab(SPF_UI_API *ui, const TabInfo &tab, float width,
              const TabMetrics &m) {
  const std::string title = TabTitle(tab);
  if (width <= 0.0f) {
    const std::string label = title + "###tab_" + tab.id;
    return ui->UI_BeginTabItem(label.c_str(), nullptr, SPF_TAB_ITEM_FLAG_NONE);
  }

  const std::string label = std::string("###tab_") + tab.id;
  ui->UI_SetNextItemWidth(width);
  const bool open =
      ui->UI_BeginTabItem(label.c_str(), nullptr, SPF_TAB_ITEM_FLAG_NONE);

  float min_x = 0.0f, min_y = 0.0f, max_x = 0.0f, max_y = 0.0f;
  float text_w = 0.0f, text_h = 0.0f;
  float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
  ui->UI_GetItemRectMin(&min_x, &min_y);
  ui->UI_GetItemRectMax(&max_x, &max_y);
  ui->UI_CalcTextSize(title.c_str(), &text_w, &text_h);
  ui->UI_GetStyleColor(SPF_COLOR_TEXT, &r, &g, &b, &a);
  // Same vertical placement as ImGui's own tab titles.
  ui->UI_DrawList_AddText(ui->UI_GetWindowDrawList(),
                          std::floor(min_x + (max_x - min_x - text_w) * 0.5f),
                          min_y + m.frame_pad_y,
                          ui->UI_ColorConvertFloat4ToU32(r, g, b, a),
                          title.c_str());
  return open;
}

// What the open tab needs with every section folded, as of the last frame.
// Text wrapping makes it depend on the width and the language, so it's
// measured every frame.
float g_tab_min_h = 0.0f;

// The game settings warning's height this frame, 0 when hidden. Left out of
// g_tab_min_h: the window would grow for it and stay tall once it's gone. The
// tab's content scrolls meanwhile.
float g_warning_h = 0.0f;

// Its own scrolling region, so expanding a section scrolls the content and
// the tab bar stays in view. Pair with UI_EndChild.
void BeginTabContent(SPF_UI_API *ui, std::string_view id, bool with_footer) {
  float avail_x = 0.0f, avail_y = 0.0f;
  ui->UI_GetContentRegionAvail(&avail_x, &avail_y);
  const float footer_h =
      with_footer ? ui->UI_GetTextLineHeightWithSpacing() : 0.0f;
  const std::string child_id = "##content_" + std::string(id);
  ui->UI_BeginChild(child_id.c_str(), 0.0f,
                    std::max(1.0f, std::floor(avail_y - footer_h)), false,
                    SPF_WINDOW_FLAG_NONE);
}

// The window height that exactly fits `content_h`, measured like the
// cursor's height (one ItemSpacing below the last item).
float FitHeight(SPF_UI_API *ui, float region_top, float content_h,
                bool with_footer) {
  SPF_Style_Handle *style = ui->UI_GetStyle();
  float spacing_x = 0.0f, spacing_y = 0.0f, pad_x = 0.0f, pad_y = 0.0f;
  ui->UI_Style_GetItemSpacing(style, &spacing_x, &spacing_y);
  ui->UI_Style_GetWindowPadding(style, &pad_x, &pad_y);
  const float footer_h =
      with_footer ? ui->UI_GetTextLineHeightWithSpacing() : 0.0f;
  return std::ceil(region_top - g_warning_h + content_h - spacing_y + footer_h +
                   pad_y);
}

// `seen` must start at the window's first frame, or the starting language
// would count as a switch and undo the width the player left last session.
bool LanguageSwitched(unsigned &seen) {
  const unsigned now = loc::LanguageChangeCount();
  const bool switched = now != seen;
  seen = now;
  return switched;
}

// Never narrower than the tab titles (snapped to them on the first launch
// and a language switch), nor shorter than the open tab's folded content or
// taller than the screen.
void FitWindowSize(SPF_UI_API *ui, const TabMetrics &m) {
  static unsigned s_seen_lang = loc::LanguageChangeCount();
  static bool s_first_frame = true;

  float win_pad_x = 0.0f, win_pad_y = 0.0f;
  ui->UI_Style_GetWindowPadding(ui->UI_GetStyle(), &win_pad_x, &win_pad_y);
  // ImGui only shrinks tabs once they overflow by 1 px or more, so this is
  // the exact limit. The content's scrollbar is in its own region and never
  // narrows the tab bar.
  const float required_w = std::round(m.total + win_pad_x * 2.0f);

  float win_w = 0.0f, win_h = 0.0f;
  ui->UI_GetWindowSize(&win_w, &win_h);

  float target_h = std::max(win_h, g_tab_min_h);
  float vp_w = 0.0f, vp_h = 0.0f;
  ui->UI_GetMainViewportSize(&vp_w, &vp_h);
  if (vp_h > 0.0f)
    target_h = std::min(target_h, std::floor(vp_h));

  // Later launches keep whatever width the player left. The framework opens
  // the window at its default width times the UI scale, which ImGui
  // truncates to whole pixels.
  const float default_w =
      std::floor(static_cast<float>(kWindowWidth) * ui->UI_GetScale());
  const bool first_launch =
      s_first_frame && std::fabs(win_w - default_w) < 0.5f;
  s_first_frame = false;
  const bool snap = LanguageSwitched(s_seen_lang) || first_launch;

  const float target_w = snap ? required_w : std::max(win_w, required_w);
  if (std::fabs(win_w - target_w) < 0.5f && std::fabs(win_h - target_h) < 0.5f)
    return;
  ui->UI_SetWindowSize(target_w, target_h, SPF_COND_ALWAYS);
}

// Above the tabs, whichever is open: the game's camera options that get in
// the way of the effects. Only with a truck loaded: the game holds default
// values until a profile is.
void DrawGameSettingsWarning(SPF_UI_API *ui) {
  if (!truck_settings::HasTruck())
    return;
  const auto &warnings = game_settings::Warnings(Context());
  if (warnings.empty())
    return;

  float x = 0.0f, y = 0.0f, avail_x = 0.0f, avail_y = 0.0f;
  ui->UI_GetCursorScreenPos(&x, &y);
  ui->UI_GetContentRegionAvail(&avail_x, &avail_y);
  const float pad = Px(ui, 8.0f);

  // The background goes below the text, but its height is only known once
  // the text is wrapped.
  const SPF_DrawList_Handle dl = ui->UI_GetWindowDrawList();
  ui->UI_DrawList_ChannelsSplit(dl, 2);
  ui->UI_DrawList_ChannelsSetCurrent(dl, 1);
  ui->UI_SetCursorScreenPos(x + pad, y + pad);
  const float wrap_x = ui->UI_GetCursorPosX() + avail_x - pad * 2.0f;
  ui->UI_BeginGroup();
  ui->UI_PushTextWrapPos(wrap_x);
  ui->UI_TextColored(
      1.0f, 0.6f, 0.0f, 1.0f,
      WithIcon(ICON_FA_TRIANGLE_EXCLAMATION, loc::Tr("ui.game_settings.title"))
          .c_str());
  ui->UI_TextUnformatted(loc::Tr("ui.game_settings.hint"));
  for (const game_settings::Option *option : warnings) {
    const std::string row =
        std::string("- ") + loc::Tr(option->title_key) + ": " +
        (option->percent ? "0%" : loc::Tr("ui.game_settings.disabled"));
    ui->UI_TextUnformatted(row.c_str());
  }
  ui->UI_PopTextWrapPos();
  // Already managed, it turns off again what the player turned back on.
  const std::string manage_label =
      WithIcon(ICON_FA_WAND_MAGIC_SPARKLES,
               loc::Tr("ui.game_settings.manage")) +
      "###manage_game_settings";
  const bool manage = MutedButton(ui, manage_label.c_str());
  ui->UI_SetItemTooltip(loc::Tr("ui.game_settings.managed_desc"));
  ui->UI_SameLine(0.0f, Px(ui, 8.0f));
  const std::string dismiss_label =
      WithIcon(ICON_FA_EYE_SLASH, loc::Tr("ui.game_settings.dismiss")) +
      "###dismiss_warnings";
  const bool dismissed = MutedButton(ui, dismiss_label.c_str());
  ui->UI_EndGroup();

  float min_x = 0.0f, min_y = 0.0f, max_x = 0.0f, max_y = 0.0f;
  ui->UI_GetItemRectMin(&min_x, &min_y);
  ui->UI_GetItemRectMax(&max_x, &max_y);
  const float h = max_y + pad - y;
  ui->UI_DrawList_ChannelsSetCurrent(dl, 0);
  ui->UI_DrawList_AddRectFilled(
      dl, x, y, x + avail_x, y + h,
      ui->UI_ColorConvertFloat4ToU32(1.0f, 0.6f, 0.0f, 0.12f), Px(ui, 4.0f),
      SPF_DRAW_FLAG_NONE);
  ui->UI_DrawList_ChannelsMerge(dl);
  // Takes the whole background's height in the layout.
  ui->UI_SetCursorScreenPos(x, y);
  ui->UI_Dummy(avail_x, h);
  ui->UI_Spacing();

  if (dismissed)
    game_settings::DismissWarnings(Context());
  if (manage) {
    game_settings::SetManaged(Context(), true);
    if (game_settings::Warnings(Context()).empty())
      ShowToast(ui, SPF_NOTIFICATION_SUCCESS,
                loc::Tr("ui.game_settings.managed_toast"));
  }
}

// Settings are per truck, so with none loaded (the profile menu) there's
// nowhere for a change to go: the effects are shown greyed out.
template <typename Draw>
float DrawEditableWithTruck(SPF_UI_API *ui, Draw draw) {
  const bool has_truck = truck_settings::HasTruck();
  if (!has_truck)
    DrawWrappedHint(ui, loc::Tr("ui.no_truck_hint"));
  ui->UI_BeginDisabled(!has_truck);
  const float folded_h = draw();
  ui->UI_EndDisabled();
  return folded_h;
}

// Returns whether an effect tab is open, which has the footer hint.
bool DrawTabs(SPF_UI_API *ui, SPF_Config_API *cfg, SPF_Config_Handle *h,
              const TabMetrics &tab_metrics) {
  const std::array<float, kTabCount> tab_widths = StretchTabs(ui, tab_metrics);
  if (!ui->UI_BeginTabBar("MotionCabTabs", SPF_TAB_BAR_FLAG_NONE))
    return false;

  // An effect tab's id is its settings group.
  for (size_t i = 0; i < kEffectTabCount; ++i) {
    if (!BeginTab(ui, kTabs[i], tab_widths[i], tab_metrics))
      continue;
    const float region_top = ui->UI_GetCursorPosY();
    BeginTabContent(ui, kTabs[i].id, true);
    const float folded_h = DrawEditableWithTruck(
        ui, [&] { return DrawEffectTab(ui, cfg, h, kTabs[i].id); });
    g_tab_min_h = FitHeight(ui, region_top, folded_h, true);
    ui->UI_EndChild();
    ui->UI_EndTabItem();
  }

  const bool settings_tab_open =
      BeginTab(ui, kTabs[4], tab_widths[4], tab_metrics);
  if (settings_tab_open) {
    const float region_top = ui->UI_GetCursorPosY();
    BeginTabContent(ui, kTabs[4].id, false);
    DrawSettingsTab(ui, cfg, h);
    g_tab_min_h = FitHeight(ui, region_top, ui->UI_GetCursorPosY(), false);
    ui->UI_EndChild();
    ui->UI_EndTabItem();
  }

  const bool about_tab_open =
      BeginTab(ui, kTabs[5], tab_widths[5], tab_metrics);
  if (about_tab_open) {
    const float region_top = ui->UI_GetCursorPosY();
    BeginTabContent(ui, kTabs[5].id, false);
    DrawAboutTab(ui);
    g_tab_min_h = FitHeight(ui, region_top, ui->UI_GetCursorPosY(), false);
    ui->UI_EndChild();
    ui->UI_EndTabItem();
  }

  ui->UI_EndTabBar();
  return !settings_tab_open && !about_tab_open;
}

// In place of the tabs, with the same footer as an effect tab.
void DrawSearch(SPF_UI_API *ui, SPF_Config_API *cfg, SPF_Config_Handle *h) {
  const float region_top = ui->UI_GetCursorPosY();
  BeginTabContent(ui, "search", true);
  const float folded_h =
      DrawEditableWithTruck(ui, [&] { return DrawSearchResults(ui, cfg, h); });
  g_tab_min_h = FitHeight(ui, region_top, folded_h, true);
  ui->UI_EndChild();
}

} // namespace

void DrawSettingsWindow(SPF_UI_API *ui, void * /*user_data*/) {
  PluginContext &ctx = Context();
  if (!ctx.core || !ctx.core->config || !ctx.config_handle)
    return;

  SPF_Config_API *cfg = ctx.core->config;
  SPF_Config_Handle *h = ctx.config_handle;

  loc::Sync();
  UpdateLabelColumnWidth(ui);

  const int pushed_colors = PushBrandColors(ui);
  const int pushed_vars = PushBrandRounding(ui);

  const bool searching = DrawSearchBar(ui);
  ui->UI_Spacing();
  const float warning_top = ui->UI_GetCursorPosY();
  DrawGameSettingsWarning(ui);
  g_warning_h = ui->UI_GetCursorPosY() - warning_top;

  const TabMetrics tab_metrics = MeasureTabs(ui);
  FitWindowSize(ui, tab_metrics);
  bool footer = true;
  if (searching)
    DrawSearch(ui, cfg, h);
  else
    footer = DrawTabs(ui, cfg, h, tab_metrics);

  if (footer)
    ui->UI_TextDisabled(
        WithIcon(ICON_FA_CIRCLE_INFO, loc::Tr("ui.slider_reset_hint")).c_str());

  ui->UI_PopStyleVar(pushed_vars);
  ui->UI_PopStyleColor(pushed_colors);
}

void ReleaseLogoTexture(SPF_UI_API *ui) { DestroyLogoTexture(ui); }

} // namespace motioncab::ui
