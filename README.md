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
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Playable%20%28beta%20v0.1%29-yellow.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-status--playability">Status & Playability</a> •
  <a href="#-features">Features</a> •
  <a href="#-prerequisites">How to install</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">How to compile</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

An unofficial, native **iOS-to-PS Vita wrapper port** of *Block Breaker Deluxe 2* (iOS v1.1.7, MinimumOSVersion 2.2.1, originally developed and published by **Gameloft** on their in-house `7CEngine`). There is no Android `.so` and no JNI here: this port ships its own **Mach-O loader** and **Objective-C runtime** that map the official armv6/Thumb-1 iOS executable (`BBD2`, from the 1.1.7 IPA) into PS Vita RAM at `0x98000000`, apply offline rebase and import tables, and replace the Apple frameworks it uses (Foundation, UIKit, OpenGL ES, OpenAL, CoreAudio/AudioToolbox, MediaPlayer) with native implementations on top of [**vitaGL**](https://github.com/Rinnegatamante/vitaGL), **OpenAL**, and the Vita system libraries.

---

## 🎨 LiveArea

<table>
  <tr>
    <th align="center">Icon (<code>icon0.png</code>)</th>
    <th align="center">Startup (<code>startup.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/icon0.png" alt="Block Breaker Deluxe 2 LiveArea Icon" width="128"></td>
    <td align="center"><img src="extras/livearea/startup.png" alt="Block Breaker Deluxe 2 LiveArea Startup" width="280"></td>
  </tr>
  <tr>
    <th align="center">Background (<code>bg0.png</code>)</th>
    <th align="center">Banner (<code>pic0.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/bg0.png" alt="Block Breaker Deluxe 2 LiveArea Background" width="420"></td>
    <td align="center"><img src="extras/livearea/pic0.png" alt="Block Breaker Deluxe 2 LiveArea Banner" width="420"></td>
  </tr>
</table>

---

## 🎮 Status & Playability

**Status: Playable (beta v0.1)**

On physical PS Vita hardware (`logs/bbdeluxe2_006.log`), the game boots through `UIApplicationMain` → `BBD2App`, renders the title screen and world map, enters active brick-breaking gameplay, completes a level, and returns to the menus cleanly (2,030+ frames presented, 108,646 draw calls). Background music via AudioQueue is still unimplemented in this build.

- [x] **Mach-O loader & ObjC runtime**: maps `BBD2` (`0x00001000`–`0x00062000` → `0x98001000`, `TEXT 0x59000` bytes, entry `0x00002000`, `main()` at `0x00049E71`) with `3,390` rebase words, `354` bind slots, `16` CFStrings, and `5` game Objective-C classes (`86` classes total). *Verified on console.*
- [x] **Graphics**: OpenGL ES 1.1 → **vitaGL** (`SOFTFP_ABI=1`). Renders a 320×480 portrait framebuffer (`PORT_ROTATION=0`, `PORT_2D=1`) scaled to 960×544 with sharp bilinear filtering (`320x480 x2`) and side bars by default; full-screen stretch, pixel/bilinear filters, MSAA, and rotation are available in the Select + Start options menu. *Verified on console.*
- [x] **Touch & Controls**: front touchscreen input works in menus, map navigation, and paddle control (`EAGLView` touch events confirmed in `logs/bbdeluxe2_006.log`); `controls.txt` button bindings and `UIAccelerometer` left-stick tilt (`PORT_ACCEL_FROM_STICK=1`) are wired up. *Touchscreen verified on console.*
- [x] **Saves**: `ux0:data/bbdeluxe2/Documents/BBD2.sav` reads and writes cleanly after patching the unaligned `LDM`/`STM` loops in `SaveWrite` (`0x1519E`) and `SaveRead` (`0x15526`) via `source/patch.c`. *Verified on console.*
- [x] **Performance**: runs at ~30 fps in gameplay (`26.5`–`30.4 fps`, `32.9`–`37.7 ms/frame` in `logs/bbdeluxe2_006.log`) with Vita clocks set to `444 / 222 / 222 / 166 MHz` (`-O3` build); drops briefly (`4.6`–`7.4 fps`) during pack/texture loading. *Verified on console.*
- [ ] **Audio**: OpenAL initializes and loads `.wav` SFX/VFX (`media/SFX/*.wav`, `media/VFX/*.wav`), and `AudioFile` decodes converted `.ogg` BGM tracks (`44100 Hz`, stereo), but `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in v0.1 (`unimpl` in `logs/bbdeluxe2_006.log`), so background music does not play.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | ✅ | Title screen, world map, active level gameplay, and level completion verified on console |
| Graphics / renderer | ✅ | vitaGL GLES 1.1, 320×480 portrait scaled to 960×544 (`sharp` bilinear by default) |
| Sound effects (SFX/VFX) | 🧪 | OpenAL initialized and loads `media/SFX/*.wav` and `media/VFX/*.wav`; playback not separately confirmed |
| Background music (BGM) | ❌ | `AudioFile` opens converted `.ogg` tracks, but `_AudioQueueStart` / `_AudioQueueStop` are unimplemented |
| Touch screen | ✅ | Front touchscreen verified across menus, map, and gameplay |
| Physical buttons & stick | 🧪 | `controls.txt` maps Left Stick, Cross, Circle, and Start; not separately confirmed on console |
| Options / remapping menu | 🧪 | Select + Start menu (`options.c`) saves `options.txt` and `controls.txt`; not separately confirmed |
| Save data | ✅ | Reads and writes `ux0:data/bbdeluxe2/Documents/BBD2.sav` without crashing |
| Performance | ✅ | ~30 fps (`26.5`–`30.4 fps`) in gameplay on physical hardware |
| Native trophies | ❌ | Not implemented |
| Online / IGP / Reachability | ➖ | `SCNetworkReachability` is stubbed offline (`source/foundation.c`) |
| PS TV | 🧪 | Targeted by the build; not separately tested on PS TV hardware |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable`

---

## 📜 Disclaimer

**Block Breaker Deluxe 2** is a registered trademark of **Gameloft**. The work presented in this repository is unofficial and is not produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not promote or condone piracy in any way. To play, you must provide your own legally obtained, **decrypted** copy of the iOS `.ipa`.

---

## 📋 Prerequisites

1. **CFW & Plugins**: PS Vita on Custom Firmware (**Enso 3.60 / 3.65** recommended) with [**kubridge**](https://github.com/bythos14/kubridge) under `*KERNEL` in `ur0:tai/config.txt`:
   ```ini
   *KERNEL
   ur0:tai/kubridge.skprx
   ```
2. **Shader Compiler**: `libshacccg.suprx` must be in `ur0:data/` (extract it with [**ShaRKBR33D**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest)).
3. **Game Files**: a decrypted **Block Breaker Deluxe 2 v1.1.7** iOS `.ipa` (`cryptid 0`). Open it as a ZIP, extract `Payload/BBD2.app/`, and run `tools/stage_data.sh` on a PC (see [Building from Source](#-building-from-source)): it generates `rebase.bin` and `binds.bin` from `BBD2`, stages `controls.txt`, and converts `media/BGM/*.m4a` music to `.ogg` (requires `ffmpeg`).

---

## 📦 Installation

1. **Copy to the Vita** (`ux0:data/bbdeluxe2/`):
   ```text
   ux0:data/bbdeluxe2/
   ├── game_app/      <- Payload/BBD2.app/ contents (BBD2 executable, packs, converted .ogg music)
   ├── rebase.bin     <- Rebase table generated by tools/ios_prep.py
   ├── binds.bin      <- Import table generated by tools/ios_prep.py
   ├── nibs/          <- Created by stage_data.sh (empty; BBD2 creates its window in code)
   ├── controls.txt   <- Button -> touch mapping, editable without recompiling
   ├── options.txt    <- Created automatically by the Select + Start options menu
   ├── Documents/     <- Created automatically — your save games (Documents/BBD2.sav)
   └── logs/          <- Created automatically — bbdeluxe2_NNN.log, one per run
   ```
2. **Install VPK**: install `bbdeluxe2.vpk` (Title ID `PSVBBD002`, version `01.00`) with VitaShell.

---

## 🎯 Controls

Physical buttons are translated into touches at the coordinates in `ux0:data/bbdeluxe2/controls.txt` (320×480 portrait layout, origin top-left). Edit it over FTP or remap bindings from the **Select + Start** menu.

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Menu navigation and paddle drag | ✅ Working |
| **Left Stick / D-Pad** | Virtual touch pad at `(160, 420)`, radius `140` (`STICK 160 420 140`) / tilt (`UIAccelerometer`) | 🧪 Not confirmed |
| **Cross (✖)** | Touch at `(160, 420)` — Launch / Fire | 🧪 Not confirmed |
| **Circle (●)** | Touch at `(160, 420)` — Action (alt) | 🧪 Not confirmed |
| **Start** | Touch at `(308, 31)` — Pause | 🧪 Not confirmed |
| **Select + Start** | Opens video options & button remapping menu (`options.c`) | 🧪 Not confirmed |

> [!TIP]
> Up to 8 button bindings can be configured in `controls.txt` (`CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`, `SELECT`, `UP`, `DOWN`, `LEFT`, `RIGHT`, and rear touch quadrants `REAR_TL`, `REAR_TR`, `REAR_BL`, `REAR_BR`).

### Options Menu (Select + Start)

Hold **Select + Start** in game to open the options panel (`options.c`). **Up/Down** moves between rows, **Left/Right** or **Cross** changes the value, **Circle** or **Start** saves to `ux0:data/bbdeluxe2/options.txt` and closes.

| Row | Values | Notes |
| :--- | :--- | :--- |
| **Screen size** | ORIGINAL ASPECT · FULL SCREEN | Default: original aspect (side bars on 960×544). Full screen stretches to 960×544. |
| **Screen filter** | BILINEAR (SMOOTH) · SHARP BILINEAR · PIXEL (NEAREST) | Default: `sharp` (`PORT_2D=1` enables `pixel`). |
| **Anti-aliasing (MSAA)** | OFF · 2X · 4X | Applies after restarting the game. |
| **Rotation** | NONE · LANDSCAPE RIGHT · LANDSCAPE LEFT | Default: `0` (NONE, portrait). |
| **On-screen buttons** | HIDDEN (STILL WORK) · SHOWN | Stored as `hud=0\|1`. |
| **Steering (stick/d-pad)** | TILT + TOUCH SIDES · TILT ONLY · TOUCH SIDES ONLY | Stored as `steer=0\|1\|2`. |
| **iPhone profile** | IPHONE 2G · 3G · IPOD 2G · IPHONE 3GS · IPOD 3G | Default: `iPhone2,1`; applies after restart. |

---

## 🖥️ Display Modes & Limitations

| Mode | How to hold the console | Image | Borders |
| :--- | :--- | :--- | :--- |
| **Original Aspect (Default)** | Normal landscape | 320×480 portrait image scaled to **362×544** | Left and right black side bars on the 960×544 screen |
| **Full Screen (`stretch=1`)** | Normal landscape | Stretched to **960×544** | None (distorts portrait 2:3 aspect ratio) |
| **Landscape Left / Right (`rotation=1\|2`)** | Rotated 90° | Rotated 480×320 logical area (`816×544` aspect-preserved or `960×544` stretched) | Side bars in Original Aspect |

---

## 🐛 Known Issues

- **Background music silent**: `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in v0.1 (`unimpl` logged in `logs/bbdeluxe2_006.log`), so `media/BGM/*.ogg` tracks do not play yet.
- **Inputs & audio playback partially unconfirmed**: touchscreen, saves, and 30 fps gameplay are verified in `logs/bbdeluxe2_006.log`, while `controls.txt` physical buttons, left-stick tilt, Select + Start menu interaction, and OpenAL SFX output have not yet been separately confirmed in a console test report.
- **Portrait layout**: the original game renders a 320×480 portrait frame, leaving black side bars on the Vita's 960×544 screen unless stretched.
- **Online features disabled**: `SCNetworkReachability` is stubbed offline (`source/foundation.c`), so online/IGP features are bypassed by design.
- **Logs & crash dumps**: runtime logs are written to `ux0:data/bbdeluxe2/logs/bbdeluxe2_NNN.log`; system crash dumps (`.psp2dmp`) are written to `ux0:data/` (not inside the game folder).

---

## 🔨 Building from Source

### Prerequisites

- [**VitaSDK**](https://vitasdk.org/) (`$VITASDK`, softfp) with `vitashark`, `openal`, `vorbisfile`, `vorbis`, `ogg`, `freetype`, `png16`, `zlib`, `bz2`, `mathneon`, and `kubridge`. `vitaGL` is vendored in `vendor/vitaGL/` and built automatically by `CMakeLists.txt` with `SOFTFP_ABI=1`.
- CMake 3.14+, Make, Python 3 (for the tools), and `ffmpeg` (for `.m4a` → `.ogg` conversion).
- A decrypted `Payload/BBD2.app` folder, linked as `game_app` in the repository root (never committed).

### Compilation Commands

```bash
git clone https://github.com/MetalSyntax/Block-Breaker-Deluxe-2-iOS-vita.git
cd Block-Breaker-Deluxe-2-iOS-vita
ln -s /path/to/Payload/BBD2.app game_app

# Stage console data into ux0_data/bbdeluxe2/
# (copies the bundle, generates rebase.bin & binds.bin, converts music to .ogg)
tools/stage_data.sh

# Build eboot.bin / bbdeluxe2.vpk
export VITASDK=$HOME/vitasdk
cmake -S . -B build
cmake --build build
```

You can also use `psvita-toolkit build --preset debug` for day-to-day builds (`CMakeLists.txt` keeps `-O3 -g` enabled in Debug so the Mach-O/ObjC runtime runs at full speed).

### Deploy & Debug

```bash
python3 -I tools/deploy_data.py          # upload ux0_data/bbdeluxe2/ via VitaShell FTP
python3 -I tools/deploy_data.py --logs   # fetch logs and .psp2dmp crash dumps into ./logs/
```

A crash PC `>= 0x98000000` maps to `PC - 0x98000000` in the `BBD2` Mach-O executable and can be inspected with `python3 -I tools/annotate.py ux0_data/bbdeluxe2/game_app/BBD2 <symbol>` or `otool -tV`. A data abort below `0x02000000` indicates a missing rebase (check `ux0_data/bbdeluxe2/report.txt`). Architecture and progress notes: [`PORTING_PLAN.md`](PORTING_PLAN.md).

---

## 📁 Project Structure

- `source/`: Mach-O loader (`macho.c`), ARM/Thumb call glue (`asm.S`), Objective-C & UIKit runtime (`objc.c`, `foundation.c`, `uikit.c`), vitaGL renderer (`gles.c`), audio/video (`openal.c`, `audio.c`, `coreaudio.c`, `movie.c`), input & options (`input.c`, `options.c`), `BBD2` settings & hooks (`port_config.h`, `patch.c`).
- `tools/`: `stage_data.sh`, `ios_prep.py` (Mach-O analysis → `rebase.bin` + `binds.bin`), `deploy_data.py` (FTP upload / log fetch), `annotate.py`, `macho_prep.py`, `nib_prep.py`, `sync_runtime.sh`.
- `vendor/vitaGL/`: vendored vitaGL built from source (`SOFTFP_ABI=1`).
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `bg0.png`, `startup.png`, `template.xml`).
- `PORTING_PLAN.md`: architecture and phase checklist. `port_progress.md`: development notes.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Block Breaker Deluxe 2** is intellectual property of **Gameloft**, built on their `7CEngine`.
- **vitaGL** graphics library by [Rinnegatamante](https://github.com/Rinnegatamante/vitaGL).
- **kubridge** plugin by [Bythos](https://github.com/bythos14/kubridge).
- **OpenAL**, **libvorbis** / **libogg**, **FreeType**, **libpng**, **zlib**, and **bzip2** projects.
- **iOS Mach-O loader** based on [`ios-loader-boilerplate`](https://github.com/MetalSyntax/ios-loader-boilerplate) and [`Inotia2-vita`](https://github.com/MetalSyntax/Inotia2-vita), with shared runtime components from [`Asphalt-Audi-RS3-iOS-vita`](https://github.com/MetalSyntax/Asphalt-Audi-RS3-iOS-vita) and [`PES-2011-iOS-vita`](https://github.com/MetalSyntax/PES-2011-iOS-vita).
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

No `LICENSE` file is currently included in this repository. The shared Mach-O loader base originates from MIT-licensed iOS loader work; original game binaries and assets are never distributed with this project.
