# Block Breaker Deluxe 2 — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/Block Breaker Deluxe 2.ipa" --name "Block Breaker Deluxe 2" --titleid PSVBBD002 --slug bbdeluxe2 --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `BBD2`: armv6, mostly **Thumb-1** (1145 Thumb functions, 1773 symbols), non-PIC, cryptid 0. MinimumOSVersion 2.2.1.
- Motor: Gameloft in-house C++ (2009, same family as Block Breaker 3; `7CEngine`, files `plate.3ds`, packs `s*`, `sba*`, `slevel*`). ObjC: `BBD2App` (delegate), `EAGLView`, IGP/Reachability.
- Arranque: No MainWindow nib: `UIApplicationMain` with delegate class `BBD2App` creating its own `UIWindow` + `EAGLView`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **3325** palabras, `binds.bin` **354** slots / 251 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 154.3%; 625 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Audio: SFX through OpenAL (`alGenBuffers/alGenSources`); music `media/BGM/*.m4a` via AudioFile/AudioQueue (converted to `.ogg` by `stage_data.sh`).
- Video: `MPMoviePlayerController` imported (Gameloft logo/intro if present) → `movie.c`.
- Controles: Touch (paddle drag) + `UIAccelerometer` (tilt mode) → left stick (`PORT_ACCEL_FROM_STICK`); `controls.txt` for buttons.
- Rotación del drawable: 0 (portrait, like Block Breaker 3; Info.plist has no orientation) — `PORT_2D 1` enables the pixel filter
- Build OK: `psvita-toolkit build --preset debug` → `build/bbdeluxe2.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/bbdeluxe2/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/bbdeluxe2.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/bbdeluxe2/` → `ux0:data/bbdeluxe2/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/bbdeluxe2_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/bbdeluxe2/controls.txt` por FTP.

### Riesgos conocidos
- Thumb-1 code base: literal-pool classification in `ios_prep.py` validated mainly on ARM binaries; check first crashes against `report.txt` (`DUDA`).
- Portrait game on a landscape screen: centered 320x480 image; consider BB3's presentation options.
