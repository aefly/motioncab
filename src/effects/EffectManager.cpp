#include "EffectManager.hpp"

#include "core/PluginContext.hpp"
#include "math/Units.hpp"
#include "settings/Conflicts.hpp"

#include <algorithm>
#include <string>

namespace motioncab {

void EffectManager::Register(std::unique_ptr<Effect> effect) {
  effects_.push_back({std::move(effect)});
  // The new one can pause, or be paused by, any other.
  for (size_t i = 0; i < effects_.size(); ++i) {
    effects_[i].paused_by.clear();
    for (size_t j = 0; j < effects_.size(); ++j) {
      if (const conflicts::Pause *p = conflicts::Find(effects_[j].effect->Id(),
                                                      effects_[i].effect->Id()))
        effects_[i].paused_by.push_back({j, p->while_in_use});
    }
  }
}

void EffectManager::LoadAllConfig() {
  for (auto &slot : effects_)
    slot.effect->LoadConfig();
}

void EffectManager::ResetAll() {
  for (auto &slot : effects_) {
    slot.effect->Reset();
    slot.fade = slot.effect->IsEnabled() ? 1.0f : 0.0f;
    slot.seat_reset = false;
    slot.pause_fade = PauseOf(slot).full ? 0.0f : 1.0f;
    slot.pause_reset = false;
  }
  seat_fade_ = at_wheel_ ? 1.0f : 0.0f;
  zoom_fade_ = zoomed_ ? 0.0f : 1.0f;
  recenter_glide_ = 0.0f;
}

void EffectManager::Recenter() {
  HeadOffset residual = last_total_;
  residual.yaw = 0.0f;
  residual.pitch = 0.0f;
  ResetAll();
  recenter_residual_ = residual;
  recenter_glide_ = 1.0f;
}

EffectManager::Pause EffectManager::PauseOf(const Slot &slot) const {
  Pause pause;
  for (const Slot::PausedBy &p : slot.paused_by) {
    // Only while the pausing effect actually plays: one that needs the
    // driver's seat lets the others back while the player is up.
    const Effect &pauser = *effects_[p.index].effect;
    if (!pauser.IsEnabled() || (!at_wheel_ && pauser.NeedsDriverSeat()))
      continue;
    if (p.while_in_use)
      pause.in_use =
          std::max(pause.in_use, std::clamp(pauser.InUse(), 0.0f, 1.0f));
    else
      pause.full = true;
  }
  return pause;
}

HeadOffset EffectManager::UpdateAndAccumulate(float dt,
                                              const SPF_TruckData &truck,
                                              const SPF_Controls &controls) {
  const float step = dt / kFadeSeconds;
  seat_fade_ = at_wheel_ ? std::min(1.0f, seat_fade_ + step)
                         : std::max(0.0f, seat_fade_ - step);
  const float zoom_step = dt / kZoomFadeSeconds;
  zoom_fade_ = zoomed_ ? std::max(0.0f, zoom_fade_ - zoom_step)
                       : std::min(1.0f, zoom_fade_ + zoom_step);
  const float zoom_weight = math::SmoothStep(zoom_fade_);
  HeadOffset total;
  for (auto &slot : effects_) {
    Effect &effect = *slot.effect;
    // The toggle's fade keeps moving while the seat or a pause holds the
    // effect back: an effect turned off while paused would otherwise play for
    // a moment once unpaused.
    if (effect.IsEnabled()) {
      slot.fade = std::min(1.0f, slot.fade + step);
    } else if (slot.fade > 0.0f) {
      slot.fade = std::max(0.0f, slot.fade - step);
      if (slot.fade <= 0.0f)
        effect.Reset();
    }
    const Pause pause = PauseOf(slot);
    slot.pause_fade = pause.full ? std::max(0.0f, slot.pause_fade - step)
                                 : std::min(1.0f, slot.pause_fade + step);
    if (slot.fade <= 0.0f)
      continue;
    float context_weight = 1.0f;
    if (effect.NeedsDriverSeat()) {
      if (seat_fade_ <= 0.0f) {
        if (!slot.seat_reset)
          effect.Reset();
        slot.seat_reset = true;
        continue;
      }
      slot.seat_reset = false;
      context_weight = math::SmoothStep(seat_fade_);
    }
    if (slot.pause_fade <= 0.0f) {
      if (!slot.pause_reset)
        effect.Reset();
      slot.pause_reset = true;
      continue;
    }
    slot.pause_reset = false;
    context_weight *= math::SmoothStep(slot.pause_fade);
    // A pause while another effect is in use (a look) follows that effect's
    // own easing rather than a fade of its own: the view then moves from one
    // to the other in a single motion. A fade with its own timing ran ahead
    // of or behind the look, the view going one way, then the other. The
    // effect keeps updating meanwhile, so it comes back where it would be
    // (the wheel's angle).
    context_weight *= 1.0f - pause.in_use;
    // Still updated while zoomed, unlike the fades above: a zoom is brief,
    // and the motion comes back where it would be rather than from rest.
    if (!effect.IsPlayerTriggered())
      context_weight *= zoom_weight;
    const HeadOffset contribution = effect.Update(dt, truck, controls);
    if (!IsFinite(contribution)) {
      // Dropped and restarted from rest, so one bad frame doesn't stick.
      const std::string id(effect.Id());
      Context().LogThrottledFmt(SPF_LOG_ERROR, "effect_non_finite_offset",
                                10000, "%s returned a non-finite offset",
                                id.c_str());
      effect.Reset();
      continue;
    }
    const float weight = math::SmoothStep(slot.fade) * context_weight;
    total.pos_x += contribution.pos_x * weight;
    total.pos_y += contribution.pos_y * weight;
    total.pos_z += contribution.pos_z * weight;
    total.yaw += contribution.yaw * weight;
    total.pitch += contribution.pitch * weight;
    total.roll += contribution.roll * weight;
    total.fov += contribution.fov * weight;
  }
  if (recenter_glide_ > 0.0f) {
    recenter_glide_ =
        std::max(0.0f, recenter_glide_ - dt / kRecenterGlideSeconds);
    const float weight = math::SmoothStep(recenter_glide_);
    total.pos_x += recenter_residual_.pos_x * weight;
    total.pos_y += recenter_residual_.pos_y * weight;
    total.pos_z += recenter_residual_.pos_z * weight;
    total.roll += recenter_residual_.roll * weight;
    total.fov += recenter_residual_.fov * weight;
  }
  last_total_ = total;
  return total;
}

void EffectManager::NotifyTruckConstants(const SPF_TruckConstants &constants) {
  for (auto &slot : effects_)
    slot.effect->OnTruckConstantsChanged(constants);
}

void EffectManager::NotifyCommonData(const SPF_CommonData &data) {
  for (auto &slot : effects_)
    slot.effect->OnCommonDataChanged(data);
}

void EffectManager::NotifyTrailers(const SPF_Trailer *trailers,
                                   uint32_t count) {
  for (auto &slot : effects_)
    slot.effect->OnTrailersChanged(trailers, count);
}

} // namespace motioncab
