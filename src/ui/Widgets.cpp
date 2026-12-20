#include "Widgets.hpp"

#include "SPF_Icons.h"
#include "core/PluginContext.hpp"
#include "game/GameKeys.hpp"
#include "util/Loc.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace motioncab::ui {

namespace {

constexpr float kModifiedMarkSpacing = 4.0f;

// The sliders' FRAME_BG values. Pop 3 colors.
void PushMutedButtonColors(SPF_UI_API *ui) {
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON, kAccentR, kAccentG, kAccentB, 0.25f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_HOVERED, kAccentR, kAccentG, kAccentB,
                        0.35f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_ACTIVE, kAccentHoverR, kAccentHoverG,
                        kAccentHoverB, 0.55f);
}

} // namespace

int PushBrandColors(SPF_UI_API *ui) {
  ui->UI_PushStyleColor(SPF_COLOR_BORDER, kAccentR, kAccentG, kAccentB, 0.5f);
  ui->UI_PushStyleColor(SPF_COLOR_NAV_HIGHLIGHT, kAccentR, kAccentG, kAccentB,
                        1.0f);
  ui->UI_PushStyleColor(SPF_COLOR_HEADER, kAccentR, kAccentG, kAccentB, 0.45f);
  ui->UI_PushStyleColor(SPF_COLOR_HEADER_HOVERED, kAccentR, kAccentG, kAccentB,
                        0.25f);
  ui->UI_PushStyleColor(SPF_COLOR_HEADER_ACTIVE, kAccentHoverR, kAccentHoverG,
                        kAccentHoverB, 0.9f);
  ui->UI_PushStyleColor(SPF_COLOR_SLIDER_GRAB, kAccentR, kAccentG, kAccentB,
                        1.0f);
  ui->UI_PushStyleColor(SPF_COLOR_SLIDER_GRAB_ACTIVE, kAccentHoverR,
                        kAccentHoverG, kAccentHoverB, 1.0f);
  ui->UI_PushStyleColor(SPF_COLOR_FRAME_BG, kAccentR, kAccentG, kAccentB,
                        0.25f);
  ui->UI_PushStyleColor(SPF_COLOR_TAB_ACTIVE, kAccentR, kAccentG, kAccentB,
                        1.0f);
  ui->UI_PushStyleColor(SPF_COLOR_TAB_HOVERED, kAccentR, kAccentG, kAccentB,
                        0.8f);
  ui->UI_PushStyleColor(SPF_COLOR_TAB, kAccentR, kAccentG, kAccentB, 0.25f);
  ui->UI_PushStyleColor(SPF_COLOR_TAB_UNFOCUSED_ACTIVE, kAccentR, kAccentG,
                        kAccentB, 0.9f);
  ui->UI_PushStyleColor(SPF_COLOR_TAB_UNFOCUSED, kAccentR, kAccentG, kAccentB,
                        0.2f);
  ui->UI_PushStyleColor(SPF_COLOR_FRAME_BG_HOVERED, kAccentR, kAccentG,
                        kAccentB, 0.35f);
  ui->UI_PushStyleColor(SPF_COLOR_FRAME_BG_ACTIVE, kAccentHoverR, kAccentHoverG,
                        kAccentHoverB, 0.55f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON, kAccentR, kAccentG, kAccentB, 0.8f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_HOVERED, kAccentR, kAccentG, kAccentB,
                        1.0f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_ACTIVE, kAccentHoverR, kAccentHoverG,
                        kAccentHoverB, 1.0f);
  return 18;
}

int PushBrandRounding(SPF_UI_API *ui) {
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_WINDOW_ROUNDING, Px(ui, 8.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_CHILD_ROUNDING, Px(ui, 8.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_POPUP_ROUNDING, Px(ui, 8.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_FRAME_ROUNDING, Px(ui, 4.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_GRAB_ROUNDING, Px(ui, 4.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_TAB_ROUNDING, Px(ui, 6.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_SCROLLBAR_ROUNDING, Px(ui, 6.0f));
  return 7;
}

namespace {

// Popped by the caller: the tooltip's window reads them as it opens.
void PushTooltipStyle(SPF_UI_API *ui) {
  ui->UI_PushStyleVarVec2(SPF_STYLE_VAR_WINDOW_PADDING, Px(ui, 12.0f),
                          Px(ui, 9.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_POPUP_ROUNDING, Px(ui, 6.0f));
  ui->UI_PushStyleVarFloat(SPF_STYLE_VAR_POPUP_BORDERSIZE, 1.0f);
  // The window's own color, but opaque, so the settings behind don't show
  // through the text.
  float r = 0.0f, g = 0.0f, b = 0.0f, a = 1.0f;
  ui->UI_GetStyleColor(SPF_COLOR_WINDOW_BG, &r, &g, &b, &a);
  ui->UI_PushStyleColor(SPF_COLOR_POPUP_BG, r, g, b, 1.0f);
}

void PopTooltipStyle(SPF_UI_API *ui) {
  ui->UI_PopStyleColor(1);
  ui->UI_PopStyleVar(3);
}

// SPF's own tooltips never wrap: a long description ran across the screen.
void DrawTooltipText(SPF_UI_API *ui, const char *text) {
  ui->UI_PushTextWrapPos(ui->UI_GetCursorPosX() + Px(ui, 320.0f));
  ui->UI_TextUnformatted(text);
  ui->UI_PopTextWrapPos();
}

} // namespace

void Tooltip(SPF_UI_API *ui, const char *text) {
  PushTooltipStyle(ui);
  ui->UI_BeginTooltip();
  DrawTooltipText(ui, text);
  ui->UI_EndTooltip();
  PopTooltipStyle(ui);
}

void ItemTooltip(SPF_UI_API *ui, const char *text) {
  PushTooltipStyle(ui);
  if (ui->UI_BeginItemTooltip()) {
    DrawTooltipText(ui, text);
    ui->UI_EndTooltip();
  }
  PopTooltipStyle(ui);
}

StepperEdit StepperFloat(SPF_UI_API *ui, const char *id, float *value,
                         float min, float max, float step, const char *format,
                         float reset_value, const char *tooltip, bool drag) {
  StepperEdit edit = StepperEdit::kNone;
  // Square buttons at both ends.
  const float button = ui->UI_GetFrameHeight();
  const float gap = Px(ui, 4.0f);
  float avail_w = 0.0f, avail_h = 0.0f;
  ui->UI_GetContentRegionAvail(&avail_w, &avail_h);
  ui->UI_PushID_Str(id);
  auto step_button = [&](const char *icon, float sign) {
    if (MutedButton(ui, icon, button)) {
      *value = std::clamp(*value + sign * step, min, max);
      edit = StepperEdit::kDone;
    }
  };
  step_button(ICON_FA_MINUS "###minus", -1.0f);
  ui->UI_SameLine(0.0f, gap);
  ui->UI_SetNextItemWidth(
      std::max(avail_w - 2.0f * (button + gap), Px(ui, 40.0f)));
  const bool moved =
      drag ? ui->UI_DragFloat("###value", value, (max - min) / 500.0f, min, max,
                              format, SPF_SLIDER_FLAG_ALWAYS_CLAMP)
           : ui->UI_SliderFloat("###value", value, min, max, format,
                                SPF_SLIDER_FLAG_ALWAYS_CLAMP);
  if (moved && edit == StepperEdit::kNone)
    edit = StepperEdit::kLive;
  if (ui->UI_IsItemDeactivatedAfterEdit())
    edit = StepperEdit::kDone;
  if (ui->UI_IsItemClicked(SPF_MOUSE_BUTTON_RIGHT)) {
    *value = reset_value;
    edit = StepperEdit::kDone;
  }
  if (tooltip)
    ItemTooltip(ui, tooltip);
  ui->UI_SameLine(0.0f, gap);
  step_button(ICON_FA_PLUS "###plus", 1.0f);
  ui->UI_PopID();
  return edit;
}

float FormatStep(const char *format) {
  // "%.<n>f": n decimals.
  const char *dot = std::strstr(format, "%.");
  if (!dot || !std::isdigit(static_cast<unsigned char>(dot[2])))
    return 1.0f;
  return std::pow(10.0f, -static_cast<float>(dot[2] - '0'));
}

bool MutedButton(SPF_UI_API *ui, const char *label, float width) {
  PushMutedButtonColors(ui);
  const bool clicked = ui->UI_Button(label, width, 0.0f);
  ui->UI_PopStyleColor(3);
  return clicked;
}

std::string WithIcon(const char *icon, std::string_view text) {
  return std::string(icon) + " " + std::string(text);
}

void ShowToast(SPF_UI_API *ui, SPF_NotificationType type,
               const std::string &message) {
  SPF_Notification_Params params{};
  params.type = type;
  params.message = message.c_str();
  params.mode = SPF_NOTIF_MODE_STACK;
  params.duration = -1.0f;
  ui->UI_ShowNotification(&params);
}

bool DrawToggleCell(SPF_UI_API *ui, const char *key, bool *value,
                    const char *tooltip) {
  char button_id[128];
  std::snprintf(button_id, sizeof(button_id), "%s##%s",
                *value ? ICON_FA_TOGGLE_ON : ICON_FA_TOGGLE_OFF, key);

  ui->UI_PushStyleColor(SPF_COLOR_BUTTON, 0.0f, 0.0f, 0.0f, 0.0f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_HOVERED, 0.0f, 0.0f, 0.0f, 0.0f);
  ui->UI_PushStyleColor(SPF_COLOR_BUTTON_ACTIVE, 0.0f, 0.0f, 0.0f, 0.0f);
  if (*value)
    ui->UI_PushStyleColor(SPF_COLOR_TEXT, kAccentR, kAccentG, kAccentB, 1.0f);
  else
    ui->UI_PushStyleColor(SPF_COLOR_TEXT, 0.5f, 0.5f, 0.5f, 1.0f);

  const bool clicked = ui->UI_Button(button_id, 0.0f, 0.0f);
  ui->UI_PopStyleColor(4);
  if (clicked)
    *value = !*value;
  ItemTooltip(ui, tooltip);
  return clicked;
}

void DrawSectionTitle(SPF_UI_API *ui, const char *title) {
  float start_x = 0.0f, start_y = 0.0f, avail_x = 0.0f, avail_y = 0.0f;
  ui->UI_GetCursorScreenPos(&start_x, &start_y);
  ui->UI_GetContentRegionAvail(&avail_x, &avail_y);

  ui->UI_TextDisabled(title);

  float min_x, min_y, max_x, max_y;
  ui->UI_GetItemRectMin(&min_x, &min_y);
  ui->UI_GetItemRectMax(&max_x, &max_y);
  constexpr uint32_t kRuleColor =
      (110u << 24) | (140u << 16) | (140u << 8) | 140u;
  const float y = (min_y + max_y) * 0.5f;
  ui->UI_DrawList_AddLine(ui->UI_GetWindowDrawList(), max_x + Px(ui, 8.0f), y,
                          start_x + avail_x, y, kRuleColor, 1.0f);
}

void DrawModifiedMark(SPF_UI_API *ui, const char *tooltip) {
  ui->UI_SameLine(0.0f, Px(ui, kModifiedMarkSpacing));
  ui->UI_TextColored(1.0f, 0.6f, 0.0f, 1.0f, "*");
  if (tooltip)
    ItemTooltip(ui, tooltip);
}

float ModifiedMarkWidth(SPF_UI_API *ui) {
  float w = 0.0f, h = 0.0f;
  ui->UI_CalcTextSize("*", &w, &h);
  return w + Px(ui, kModifiedMarkSpacing);
}

void DrawWrappedHint(SPF_UI_API *ui, const char *text) {
  ui->UI_PushStyleColor(SPF_COLOR_TEXT, 0.6f, 0.6f, 0.6f, 1.0f);
  ui->UI_TextWrapped(WithIcon(ICON_FA_CIRCLE_INFO, text).c_str());
  ui->UI_PopStyleColor(1);
}

bool KeybindUiAvailable() {
  PluginContext &ctx = Context();
  SPF_KeyBinds_API *kb = ctx.core ? ctx.core->keybinds : nullptr;
  return kb && ctx.keybinds_handle && kb->Kbind_OpenRebindPopup &&
         kb->Kbind_OpenBindingDetailsPopup && kb->Kbind_GetBindingDisplayName;
}

namespace {

// After a binding whose key the game uses too.
void DrawGameKeyWarning(SPF_UI_API *ui, const char *action, int binding) {
  const std::vector<const char *> used_for =
      game_keys::UsedFor(Context(), action, binding);
  if (used_for.empty())
    return;
  ui->UI_SameLine(0.0f, Px(ui, 6.0f));
  ui->UI_AlignTextToFramePadding();
  ui->UI_TextColored(1.0f, 0.6f, 0.0f, 1.0f, ICON_FA_TRIANGLE_EXCLAMATION);
  std::string text = loc::Tr("ui.game_keys.used_for");
  for (const char *title_key : used_for)
    text += std::string("\n- ") + loc::Tr(title_key);
  text += std::string("\n\n") + loc::Tr("ui.game_keys.hint");
  ItemTooltip(ui, text.c_str());
}

} // namespace

void DrawKeybindButtons(SPF_UI_API *ui, const char *action) {
  PluginContext &ctx = Context();
  SPF_KeyBinds_API *kb = ctx.core ? ctx.core->keybinds : nullptr;

  PushMutedButtonColors(ui);
  ui->UI_PushID_Str(action);
  const int count = kb->Kbind_GetBindingCount(ctx.keybinds_handle, action);
  for (int i = 0; i < count; ++i) {
    ui->UI_PushID_Int(i);
    char name[128] = {};
    kb->Kbind_GetBindingDisplayName(ctx.keybinds_handle, action, i, name,
                                    sizeof(name));
    if (ui->UI_Button(name[0] ? name : loc::Tr("ui.keybind.unbound"), 0.0f,
                      0.0f))
      kb->Kbind_OpenRebindPopup(ctx.keybinds_handle, action, i);
    ItemTooltip(ui, loc::Tr("ui.keybind.rebind_tip"));
    ui->UI_SameLine(0.0f, Px(ui, 4.0f));
    if (ui->UI_Button(ICON_FA_GEAR, 0.0f, 0.0f))
      kb->Kbind_OpenBindingDetailsPopup(ctx.keybinds_handle, action, i);
    ItemTooltip(ui, loc::Tr("ui.keybind.options_tip"));
    DrawGameKeyWarning(ui, action, i);
    ui->UI_SameLine(0.0f, Px(ui, 12.0f));
    ui->UI_PopID();
  }
  if (ui->UI_Button(ICON_FA_PLUS "##add", 0.0f, 0.0f))
    kb->Kbind_OpenRebindPopup(ctx.keybinds_handle, action, -1);
  ItemTooltip(ui, loc::Tr("ui.keybind.add_tip"));
  ui->UI_PopID();
  ui->UI_PopStyleColor(3);
}

void DrawKeybindRowAt(SPF_UI_API *ui, const char *action, const char *label,
                      float button_x) {
  if (!KeybindUiAvailable())
    return;

  const float start_x = ui->UI_GetCursorPosX();
  ui->UI_AlignTextToFramePadding();
  ui->UI_Text(label);
  ui->UI_SameLine(start_x + button_x, 0.0f);
  DrawKeybindButtons(ui, action);
}

bool ConfirmPopup(SPF_UI_API *ui, const std::string &title, const char *message,
                  const char *confirm_label) {
  if (!ui->UI_BeginPopupModal(title.c_str(), nullptr, SPF_WINDOW_FLAG_NONE))
    return false;
  ui->UI_TextUnformatted(message);
  ui->UI_Spacing();
  const bool confirmed = MutedButton(ui, confirm_label);
  if (confirmed)
    ui->UI_CloseCurrentPopup();
  ui->UI_SameLine(0.0f, Px(ui, 8.0f));
  if (MutedButton(ui, loc::Tr("ui.cancel")))
    ui->UI_CloseCurrentPopup();
  ui->UI_EndPopup();
  return confirmed;
}

} // namespace motioncab::ui
