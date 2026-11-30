# Block Breaker Deluxe 2 (PS Vita) — Beta Release v0.1

First public beta build of the native iOS-to-PS Vita wrapper port of *Block Breaker Deluxe 2* (iOS v1.1.7, Gameloft). On real PS Vita hardware, the game boots through `BBD2App`, displays the title screen and world map, runs active brick-breaking gameplay at ~30 fps, saves progress to `BBD2.sav`, and returns to menus cleanly; background music via AudioQueue is not implemented yet.

## 📦 Release Package Contents

- **`bbdeluxe2.vpk`** — the Mach-O loader and runtime (Title ID `PSVBBD002`, `param.sfo` version `01.00`), including LiveArea assets. Contains no original game code or assets.
- **`rebase.bin`** — relocation table for the 1.1.7 `BBD2` executable (`3,390` words loaded in the v0.1 console build).
- **`binds.bin`** — import bind table (`354` slots / `251` symbols) for the Apple frameworks used by `BBD2`.
- **`controls.txt`** — default button → touch mapping for the 320×480 portrait layout (editable without recompiling).

## 🛠️ What are rebase.bin and binds.bin?

The loader maps the armv6/Thumb-1 iOS executable into PS Vita memory at a fixed slide (`0x98000000`). `rebase.bin` lists every word holding an absolute address that must be shifted by that slide, and `binds.bin` lists the slots imported from Apple frameworks. Both files are generated directly from your own `BBD2` binary by `tools/ios_prep.py` (invoked by `tools/stage_data.sh`); the attached copies match the v1.1.7 IPA.

## 🚀 Player Installation Guide

1. **Requirements**: PS Vita on Enso 3.60/3.65 (or HENkaku), `kubridge.skprx` under `*KERNEL` in `ur0:tai/config.txt`, and `libshacccg.suprx` in `ur0:data/`.
2. **Game files**: a decrypted *Block Breaker Deluxe 2* **v1.1.7** IPA (`cryptid 0`). With Python 3 and `ffmpeg` (for `.m4a` → `.ogg` conversion), clone the repo, extract `Payload/BBD2.app/`, link it as `game_app`, and run:
   ```bash
   tools/stage_data.sh
   ```
   This stages `ux0_data/bbdeluxe2/` with `game_app/`, `rebase.bin`, `binds.bin`, `nibs/`, `controls.txt`, and converted `.ogg` music files.
3. **Copy** `ux0_data/bbdeluxe2/` to `ux0:data/bbdeluxe2/` on your PS Vita.
4. **Install** `bbdeluxe2.vpk` with VitaShell and launch from LiveArea.
5. **Options**: hold **Select + Start** in game to adjust screen size, filter (`sharp` / `bilinear` / `pixel`), MSAA, rotation, and button bindings (saved to `options.txt` and `controls.txt`).

## 🎮 Controls

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Menu navigation and paddle drag | ✅ Working |
| **Left Stick / D-Pad** | Virtual touch pad at `(160, 420)`, radius `140` (`STICK 160 420 140`) / tilt (`UIAccelerometer`) | 🧪 Not confirmed |
| **Cross (✖)** | Touch at `(160, 420)` — Launch / Fire | 🧪 Not confirmed |
| **Circle (●)** | Touch at `(160, 420)` — Action (alt) | 🧪 Not confirmed |
| **Start** | Touch at `(308, 31)` — Pause | 🧪 Not confirmed |
| **Select + Start** | Opens video options & button remapping menu (`options.c`) | 🧪 Not confirmed |

## 📋 Changelog (v0.1)

- **Save system (`source/patch.c`)**: `SaveWrite` (`0x1519E`) and `SaveRead` (`0x15526`) copied `0x1C8` bytes using unaligned `LDM`/`STM` loops that trigger Data Aborts on Cortex-A9 → patched at load time to byte-by-byte `ldrb`/`strb` loops; `Documents/BBD2.sav` now reads and writes cleanly on console.
- **Thumb-1 jump tables & PIC literals (`tools/ios_prep.py`)**: Thumb-1 inline switch helpers (`___switch8`, `___switchu8`, `___switch16`, `___switch32`) and Thumb `add rX, pc` / high-register struct offsets were missed during static analysis → added switch-table traversal and Thumb operand rules so code literals are rebased accurately.
- **OpenGL ES VBO guards (`source/gles.c`)**: unbound or zero-sized buffer calls (e.g., `glBufferData` with no VBO bound) caused invalid operations → added `bound_buffer_for` validation across `glBufferData`, `glBufferSubData`, `glBindBuffer`, `glDeleteBuffers`, `glMapBuffer`, and `glGetBufferParameteriv`.
- **32-bit `sprintf` wrap (`source/darwin_printf.c`)**: `sprintf` passes `INT_MAX` as size, which could wrap 32-bit pointer arithmetic for buffers in `0x98xxxxxx` → clamped remaining buffer room in `darwin_vformat`.
- **2D presentation & performance (`source/port_config.h`, `CMakeLists.txt`)**: configured 320×480 portrait rendering (`PORT_ROTATION=0`, `PORT_2D=1`, `PORT_ACCEL_FROM_STICK=1`, `PORT_GL_DIAG=0`) and forced `-O3` in Debug builds so the game holds ~30 fps on hardware.

## ⚠️ Known Issues

- **Background music silent**: `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in v0.1 (`unimpl` in `logs/bbdeluxe2_006.log`), so `media/BGM/*.ogg` tracks do not play.
- **Not separately confirmed on console yet**: `controls.txt` physical button bindings, left-stick tilt, Select + Start menu navigation, and OpenAL `.wav` SFX/VFX playback.
- **Portrait aspect ratio**: renders centered at 320×480 with black side bars on the 960×544 screen unless Full Screen is enabled.
- **Online features disabled**: `SCNetworkReachability` is stubbed offline (`source/foundation.c`).

Installation and build instructions: see [README.md](README.md).
