# AGENTS.md

M5PaperOS — firmware for the M5Stack **M5Paper** e-ink dev board (ESP32, 960×540).
PlatformIO + Arduino framework. Single environment: `m5stack_paper`.

## Commands

All via PlatformIO Core (`pio`). If `pio` is not on PATH it lives at
`%USERPROFILE%\.platformio\penv\Scripts\pio.exe` (Windows).

| Task | Command |
|---|---|
| Build (no flash) | `pio run` |
| Compile tests (no hardware needed) | `pio test -e m5stack_paper --without-uploading --without-testing` |
| Run tests (M5Paper must be connected) | `pio test -e m5stack_paper` |
| Flash (board connected) | `pio run -t upload` |
| Clean | `pio run -t clean` |

There is **no linter, formatter, or CI**. Verification = the build and the
test-compile commands above. Firmware tests that actually execute require the
physical board (serial monitor at 115200).

Notes:
- Toolchain/platform is pinned via `pioarduino/platform-espressif32` stable zip in
  `platformio.ini` (Arduino core 3.3.4). Do not switch to the default
  espressif32 platform — M5Paper support requires pioarduino.
- A broken `%USERPROFILE%\.platformio\penv` (missing pip deps, "Failed to install
  Python dependencies") is fixed with
  `penv\Scripts\pip.exe install -U platformio==6.1.18` — it is an environment
  problem, not a code problem.

## Architecture

```
src/main.cpp            entry: instantiates app globals, registers apps, sys.run() loop
src/SystemManager.cpp   the core (≈1k lines): UI bars, power mgmt, WiFi/NTP, SD, touch
                        calibration, env sensor, notifications, file selector
src/AppBase.cpp         base class for all apps
src/App/*.cpp           one file per app
include/Config.h        ALL global constants: screen geometry, SD pins, file paths,
                        power/sleep thresholds + SysConfig struct
include/SystemManager.h SystemManager class; global singleton `sys` (extern)
include/App/*.h         app headers
test/test_core/         Unity tests, compiled for target (see below)
lib/                    empty (PlatformIO LDF private libs)
```

Key facts an agent must know:

- **Singleton `sys`**: every app talks to the system through the global
  `SystemManager sys` (`extern` in `SystemManager.h`). Never instantiate another.
- **App lifecycle** (`AppBase`): `setup(M5Canvas*)` → `loop(touch, pressed)` +
  `drawUI()` → `exit()`. Apps draw on the `M5Canvas` handed to them (M5GFX
  canvas), never directly on `M5.Display` where avoidable.
- **Adding an app**: create `include/App/X.h` + `src/App/X.cpp` extending
  `AppBase`, then in `src/main.cpp` declare a global instance and call
  `appLauncher.registerApp(&appX)` inside `setup()`. Include headers as
  `"App/X.h"` (include dir layout mirrors `src/`).
- **Screen zones**: top status bar (40 px) and bottom bar (60 px) are owned by
  `SystemManager`; apps live in `APP_AREA_HEIGHT` between them. Tapping the
  bottom bar = go Home (Launcher).
- **E-ink**: no animation-style redraw; redraw on interaction/state change only.
  Battery is the primary constraint — keep idle loops cheap, respect sleep
  timeouts (`SLEEP_TIMEOUT_NORMAL_MS`/`_LOW_BAT_MS`); apps that need to stay
  awake call `sys.keepAwake(true)`.
- **SD card is optional at runtime**: always check `sys.config.sdMounted`
  before SD I/O; config lives on SD (`/config.json`, see Config.h path macros).
  The `Config.h` values are the single source of truth for paths/pins.
- **Comments are in Traditional Chinese** — keep new comments in the same
  language/style as surrounding code.
- **Logging**: `Serial.begin(9600)` in main; use `Serial.println` for debug.
- Headers in `Config.h` pull in M5Unified/M5GFX/ArduinoJson/WiFi/SD globally —
  everything compiled for this project is target-only; there is no host-side
  (native) build because all logic depends on Arduino/ESP32 headers.

## Testing

- Framework: **Unity** (bundled with PlatformIO). Test groups live in
  `test/<group>/*.cpp`; name them `test_*` and avoid `test_native*` (that
  prefix routes to a native env, which this project does not have).
- ESP32 Arduino-core 3.x: `pio test` excludes `src/main.cpp`, so the Arduino
  core's `setup()`/`loop()` are undefined unless the test file defines them —
  run Unity from `setup()`, leave `loop()` empty (see `test/test_core/test_core.cpp`).
  A `main()` in the test file will not link.
- Default check without hardware: the test-compile command in the table above
  (links the tests against the Arduino core; catches API/compile breakage).
- `test_build_src` is `no` by default: `src/` is NOT compiled into test
  builds, only `test/` + `lib/` + `lib_deps`. To unit-test app logic, the
  logic must not require `src/` symbols, or raise `test_build_src = yes` in
  `platformio.ini` and link against `sys`.

## Hardware gotchas

- Board must be flashed over its single USB port; uploads fail with no board —
  that is expected, not a code failure.
- Power thresholds in `Config.h` (mV) gate forced sleep/shutdown; changing
  them changes device behavior, not just code.
- Touch calibration data is stored on SD (`/calibration.json`); a missing SD
  falls back to raw touch coords.
