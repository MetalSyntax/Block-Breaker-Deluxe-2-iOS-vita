# Block Breaker Deluxe 2 (iOS) → PS Vita

> Port plan (psvita-toolkit `init --ipa`, 2026-11-24). Source: iOS IPA, 32-bit Mach-O, loaded on the Vita by
> our own Mach-O loader + Objective-C runtime shared by the iOS ports (master copy in
> `Asphalt-Audi-RS3-iOS-vita/source`, synced with `tools/sync_runtime.sh`).
>
> **For AI agents:** source of truth for this port. Tick `[x]` for console items only with evidence
> (log line, dump, commit). Never record an engine fact without symbol/disassembly evidence. Keep in English.
> This is NOT an Android port: no `.so`, no JNI. One console bug per run, guided by `logs/bbdeluxe2_NNN.log`.
> Never Vita3K / hosttest: real console only.

## 0. Game

| | |
|---|---|
| IPA | `Block Breaker Deluxe 2.ipa` (v1.1.7, MinimumOSVersion 2.2.1) |
| Executable | `BBD2` — armv6, mostly **Thumb-1** (1145 Thumb functions, 1773 symbols), non-PIC, FairPlay cryptid 0 |
| TITLEID / slug | `PSVBBD002` / `bbdeluxe2` |
| Engine | Gameloft in-house C++ (2009, same family as Block Breaker 3; `7CEngine`, files `plate.3ds`, packs `s*`, `sba*`, `slevel*`). ObjC: `BBD2App` (delegate), `EAGLView`, IGP/Reachability. |
| Boot path | No MainWindow nib: `UIApplicationMain` with delegate class `BBD2App` creating its own `UIWindow` + `EAGLView`. |
| Audio | SFX through OpenAL (`alGenBuffers/alGenSources`); music `media/BGM/*.m4a` via AudioFile/AudioQueue (converted to `.ogg` by `stage_data.sh`). |
| Video | `MPMoviePlayerController` imported (Gameloft logo/intro if present) → `movie.c`. |
| Controls | Touch (paddle drag) + `UIAccelerometer` (tilt mode) → left stick (`PORT_ACCEL_FROM_STICK`); `controls.txt` for buttons. |
| Drawable rotation | 0 (portrait, like Block Breaker 3; Info.plist has no orientation) — `PORT_2D 1` enables the pixel filter |

## 1. Architecture

Same runtime as the other iOS ports (see `Asphalt-Audi-RS3-iOS-vita/PORTING_PLAN.md` §1): `tools/ios_prep.py`
(Mach-O analysis → `rebase.bin` + `binds.bin`), `source/macho.c` (maps segments at `vmaddr + 0x98000000`),
`asm.S` (`call_guest*`, `objc_msgSend*`), `objc.c`, `foundation.c`, `uikit.c`, `gles.c` (GLES1/2 → vitaGL),
`openal.c`, `audio.c` (AudioFile/AudioQueue over `.ogg`), `coreaudio.c` (RemoteIO + AUGraph mixer),
`ios5.c`, `darwin.c`, `movie.c`, `options.c` (SELECT+START menu). Per-game files: `source/port_config.h`, `source/patch.c`.

## 2. Phases

### Phase 1: Repo, tools, inventory — DONE (2026-11-24)
- [x] `psvita-toolkit init --ipa` (scaffold commit), `.gitignore` anti-DMCA (+ `/decompiled/`, `binds.bin`).
- [x] Executable decrypted (cryptid 0); arch and engine identified (section 0).
- [x] `decompiled/macho/` dumps (frameworks, ObjC classes, symbols, imports).
- [x] `tools/ios_prep.py`: `rebase.bin` 3325 words, `binds.bin` 354 slots / 251 symbols (clásico sin relocs (heurístico + estructural)). `__text` coverage 154.3%, 1756 code literals, 0 jump-table words, 625 rejected candidates (`DUDA` in `report.txt`).
- [x] Import coverage: every import resolves to an implementation, an auto-generated empty class, a synthesized NSString constant, or a logged `unimpl` stub.

### Phase 2: Loader + runtime + build — DONE (2026-11-24, offline)
- [x] Runtime synced from the master; `psvita-toolkit build --preset debug` → `build/bbdeluxe2.vpk`.
- [x] `tools/stage_data.sh` → `ux0_data/bbdeluxe2/` (bundle, tables, nib, controls, music `.ogg`).
- [x] `tools/deploy_data.py` (FTP, IP 192.168.3.15) ready.

### Phase 3: First console boot (GATE: log reaches the delegate) — CONSOLE
- [ ] Install VPK + `python3 -I tools/deploy_data.py`; run; pull logs with `--logs`.
- [ ] Log shows `Mach-O: imagen ...`, `rebase`, `binds`, `objc: N clases del juego`, `inicializadores`.
- [ ] `main() del juego` → `UIApplicationMain(...)` → delegate → `applicationDidFinishLaunching: volvió`.
- [ ] Crash before that → PC − 0x98000000 in `otool -tV`; data address < 0x02000000 = **missed rebase** (section 3).

### Phase 4: Graphics (GATE: first frame) — CONSOLE
- [ ] `renderbufferStorage:fromDrawable:` and periodic `vivo: N frames` in the log.
- [ ] Orientation correct (SELECT+START menu → rotation; then hard-code `PORT_ROTATION`).
- [ ] Textures (PVRTC / PNG-CgBI) and geometry correct.

### Phase 5: Input — CONSOLE
- [ ] Touch reaches `touchesBegan/Moved/Ended`; `controls.txt` calibrated; accelerometer axis/sign if used.

### Phase 6: Audio / video — CONSOLE
- [ ] SFX and music audible and looping; intro videos skipped or played without hanging.

### Phase 7: Saves, language, stability — CONSOLE
- [ ] Saves in `ux0:data/bbdeluxe2/Documents` survive restarts; Vita language picked; 30-min session without crash.

### Phase 8: Release
- [ ] LiveArea assets, README (psvita-readme skill), release VPK.

## 3. Crash triage (iOS specifics)

1. `python3 -I tools/deploy_data.py --logs` → newest `logs/bbdeluxe2_NNN.log` (+ `.psp2dmp`).
2. PC ≥ 0x98000000 → game code at PC − 0x98000000 (`otool -tV ux0_data/bbdeluxe2/game_app/BBD2`).
3. Data abort at an address < 0x02000000 → pointer **not** rebased: find it in `ux0_data/bbdeluxe2/report.txt` (`DUDA`), fix the rule in `tools/ios_prep.py` (master first), re-run `tools/stage_data.sh`, redeploy `rebase.bin`.
4. Garbage ≈ 0x98xxxxxx where a number was expected → false-positive rebase.
5. `objc: -[X sel] sin implementar` / `unimpl: _foo` → implement in the master runtime and `tools/sync_runtime.sh`.

## 4. Known risks
- Thumb-1 code base: literal-pool classification in `ios_prep.py` validated mainly on ARM binaries; check first crashes against `report.txt` (`DUDA`).
- Portrait game on a landscape screen: centered 320x480 image; consider BB3's presentation options.
