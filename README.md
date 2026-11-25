<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Block Breaker Deluxe 2 PS Vita Banner" width="700"><br>
  Block Breaker Deluxe 2 · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Block Breaker Deluxe 2 (Gameloft) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVBBD002-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Gameloft%207CEngine-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%20%2F%202.0%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Untested%20on%20console-lightgrey.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

**Block Breaker Deluxe 2** is a Gameloft breakout-style game for iOS (IPA `Block Breaker Deluxe 2.ipa`,
version 1.1.7, MinimumOSVersion 2.2.1). The game is a 32-bit ARMv6 Mach-O executable (`BBD2`), mostly
Thumb-1 code, built on Gameloft's in-house C++ engine (`7CEngine`, the same family as Block Breaker 3).

This is **not** an Android port: there is no `.so` and no JNI. The iOS executable is loaded on the PS Vita by
a custom Mach-O loader that maps the segments at `MACHO_SLIDE = 0x98000000`, applies the rebase and bind
tables produced offline, and runs the game on the Vita's ARM Cortex-A9. Apple frameworks used by the game
(UIKit, OpenGL ES, OpenAL, AudioQueue, MediaPlayer, Foundation) are replaced by native Vita code, with
[vitaGL](https://github.com/Rinnegatamante/vitaGL) providing the OpenGL ES backend.

The loader, Objective-C runtime and frameworks are a runtime shared by the iOS ports of this project. The
master copy lives in [`Asphalt-Audi-RS3-iOS-vita`](https://github.com/MetalSyntax/Asphalt-Audi-RS3-iOS-vita)
and is synced into this repository with `tools/sync_runtime.sh`. The game-specific settings are in
`source/port_config.h` and `source/patch.c`.

---

## 🎮 Status & Playability

**Status: Untested on console (v01.00 build)**

The port has been built (`psvita-toolkit build --preset debug` → `build/bbdeluxe2.vpk`) and its data staged,
but no run on a real PS Vita has been recorded yet. The first console boot is the next gate.

- [ ] **Loader & boot**: Mach-O loading, rebase/bind tables and `UIApplicationMain` → `BBD2App` delegate. *Pending console run.*
- [ ] **Graphics**: first frame through vitaGL. *Pending console run.*
- [ ] **Input**: touch paddle, tilt (accelerometer) and `controls.txt` buttons. *Pending console run.*
- [ ] **Audio / video**: SFX (OpenAL), music (`.ogg`), intro video. *Pending console run.*
- [ ] **Saves, language and stability**: *Pending console run.*

### Development Log

#### 2026-11-24 — Initialization and runtime (offline work complete, console testing pending)

- `psvita-toolkit init --ipa "IPA/Block Breaker Deluxe 2.ipa" --name "Block Breaker Deluxe 2" --titleid PSVBBD002 --slug bbdeluxe2 --vita-ip 192.168.3.15` (scaffold commit).
- Binary `BBD2`: armv6, mostly **Thumb-1** (1145 Thumb functions, 1773 symbols), non-PIC, cryptid 0. MinimumOSVersion 2.2.1.
- Engine: Gameloft in-house C++ (2009, same family as Block Breaker 3; `7CEngine`, files `plate.3ds`, packs `s*`, `sba*`, `slevel*`). ObjC: `BBD2App` (delegate), `EAGLView`, IGP/Reachability.
- Boot: no MainWindow nib: `UIApplicationMain` with delegate class `BBD2App` creating its own `UIWindow` + `EAGLView`.
- Shared iOS runtime synced from the master `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); the boilerplate copied by the toolkit is not used.
- `tools/ios_prep.py` → `rebase.bin` **3325** words, `binds.bin` **354** slots / 251 symbols. Mode: classic without relocs (heuristic + structural). `__text` coverage 154.3%; 625 candidates rejected (`DUDA` in `report.txt`).
- Import coverage: every import resolves to an implementation, an auto-generated empty class, a synthesized NSString constant, or an `unimpl` stub that logs itself.
- Audio: SFX through OpenAL (`alGenBuffers/alGenSources`); music `media/BGM/*.m4a` via AudioFile/AudioQueue (converted to `.ogg` by `stage_data.sh`).
- Video: `MPMoviePlayerController` imported (Gameloft logo/intro if present) → `movie.c`.
- Controls: touch (paddle drag) + `UIAccelerometer` (tilt mode) → left stick (`PORT_ACCEL_FROM_STICK`); `controls.txt` for buttons.
- Drawable rotation: 0 (portrait, like Block Breaker 3; Info.plist has no orientation). `PORT_2D 1` enables the pixel filter.
- Build OK: `psvita-toolkit build --preset debug` → `build/bbdeluxe2.vpk`.
- Data: `tools/stage_data.sh` → `ux0_data/bbdeluxe2/`.

#### Next: console checklist

1. Install `build/bbdeluxe2.vpk`.
2. `python3 -I tools/deploy_data.py` (uploads `ux0_data/bbdeluxe2/` → `ux0:data/bbdeluxe2/`).
3. Requirements: `kubridge.skprx` in `ur0:tai/config.txt` and `libshacccg.suprx`.
4. If it closes or stays black: `python3 -I tools/deploy_data.py --logs` and read `logs/bbdeluxe2_NNN.log` (+ `.psp2dmp`).
5. Rotation / filter / screen: SELECT + START menu. Buttons: `ux0:data/bbdeluxe2/controls.txt` over FTP.

#### Known risks

- Thumb-1 code base: literal-pool classification in `ios_prep.py` was validated mainly on ARM binaries; check the first crashes against `report.txt` (`DUDA`).
- Portrait game on a landscape screen: centered 320x480 image; consider Block Breaker 3's presentation options.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | 🧪 | Boot path implemented (`UIApplicationMain` → `BBD2App`); not yet run on console |
| Graphics / renderer | 🧪 | vitaGL GLES 1.1/2.0 pipeline, portrait image centered at 320x480 |
| Audio & music | 🧪 | SFX via OpenAL, music via AudioFile/AudioQueue as `.ogg` |
| Video / cutscenes | 🧪 | `MPMoviePlayerController` mapped to `movie.c`; intro plays if present |
| Physical buttons | 🧪 | Mapped through `controls.txt` (see [Controls](#-controls)) |
| Analog sticks / camera | 🧪 | Left stick = tilt (accelerometer) when `PORT_ACCEL_FROM_STICK` is set |
| Touch screen | 🧪 | Paddle drag mapped to iOS touch events |
| Button remapping / port menu | 🧪 | SELECT + START menu (rotation, pixel filter, screen options) |
| Save data | 🧪 | Mapped to `Documents/` under `ux0:data/bbdeluxe2/`; not yet verified on console |
| Native trophies | ❌ | Not implemented |
| Languages | ❔ <!-- TODO: verify --> | Not yet tested (planned as part of console Phase 7) |
| Performance | ❔ <!-- TODO: verify --> | Not measured yet |
| Online / IAP / ads | ❔ <!-- TODO: verify --> | Reachability/IGP present in the binary; behavior not yet verified |
| PS TV | 🧪 | Same target as Vita per the description; not separately verified |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

Coordinates in `tools/controls.example.txt` refer to the 480x320 landscape layout of the on-screen controls.
Buttons are remapped at runtime with **SELECT + START**, or edited by hand in `ux0:data/bbdeluxe2/controls.txt`.

| Vita input | Action |
| :--- | :--- |
| Right trigger (R) / Circle | Gas (right pedal) |
| Left trigger (L) / Square | Brake (left pedal) |
| Cross | Nitro |
| Start | Pause |
| Touch screen | Paddle drag |
| Tilt (left stick / D-Pad left-right, accelerometer) | Tilt control |

---

## 📋 Prerequisites

To run this port on your PS Vita or PS TV, you will need:

1. A PS Vita / PS TV console running Custom Firmware (**HENkaku** or **Enso**).
2. [**kubridge**](https://github.com/TheOfficialFloW/kubridge/releases) installed as a kernel plugin
   (`ur0:tai/config.txt` under `*KERNEL`).
3. [**libshacccg.suprx**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest) installed in `ur0:data/`.
4. A legally obtained, decrypted copy of **Block Breaker Deluxe 2** for iOS (`cryptid 0`).

---

## 📦 Installation

1. Install `build/bbdeluxe2.vpk` on your console using **VitaShell**.
2. Stage the game data on your PC with `tools/stage_data.sh` (creates `ux0_data/bbdeluxe2/`).
3. Upload the data with `python3 -I tools/deploy_data.py` (FTP, VitaShell server, default IP `192.168.3.15`)
   or copy `ux0_data/bbdeluxe2/` to `ux0:data/bbdeluxe2/` manually.
4. Launch the game from the LiveArea.

### Target Console Directory Layout (`ux0:data/bbdeluxe2/`)

```text
ux0:data/bbdeluxe2/
  BBD2.app/        Extracted iOS game bundle (.png, .ogg, plist assets)
  rebase.bin       Rebase relocation table generated by tools/ios_prep.py
  binds.bin        Import bind table generated by tools/ios_prep.py
  controls.txt     Button bindings (edited with SELECT + START or by hand)
  saves/           Game save directory (mapped to the iOS Documents/ folder)
  logs/            Runtime execution logs (bbdeluxe2_NNN.log, log_001.log .. log_999.log)
```

---

## 🐛 Known Issues

- **Not yet run on a PS Vita**: the first console boot (log reaches the delegate) is still pending.
- **Thumb-1 literal pools**: the classification in `tools/ios_prep.py` was validated mainly on ARM binaries;
  first crashes should be checked against `report.txt` (`DUDA` entries).
- **Portrait game on a landscape screen**: the image is centered at 320x480 on the 960x544 screen.
- **Crash dumps and logs**: the system writes `.psp2dmp` crash dumps to `ux0:data/`; the game writes logs to
  `ux0:data/bbdeluxe2/logs/`. Pull them with `python3 -I tools/deploy_data.py --logs`.
- **Crash triage**: a program counter at or above `0x98000000` points into game code at `PC - 0x98000000`
  (`otool -tV ux0_data/bbdeluxe2/BBD2.app/BBD2` or the decompiled dump). A data abort at an address below
  `0x02000000` means a pointer was not rebased.

---

## 🔨 Building from Source

### Build Prerequisites

- [**VitaSDK**](https://vitasdk.org) (`$VITASDK`) with `kubridge`, `vitashark` and `pthread`.
- CMake 3.14+ and Make.
- The decrypted iOS IPA, kept locally (never committed; `decompiled/` and `binds.bin` are in `.gitignore`).
- vitaGL is **vendored** in `vendor/vitaGL` and built with `SOFTFP_ABI=1` (`CMakeLists.txt`). Do not use
  VitaSDK's prebuilt `libvitaGL.a`.

### Build Commands

```bash
# Initialize a new iOS port directly from an IPA file (command used for this port):
psvita-toolkit init --ipa /path/to/game.ipa

# Validate LiveArea assets:
psvita-toolkit livearea validate

# Build vitaGL with SoftFP ABI support:
cd vendor/vitaGL && ./build_vitagl.sh

# Configure and compile the VPK:
cmake -B build
cmake --build build
```

This produces `build/bbdeluxe2.vpk`. Day-to-day build and deploy use **psvita-port-toolkit**
(`psvita-toolkit build --preset debug`).

### Technical Notes: iOS on PS Vita ABI Rules

1. **`r9` as a scratch register**: in Apple's Darwin ARMv6/v7 ABI, `r9` is a scratch register; in the AAPCS
   (VitaSDK/newlib) it is callee-saved or reserved. The loader is compiled with `-ffixed-r9`, and every
   transfer into the game binary goes through `call_guest` / `call_guest6` in `source/asm.S`.
2. **SoftFP calling convention**: iOS 32-bit binaries pass floats in integer registers (`r0..r3`), so
   `vitaGL` must be compiled with `SOFTFP_ABI=1`.
3. **4-byte stack alignment**: iOS code enforces 4-byte alignment, while newlib (`printf`, `malloc`, math)
   expects 8-byte AAPCS alignment. C callbacks from the game enter through `ml_align_call`.
4. **FairPlay DRM**: the Mach-O executable must be fully decrypted (`cryptid = 0`). Binaries dumped from an
   encrypted package crash with a Data Abort when loaded.

---

## 📁 Project Structure

- `source/`: loader and runtime — `macho.c` (Mach-O loader), `asm.S` (guest call glue, `ml_align_call`),
  `objc.c` (Objective-C dispatch), `foundation.c`, `uikit.c`, `gles.c` (GLES → vitaGL, virtual FBO),
  `openal.c`, `audio.c`, `coreaudio.c`, `movie.c`, `input.c`, `darwin.c` / `darwin_printf.c`, `cgbi.c`
  (CgBI PNG decoder), `ios5.c`, `options.c` (SELECT + START menu), `log.c`.
- `source/port_config.h` and `source/patch.c`: per-game settings and hooks.
- `tools/`: `ios_prep.py` (Mach-O analysis → `rebase.bin` + `binds.bin`), `macho_prep.py`, `annotate.py`
  (disassembly), `cgbi_check.py`, `printf_check.py`, `stage_data.sh`, `deploy_data.py` (FTP), `sync_runtime.sh`,
  `controls.example.txt`.
- `vendor/vitaGL/`: vitaGL built from source (softfp).
- `decompiled/`: local Mach-O dumps (frameworks, ObjC classes, symbols, imports); not committed.
- `docs/macho_report.txt`: Mach-O report.
- `extras/livearea/`: LiveArea assets — `icon0.png` (128x128), `pic0.png` (960x544), `startup.png`
  (280x158), `bg0.png` (840x500), `template.xml`. They are copied into `sce_sys/` by `vita_create_vpk`.
- `PORTING_PLAN.md`: living plan — phases, crash triage and known risks.
- `port_progress.md`: development log.

---

## 📜 Disclaimer

**Block Breaker Deluxe 2** is a trademark of Gameloft. The work presented in this repository is not "official"
or produced or sanctioned by Gameloft or any other trademark owner mentioned in this repository.

This software does not contain the original code, executables, assets, or other non-redistributable parts of
the original game product. The authors of this work do not promote or condone piracy in any way. To launch and
play the game on their PS Vita device, users must possess their own legally obtained copy of the game.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Gameloft**: Original developers of Block Breaker Deluxe 2 and the `7CEngine` engine family.
- **Rinnegatamante**: For [`vitaGL`](https://github.com/Rinnegatamante/vitaGL), [`soloader-boilerplate`](https://github.com/Rinnegatamante/soloader-boilerplate) and continued support to the PS Vita porting scene.
- **TheFloW**: For `kubridge` and foundational techniques for loading executables on PS Vita.
- **Inotia 2 port** ([`Inotia2-vita`](https://github.com/MetalSyntax/Inotia2-vita)): the Mach-O loader architecture this port builds on.
- **Vita Community**: To all developers and enthusiasts in the PS Vita homebrew community.

---

## 📄 License

No `LICENSE` file is present in this repository. <!-- TODO: add a LICENSE file and state the loader license. -->
