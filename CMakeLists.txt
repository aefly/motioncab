# ======================================================================
#  MotionCab - Dynamic Head-Motion for ETS2 and ATS
# ======================================================================
#  - Based on SPF-Framework
#  - Supports Cross-compilation from Linux via CMake presets.
# ======================================================================

cmake_minimum_required(VERSION 4.4)

project(MotionCab VERSION 1.0.0 LANGUAGES CXX)

if(WIN32)
  enable_language(RC)
endif()

add_compile_definitions(_AMD64_)

# --- C++ Standard ---
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# --- Global MSVC Runtime Configuration (/MT) ---
# This ensures static runtime linking, avoiding "Win32 Error 126" on
# machines without VC++ Redistributables.
# Also replaces /EHsc with /EHa to catch SEH exceptions cleanly.
if(MSVC)
  set(variables
      CMAKE_C_FLAGS
      CMAKE_C_FLAGS_DEBUG
      CMAKE_C_FLAGS_RELEASE
      CMAKE_C_FLAGS_RELWITHDEBINFO
      CMAKE_C_FLAGS_MINSIZEREL
      CMAKE_CXX_FLAGS
      CMAKE_CXX_FLAGS_DEBUG
      CMAKE_CXX_FLAGS_RELEASE
      CMAKE_CXX_FLAGS_RELWITHDEBINFO
      CMAKE_CXX_FLAGS_MINSIZEREL
  )
  foreach(variable ${variables})
    if(${variable} MATCHES "/MD")
      string(REPLACE "/MD" "/MT" ${variable} "${${variable}}")
    endif()
    if(${variable} MATCHES "/EHsc")
      string(REPLACE "/EHsc" "/EHa" ${variable} "${${variable}}")
    elseif(${variable} MATCHES "/EHs")
      string(REPLACE "/EHs" "/EHa" ${variable} "${${variable}}")
    endif()
  endforeach()
  add_compile_options(/utf-8)
endif()
# --- End of Global MSVC Runtime Configuration ---

set(PLUGIN_NAME MotionCab)
set(PLUGIN_AUTHOR "aefly")
set(PLUGIN_DESCRIPTION "Dynamic Head-Motion for ETS2 and ATS")

set(PLUGIN_SOURCES
    "src/Plugin.cpp"
    "src/core/Manifest.cpp"
    "src/core/PluginContext.cpp"
    "src/effects/EffectManager.cpp"
    "src/effects/cabin/EngineStartStopEffect.cpp"
    "src/effects/cabin/EngineVibrationEffect.cpp"
    "src/effects/cabin/IdleBreathingEffect.cpp"
    "src/effects/cabin/NaturalHeadMovementEffect.cpp"
    "src/effects/cabin/cabin_audio/CabinAudioEffect.cpp"
    "src/effects/cabin/cabin_audio/FmodLibrary.cpp"
    "src/effects/cabin/cabin_audio/SpatialDsp.cpp"
    "src/effects/driving/BodyDynamicsEffect.cpp"
    "src/effects/driving/HeadMotionEffect.cpp"
    "src/effects/driving/SteeringCameraEffect.cpp"
    "src/effects/manual/BlindspotViewerEffect.cpp"
    "src/effects/manual/ManualZoomEffect.cpp"
    "src/effects/manual/SideLookEffect.cpp"
    "src/effects/manual/cabin_walk/CabinLayouts.cpp"
    "src/effects/manual/cabin_walk/CabinPresets.cpp"
    "src/effects/manual/cabin_walk/CabinWalkEffect.cpp"
    "src/effects/manual/cabin_walk/CabinWalkSounds.cpp"
    "src/effects/manual/cabin_walk/InteriorCameraOverride.cpp"
    "src/effects/road/RoadIrregularityEffect.cpp"
    "src/effects/road/SpeedShakeEffect.cpp"
    "src/effects/road/SuspensionEffect.cpp"
    "src/game/CameraRig.cpp"
    "src/game/GameKeys.cpp"
    "src/game/GameSettings.cpp"
    "src/settings/Settings.cpp"
    "src/settings/TruckSettings.cpp"
    "src/ui/OpenUrl.cpp"
    "src/ui/SettingsWindow.cpp"
    "src/ui/Widgets.cpp"
    "src/ui/pages/AboutTab.cpp"
    "src/ui/pages/CabinLayoutPanel.cpp"
    "src/ui/pages/EffectTabs.cpp"
    "src/ui/pages/SettingsTab.cpp"
    "src/util/Loc.cpp"
)

# --- Windows Version Resource (Company, Description, Version, Copyright) ---
# Populated from project(VERSION ...) above so it can't drift out of sync.
if(WIN32)
  # project(VERSION ...) leaves MINOR/PATCH as empty strings (not "0") when
  # a tag has fewer than 3 numeric components (e.g. a `vX.Y` release tag,
  # via build.yaml's version-injection sed) — cmake/version.rc.in's
  # FILEVERSION/PRODUCTVERSION would then get a stray double comma and fail
  # to compile with windres. Defaulting the missing components here keeps it
  # robust regardless of how the tag was written.
  if(NOT PROJECT_VERSION_MINOR)
    set(PROJECT_VERSION_MINOR 0)
  endif()
  if(NOT PROJECT_VERSION_PATCH)
    set(PROJECT_VERSION_PATCH 0)
  endif()
  configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
        @ONLY
    )
  list(APPEND PLUGIN_SOURCES "${CMAKE_CURRENT_BINARY_DIR}/version.rc")
endif()

# --- Plugin Library ---
add_library(${PLUGIN_NAME} SHARED ${PLUGIN_SOURCES})

# --- SPF API Headers ---
target_include_directories(${PLUGIN_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/SPF_API"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# --- Manifest Identity ---
# Single source of truth for Info_SetAuthor/Version in Manifest.cpp and the
# About tab, kept in sync with cmake/version.rc.in via the same CMake variables.
# The manifest's description is a localization key (Info_SetDescriptionKey),
# so PLUGIN_DESCRIPTION is only version.rc's FileDescription.
target_compile_definitions(${PLUGIN_NAME} PRIVATE
    PLUGIN_AUTHOR="${PLUGIN_AUTHOR}"
    PLUGIN_DESCRIPTION="${PLUGIN_DESCRIPTION}"
    PLUGIN_VERSION="${PROJECT_VERSION}"
)

# --- MinGW Static Linking ---
# Ensures static runtime libraries for MinGW cross-compilation.
if(MINGW)
  set(MINGW_STATIC_FLAGS "-static-libgcc;-static-libstdc++")
  set(MINGW_WINPTHREAD_FLAGS "-Wl,-Bstatic;-lwinpthread;-Wl,-Bdynamic")
  target_link_options(${PLUGIN_NAME} PRIVATE
        ${MINGW_STATIC_FLAGS}
        ${MINGW_WINPTHREAD_FLAGS}
    )
endif()
# --- End of MinGW Static Linking ---

# --- Output Properties ---
set_target_properties(${PLUGIN_NAME} PROPERTIES
    PREFIX ""
    OUTPUT_NAME "motioncab"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/${PLUGIN_NAME}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/${PLUGIN_NAME}"
)

# --- Code Signing ---
# Signs the DLL with osslsigncode when both paths are set (in
# CMakeUserPresets.json), before the deploy steps below copy it.
set(CODESIGN_CERT "" CACHE FILEPATH "Code signing certificate (PEM)")
set(CODESIGN_KEY "" CACHE FILEPATH "Code signing private key (PEM)")
set(CODESIGN_TIMESTAMP_URL "" CACHE STRING
    "Optional RFC 3161 timestamp server for the signature")
if(CODESIGN_CERT AND CODESIGN_KEY)
  find_program(OSSLSIGNCODE osslsigncode REQUIRED)
  set(CODESIGN_ARGS -certs "${CODESIGN_CERT}" -key "${CODESIGN_KEY}"
      -h sha256 -n "${PLUGIN_NAME}")
  if(CODESIGN_TIMESTAMP_URL)
    list(APPEND CODESIGN_ARGS -ts "${CODESIGN_TIMESTAMP_URL}")
  endif()
  message(STATUS "  [SIGN]     ${CODESIGN_CERT}")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND "${OSSLSIGNCODE}" sign ${CODESIGN_ARGS}
            -in "$<TARGET_FILE:${PLUGIN_NAME}>"
            -out "$<TARGET_FILE:${PLUGIN_NAME}>.signed"
        COMMAND ${CMAKE_COMMAND} -E rename
            "$<TARGET_FILE:${PLUGIN_NAME}>.signed"
            "$<TARGET_FILE:${PLUGIN_NAME}>"
        COMMENT "Signing ${PLUGIN_NAME}"
        VERBATIM
    )
endif()
# --- End of Code Signing ---

# --- Deployment ---
# Paths are set via CMakePresets.json / CMakeUserPresets.json:
#   ATS_PLUGINS_DIR   — American Truck Simulator  plugins dir
#   ETS2_PLUGINS_DIR  — Euro Truck Simulator 2      plugins dir
set(ATS_PLUGINS_DIR "" CACHE PATH
    "Path to ATS bin/win_x64/plugins (set in CMakeUserPresets.json)")
set(ETS2_PLUGINS_DIR "" CACHE PATH
    "Path to ETS2 bin/win_x64/plugins (set in CMakeUserPresets.json)")

message(STATUS "")
message(STATUS "  ==================== DEPLOY ====================")

# --- ATS ---
message(STATUS "")
message(STATUS "  [ATS]      ${ATS_PLUGINS_DIR}")
if(ATS_PLUGINS_DIR AND EXISTS "${ATS_PLUGINS_DIR}")
  message(STATUS "           ✅ deploy enabled")
  set(DEPLOY_DIR "${ATS_PLUGINS_DIR}/spfPlugins/${PLUGIN_NAME}")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEPLOY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:${PLUGIN_NAME}>" "${DEPLOY_DIR}"
        COMMENT "Deploying ${PLUGIN_NAME} to ATS: ${DEPLOY_DIR}"
    )
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/localization")
    add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/localization"
                "${DEPLOY_DIR}/localization"
        )
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/data" "${DEPLOY_DIR}/data"
        )
  endif()
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ✅  ${PLUGIN_NAME}: [ATS] deploy OK"
    )
elseif(ATS_PLUGINS_DIR)
  message(STATUS "           ❌ directory not found")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ❌  ${PLUGIN_NAME}: [ATS] NOT FOUND"
    )
else()
  message(STATUS "           ⚠️  no path set")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ⚠️  ${PLUGIN_NAME}: [ATS] skipped - no path set in preset"
    )
endif()

# --- ETS2 ---
message(STATUS "")
message(STATUS "  [ETS2]     ${ETS2_PLUGINS_DIR}")
if(ETS2_PLUGINS_DIR AND EXISTS "${ETS2_PLUGINS_DIR}")
  message(STATUS "           ✅ deploy enabled")
  set(DEPLOY_DIR "${ETS2_PLUGINS_DIR}/spfPlugins/${PLUGIN_NAME}")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEPLOY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:${PLUGIN_NAME}>" "${DEPLOY_DIR}"
        COMMENT "Deploying ${PLUGIN_NAME} to ETS2: ${DEPLOY_DIR}"
    )
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/localization")
    add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/localization"
                "${DEPLOY_DIR}/localization"
        )
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/data" "${DEPLOY_DIR}/data"
        )
  endif()
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ✅  ${PLUGIN_NAME}: [ETS2] deploy OK"
    )
elseif(ETS2_PLUGINS_DIR)
  message(STATUS "           ❌ directory not found")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ❌  ${PLUGIN_NAME}: [ETS2] NOT FOUND"
    )
else()
  message(STATUS "           ⚠️  no path set")
  add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo
            "  ⚠️  ${PLUGIN_NAME}: [ETS2] skipped - no path set in preset"
    )
endif()

message(STATUS "")
message(STATUS "  ==================== END DEPLOY ====================")
# --- End of Deployment ---

# --- Configuration Summary ---
message(STATUS "")
message(STATUS "  ==================== CONFIGURATION ====================")
message(STATUS "")
message(STATUS "  Plugin:     ${PLUGIN_NAME} ${PROJECT_VERSION}")
message(STATUS "  Generator:  ${CMAKE_GENERATOR}")
if(CMAKE_BUILD_TYPE)
  message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
endif()
if(MSVC)
  message(STATUS "  Runtime:    MSVC static (/MT)")
elseif(MINGW)
  message(STATUS
      "  Runtime:    MinGW static (-static-libgcc -static-libstdc++)")
endif()
if(CMAKE_CROSSCOMPILING)
  message(STATUS
      "  Platform:   ${CMAKE_HOST_SYSTEM_NAME} "
      "(${CMAKE_HOST_SYSTEM_PROCESSOR}) → Windows (x86_64)")
else()
  message(STATUS "  Platform:   Windows (${CMAKE_SYSTEM_PROCESSOR})")
endif()
message(STATUS "  C++ std:    C++${CMAKE_CXX_STANDARD}")
message(STATUS "")
message(STATUS "  Output:     ${CMAKE_BINARY_DIR}/plugins/${PLUGIN_NAME}")
message(STATUS "  API:        ${CMAKE_CURRENT_SOURCE_DIR}/SPF_API")
message(STATUS "")
message(STATUS "  ==================== END CONFIGURATION =================")

# --- clangd compile_commands.json (POST_BUILD) ---
# clangd (via .clangd's CompilationDatabase: build) looks for
# build/compile_commands.json. When using CMake presets the file
# ends up in build/<preset>/compile_commands.json instead.
# This POST_BUILD step copies it so clangd can find it.
if(CMAKE_EXPORT_COMPILE_COMMANDS AND NOT CMAKE_GENERATOR MATCHES
   "Visual Studio")
  string(COMPARE NOTEQUAL "${CMAKE_BINARY_DIR}"
      "${CMAKE_SOURCE_DIR}/build" NON_DEFAULT_BUILD)
  if(NON_DEFAULT_BUILD)
    set(CLANGD_LINK "${CMAKE_SOURCE_DIR}/build/compile_commands.json")
    message(STATUS "  clangd:    synced after build → ${CLANGD_LINK}")
    add_custom_command(TARGET ${PLUGIN_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_BINARY_DIR}/compile_commands.json"
                "${CLANGD_LINK}"
            COMMENT "  clangd:    synced compile_commands.json"
        )
  endif()
endif()
