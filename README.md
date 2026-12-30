<p align="center">
  <img src="./.img/logo.svg" alt="Logo" width="128" />
</p>

<h1 align="center">MotionCab</h1>

<p align="center"><strong>Dynamic Head-Motion for ETS2/ATS</strong></p>

<!-- markdownlint-disable MD013 -->
<p align="center">
  <a href="./LICENSE"><img alt="GitHub License" src="https://img.shields.io/github/license/aefly/motioncab?style=flat&logo=github&logoColor=white&labelColor=black&color=%23B82728" /></a>
  <a href="https://github.com/aefly/motioncab/actions"><img alt="GitHub Actions Workflow Status" src="https://img.shields.io/github/actions/workflow/status/aefly/motioncab/build.yaml?style=flat&logo=githubactions&logoColor=white&labelColor=black&color=%23B82728" /></a>
  <a href="https://github.com/aefly/motioncab/releases/latest"><img alt="GitHub Release" src="https://img.shields.io/github/v/release/aefly/motioncab?sort=semver&display_name=release&style=flat&logo=semver&logoColor=white&labelColor=black&color=%23B82728" /></a>
</p>
<!-- markdownlint-enable MD013 -->

<p align="center">
  <a href="#overview">Overview</a> •
  <a href="#features">Features</a> •
  <a href="#installation">Installation</a> •
  <a href="#game-settings">Game Settings</a> •
  <a href="#controls">Controls</a> •
  <a href="#configuration">Configuration</a>
  <br>
  <a href="#building">Building</a> •
  <a href="#project-structure">Project Structure</a> •
  <a href="#contributing">Contributing</a> •
  <a href="#roadmap">Roadmap</a> •
  <a href="#license">License</a>
</p>

## Overview

MotionCab is a plugin for Euro Truck Simulator 2 and American Truck
Simulator that adds realistic dynamic head-motion camera effects for a
next-level driving experience.

It's built on [SPF Framework][spf-framework], which handles telemetry,
camera control, keybind rebinding, and the in-game settings UI.

## Features

- **Head Motion** — inertial head sway/tilt under acceleration, braking,
  and cornering
- **Steering Camera** — smoothed camera yaw following the steering wheel
- **Idle Breathing** — subtle breathing motion that fades out with speed
- **Suspension** — seat bounce and head tilt over bumps, plus grade follow
- **Engine Vibration** — engine shake, strongest at idle, humming under load
- **Side Look** — look left/right and glance at the mirrors, on a key
  or the turn signal
- **Road Irregularity** — ground chatter, plus rocking off-road
- **Speed Shake** — body sway growing with speed and rough ground
- **Body Dynamics** — head leans into corners and nods forward when braking
- **Engine Start/Stop** — mechanical shudder when the engine catches or
  dies
- **Natural Head Movement** — TrackIR-like head movement, without a
  tracker
- **Cabin Audio** — 3D spatial audio for the radio and GPS voice, heard from
  the cabin's speakers
- **Manual Zoom** — smooth zoom effect
- **Blindspot Viewer** — leans forward to see traffic lights hidden by the cab
- **Cabin Walk** — get up and walk around the parked cabin
- **Per-truck settings** — every truck model keeps its own settings, saved
  automatically
- **Localized** — available in 15 languages

Every effect can be toggled and customized on its own. Camera effects are only
visible in the cabin view.

## Installation

1. Install [SPF Framework][spf-framework-download] in your game's
   `bin/win_x64/plugins/` folder.
2. Download the [MotionCab][motioncab-download] `.zip` and extract it into
   your game's `bin/win_x64/` folder.
3. Start your game and enable **MotionCab** in SPF's plugin manager.

## Game Settings

For both **ETS2** and **ATS**, disable the following camera options
in `Options > Gameplay`:

| Setting                                | Value        |
| -------------------------------------- | ------------ |
| Uneven surface simulation              | **0%**       |
| Steering camera rotation factor        | **0%**       |
| Steering camera rotation on reverse    | **Off**      |
| Blinker camera rotation                | **Off**      |
| Physical camera movement               | **Off**      |
| Physical camera movement factor        | **0%**       |
| Interior camera horizon locking factor | **Off**      |
| Auto camera centering delay            | **Disabled** |

Disabling these settings ensures that MotionCab has full control over the camera.

MotionCab can also do it for you: click **Turn All Off** in its
window, or use the switch in its **Settings** tab. Your own values aren't
overwritten: they come back when you turn the switch off.

## Controls

| Action                 | Default key | Behavior                                                                              |
| ---------------------- | ----------- | ------------------------------------------------------------------------------------- |
| Toggle Settings Window | F9          | Shows/hides the MotionCab Quick Settings window                                       |
| Look Left              | Numpad /    | Side Look — look left                                                                 |
| Look Right             | Numpad *    | Side Look — look right                                                                |
| Glance at Left Mirror  | Numpad 7    | Side Look — glance at the left mirror                                                 |
| Glance at Right Mirror | Numpad 9    | Side Look — glance at the right mirror                                                |
| Look Forward           | Numpad 5    | Side Look — turn back to straight ahead, ending any look                              |
| Zoom                   | Numpad -    | Manual Zoom — zoom in                                                                 |
| Blindspot Viewer       | Numpad +    | Blindspot Viewer — lean forward and look up                                           |
| Stand Up / Sit Down    | Page Up     | Cabin Walk — get up; tap to sit at the seat you look at, hold to go back to the wheel |
| Walk                   | W/S/A/D     | Cabin Walk — walk forward, back and sideways while standing                           |
| Crouch                 | C           | Cabin Walk — crouch while standing                                                    |

## Configuration

All parameters are tuned live in MotionCab's own **Quick Settings** window:
right-click any slider to reset it to default, and the **Settings** tab has a
button to reset every setting of the truck you're driving.
Settings are kept per truck model, in
`plugins/spfPlugins/MotionCab/data/truck_settings.json`: a change applies
only to the truck you're driving. To start a new truck from one already
tuned, copy that truck's settings from the **Settings** tab's list.

| Setting                      | Default | Description                                                                                                                            |
| ---------------------------- | ------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| **Head Motion**              |         |                                                                                                                                        |
| `sway_strength`              | 0.2     | How much your head gets pushed around when you speed up, brake, or take a turn.                                                        |
| `tilt_strength`              | 0.15    | How much your head tilts when the cab leans or rocks.                                                                                  |
| `smoothing_time`             | 0.2     | How quickly your head settles into place. Higher = slower and smoother, lower = snappier.                                              |
| **Steering Camera**          |         |                                                                                                                                        |
| `rotation_left_deg`          | 30.0    | How far the camera turns when you crank the wheel all the way to the left.                                                             |
| `rotation_right_deg`         | 30.0    | How far the camera turns when you crank the wheel all the way to the right.                                                            |
| `center_zone_pct`            | 15.0    | How much of the wheel's turn keeps the camera turning equally in both directions. Past it, each side turns at its own rotation amount. |
| `smoothing_time`             | 0.5     | How smooth the camera turn feels once it gets going. Higher = smoother and slower.                                                     |
| `delay_seconds`              | 0.2     | How long the camera waits after you turn the wheel before it starts moving.                                                            |
| `disable_in_reverse`         | true    | Keep the camera centered while the truck is in reverse gear.                                                                           |
| `disable_when_stopped`       | false   | Keep the camera centered until the truck moves forward.                                                                                |
| **Idle Breathing**           |         |                                                                                                                                        |
| `vertical_amplitude`         | 0.002   | How far the camera rises and falls with each breath.                                                                                   |
| `pitch_amplitude_deg`        | 0.15    | How much your head tips forward/back with each breath.                                                                                 |
| `breathing_rate_bpm`         | 15.0    | How fast the breathing happens.                                                                                                        |
| `fade_start_kmh`             | 30.0    | The speed at which this effect starts fading away as you speed up.                                                                     |
| `fade_end_kmh`               | 50.0    | The speed at which this effect has completely faded away.                                                                              |
| **Suspension**               |         |                                                                                                                                        |
| `vertical_strength`          | 1.0     | How much bumps in the road bounce and tilt the camera.                                                                                 |
| `reactivity`                 | 0.25    | How quickly the seat settles after a bump. Lower = firmer and snappier.                                                                |
| `grade_strength`             | 0.5     | Raises your head on downhill stretches and lowers it on uphill ones.                                                                   |
| **Engine Vibration**         |         |                                                                                                                                        |
| `intensity`                  | 1.0     | How strong the engine rumble feels.                                                                                                    |
| **Side Look**                |         |                                                                                                                                        |
| `look_left_deg`              | 45.0    | How far your head turns when you look left.                                                                                            |
| `look_right_deg`             | 45.0    | How far your head turns when you look right.                                                                                           |
| `glance_left_deg`            | 20.0    | How far your head turns when you glance at the left mirror.                                                                            |
| `glance_right_deg`           | 30.0    | How far your head turns when you glance at the right mirror.                                                                           |
| `glance_left_pitch_deg`      | 0.0     | How much your head tilts while glancing at the left mirror. Positive = up, negative = down.                                            |
| `glance_right_pitch_deg`     | 0.0     | How much your head tilts while glancing at the right mirror. Positive = up, negative = down.                                           |
| `glance_left_fov_deg`        | 0.0     | How much the field of view widens while glancing at the left mirror. Negative = narrower (zoom in).                                    |
| `glance_right_fov_deg`       | 0.0     | How much the field of view widens while glancing at the right mirror. Negative = narrower (zoom in).                                   |
| `smoothing_time`             | 0.35    | How smooth the look-and-return motion is.                                                                                              |
| `pause_steering_camera`      | false   | Pause Steering Camera while looking, so the view stays on what you look at.                                                            |
| `mirror_on_signal`           | false   | Glance at the mirror on the side of the turn signal while it's on.                                                                     |
| `require_stationary`         | true    | Only glance at the mirror for a turn signal when the truck is stopped.                                                                 |
| `ignore_after_moving_signal` | true    | Don't check the mirror for a turn signal you switched on while already driving, even after you stop.                                   |
| **Road Irregularity**        |         |                                                                                                                                        |
| `intensity`                  | 1.0     | How strong the road-texture shake and off-road rocking feel.                                                                           |
| `reactivity`                 | 0.05    | How sharp and buzzy the road-texture shake feels. Lower = sharper.                                                                     |
| **Speed Shake**              |         |                                                                                                                                        |
| `intensity`                  | 1.0     | Overall strength of the shake you feel from driving fast.                                                                              |
| `smoothing_time`             | 0.3     | How the shake feels over time. Higher = slower and smoother, lower = jumpier and more nervous.                                         |
| `rotation`                   | 1.0     | How much your view tilts/turns as part of the shake, versus just moving side to side. Set to 0 to keep only the side-to-side motion.   |
| `vertical`                   | 1.0     | How much up-and-down bounce is mixed into the shake.                                                                                   |
| `roughness`                  | 0.5     | How uneven the shake feels over time. 0 keeps it constant; higher gives bursts of calm and rough stretches.                            |
| **Body Dynamics**            |         |                                                                                                                                        |
| `lean_strength`              | 1.0     | How much your head leans into a turn.                                                                                                  |
| `nod_strength`               | 1.0     | How much your head dips forward when braking and pulls back when accelerating.                                                         |
| `smoothing_time`             | 0.25    | How quickly the lean and nod settle. Lower = snappier.                                                                                 |
| **Engine Start/Stop**        |         |                                                                                                                                        |
| `intensity`                  | 0.1     | How strong the shudder feels when the engine starts or stops.                                                                          |
| `duration`                   | 1.0     | How long the start-up shudder lasts. The stop shudder is shorter and gentler than this.                                                |
| **Natural Head Movement**    |         |                                                                                                                                        |
| `sway_intensity`             | 8.0     | How much your head sways slowly on its own, even when holding still.                                                                   |
| `micro_intensity`            | 1.0     | How far your head moves when it makes a small adjustment.                                                                              |
| `micro_interval`             | 10.0    | How long your head waits between two small adjustments.                                                                                |
| `posture_intensity`          | 2.0     | How far your head shifts when it settles into a new position.                                                                          |
| `posture_interval`           | 25.0    | How long your head holds a position before settling into a new one.                                                                    |
| `roll_scale`                 | 1.2     | How much your head tilts to the side, for every movement except the tilt into turns.                                                   |
| `steering_tilt`              | 1.5     | How much your head tilts into a turn: the faster you take it, the more it tilts.                                                       |
| **Cabin Audio**              |         |                                                                                                                                        |
| `radio_volume`               | 0       | How loud the radio is, on top of the game's own volume.                                                                                |
| `bass`                       | -10     | How much the cabin's speakers cut the bass, like small door speakers.                                                                  |
| `mid`                        | 2       | How much voices and instruments stand out.                                                                                             |
| `treble`                     | -6      | How bright the cabin's speakers sound.                                                                                                 |
| `blend`                      | 30      | How much each door speaker also plays the other channel.                                                                               |
| `reverb`                     | 50      | How much the cabin's walls and windshield reflect the radio.                                                                           |
| `room_size`                  | 350     | How long the cabin's reflections last.                                                                                                 |
| `duck`                       | 70      | How much the radio quiets while the GPS voice speaks, as in a navigation app.                                                          |
| `outside`                    | 40      | How muffled the radio sounds from outside the cabin, in the exterior views.                                                            |
| `width`                      | 60      | How much louder the ear facing a speaker hears it than the other ear.                                                                  |
| `head_shadow`                | 60      | How dull a speaker sounds to the ear turned away from it, as your head shades it.                                                      |
| `muffle`                     | 50      | How dull and quiet the radio gets once it's behind you.                                                                                |
| `gps`                        | true    | Plays the GPS voice through the cabin's speakers like the radio, following your head too.                                              |
| `gps_volume`                 | 0       | How loud the GPS voice is, on top of the game's own volume.                                                                            |
| `gps_low_cut`                | 550     | How much of the GPS voice's lows go: higher sounds thinner, like a small speaker.                                                      |
| `gps_tone`                   | 4000    | Which part of the GPS voice the tone boost brings out: lower sounds boxy, higher nasal.                                                |
| `gps_tone_boost`             | 8       | How much that part of the GPS voice stands out: below zero softens it.                                                                 |
| `gps_high_cut`               | 12000   | Where the GPS voice's highs stop: lower sounds duller.                                                                                 |
| **Manual Zoom**              |         |                                                                                                                                        |
| `zoom_fov_deg`               | 40.0    | How far the view zooms in. Lower = more zoomed in.                                                                                     |
| `smoothing_time`             | 0.25    | How smooth the zoom in/out feels.                                                                                                      |
| **Blindspot Viewer**         |         |                                                                                                                                        |
| `pos_x`                      | -0.06   | How far your head moves left or right while peeking.                                                                                   |
| `pos_y`                      | -0.1    | How far your head moves up or down while peeking.                                                                                      |
| `pos_z`                      | -0.88   | How far your head moves forward while peeking. Negative = forward.                                                                     |
| `yaw_deg`                    | -1.7    | How far your head turns left or right while peeking.                                                                                   |
| `pitch_deg`                  | 33.0    | How far your head tilts up or down while peeking.                                                                                      |
| `roll_deg`                   | 3.0     | How far your head tilts to the side while peeking.                                                                                     |
| `fov_offset_deg`             | 10.0    | How much the field of view widens while peeking. Negative = narrower.                                                                  |
| `smoothing_time`             | 0.6     | How smooth the lean-and-return motion is.                                                                                              |
| **Cabin Walk**               |         |                                                                                                                                        |
| `require_parking_brake`      | true    | On: needs the parking brake; releasing it sends you back. Off: stopping is enough.                                                     |

## Building

Requires [CMake][cmake] 4.4+, [Ninja][ninja] and [MinGW-w64][mingw-w64] (`x86_64-w64-mingw32-g++`/`windres`).

1. Rename `CMakeUserPresets.json.example` to `CMakeUserPresets.json` and fill in
   your `ETS2_PLUGINS_DIR`/`ATS_PLUGINS_DIR` paths.
   Make sure the `plugins` folder exists in your game directory.
   If it doesn’t, create it.
2. Run the workflow preset:

   ```sh
   cmake --workflow --preset user-mingw-release
   ```

This configures, builds, and deploys `motioncab.dll` straight into your
game's `plugins/spfPlugins/MotionCab/`.

## Project Structure

<!-- markdownlint-disable MD013 -->

```txt
├── src/
│   ├── Plugin.cpp                    Lifecycle callbacks, telemetry wiring, per-frame driver
│   ├── core/
│   │   ├── PluginContext.cpp / .hpp  Shared plugin state
│   │   ├── Manifest.cpp / .hpp       Plugin identity, settings defaults, keybinds, window
│   │   └── Links.hpp                 Plugin URLs
│   ├── settings/
│   │   ├── Settings.cpp / .hpp       Every setting: key, default, slider range
│   │   ├── TruckSettings.cpp / .hpp  Settings saved per truck model, migrations
│   │   ├── Conflicts.hpp             Which effects pause which
│   │   └── Keybinds.hpp              Keybind action names and key polling helpers
│   ├── game/
│   │   ├── CameraRig.cpp / .hpp      Writes the effects' offset into the interior camera
│   │   ├── GameKeys.cpp / .hpp       The game functions sharing a key with one of ours
│   │   ├── GameSettings.cpp / .hpp   The game's camera options to turn off, read through SPF
│   │   └── Telemetry.hpp             Telemetry readings shared by effects
│   ├── util/
│   │   ├── Loc.cpp / .hpp            Translated string lookup (loc::Tr)
│   │   └── Strings.hpp               Case-insensitive string helpers
│   ├── math/
│   │   ├── SpringDamper.hpp          Critically-damped spring, the core smoothing primitive
│   │   ├── Noise.hpp                 Deterministic gradient noise
│   │   ├── Oscillator.hpp            Damped spring that can overshoot and ring
│   │   ├── DelayLine.hpp             Plays a signal back a set time late
│   │   └── Units.hpp                 Unit conversions, easing, Lerp, phase wrapping
│   ├── effects/
│   │   ├── Effect.hpp                Base effect interface + HeadOffset struct
│   │   ├── ConfigurableEffect.hpp    Base for effects: enabled toggle + settings access
│   │   ├── EffectManager.cpp / .hpp  Owns/drives all HeadOffset-based effects
│   │   ├── driving/                  HeadMotion, BodyDynamics, SteeringCamera
│   │   ├── road/                     Suspension, RoadIrregularity, SpeedShake,
│   │   │                             Surface (ground classification)
│   │   ├── cabin/                    IdleBreathing, EngineVibration, EngineStartStop,
│   │   │   │                         NaturalHeadMovement
│   │   │   └── cabin_audio/
│   │   │       ├── CabinAudioEffect.*    The effect: radio and GPS voice heard from the cabin
│   │   │       ├── FmodLibrary.*         The game's own FMOD, and the hook on its update
│   │   │       └── SpatialDsp.*          Our DSP: speakers to each ear
│   │   └── manual/                   SideLook, ManualZoom, BlindspotViewer
│   │       └── cabin_walk/
│   │           ├── CabinWalkEffect.*     The effect: standing up, walking, sitting down
│   │           ├── CabinLayouts.*        Per-truck cabin layouts
│   │           ├── CabinPresets.*        Shipped layouts, one per truck model
│   │           ├── CabinWalkSounds.*     Footsteps (FMOD bank)
│   │           └── InteriorCameraOverride.* Swaps the camera's limits while out of the seat
│   └── ui/
│       ├── SettingsWindow.cpp / .hpp MotionCab Quick Settings window
│       ├── Widgets.cpp / .hpp        Shared look and widgets
│       ├── OpenUrl.cpp / .hpp        Opens a URL in the system browser
│       └── pages/
│           ├── EffectTabs.cpp / .hpp     Driving/Road/Cabin/Manual tabs
│           ├── CabinLayoutPanel.cpp/.hpp Cabin Walk's layout panel (Advanced)
│           ├── SettingsTab.cpp / .hpp    Settings tab: keybind, truck copy/reset
│           └── AboutTab.cpp / .hpp       About tab
├── data/
│   ├── logo.png                      About tab logo
│   └── sounds/                       Cabin Walk's FMOD bank
├── localization/
│   └── <lang>.json                   UI text, one file per language
├── SPF_API/                          SPF Framework SDK headers
├── cmake/
│   ├── toolchain-mingw.cmake         MinGW cross-compile toolchain
│   └── version.rc.in                 Windows version resource
├── .github/workflows/build.yaml      CI/CD
├── .github/scripts/
│   └── check-localization.py         Checks the language files against the code and en.json
├── .github/CONTRIBUTING.md           Build, coding standards, translations
├── CMakeLists.txt                    Plugin sources, deploy steps
├── CMakePresets.json                 Toolchain/build-type presets
├── CMakeUserPresets.json.example     Template for your game deploy paths
└── LICENSE                           Project license
```

<!-- markdownlint-enable MD013 -->

## Contributing

Bug reports, feature requests, pull requests and translation fixes are
welcome — see [CONTRIBUTING.md](./.github/CONTRIBUTING.md) for build
instructions, coding standards, how to improve a translation or add a
language, and how to submit a change.

## Roadmap

The [ROADMAP.md](./ROADMAP.md) lists what is in development and what is
planned next.

## License

This project is licensed under the [GPL-3.0](./LICENSE) license.

[spf-framework]: https://github.com/TrackAndTruckDevs/SPF-Framework/
[spf-framework-download]: https://github.com/TrackAndTruckDevs/SPF-Framework/releases/latest
[motioncab-download]: https://github.com/aefly/motioncab/releases/latest
[cmake]: https://github.com/kitware/cmake
[mingw-w64]: https://www.mingw-w64.org/
[ninja]: https://ninja-build.org/
