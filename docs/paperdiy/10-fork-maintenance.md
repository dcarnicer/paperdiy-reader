# 10 — Mantener el fork

Este repo es un fork downstream de CrossPoint. La regla es simple: **el motor
se sigue de upstream; el hardware y la UX PaperDIY viven en nuestro fork**.

Última sincronización: CrossPoint `665c2ec2` / FreeInk SDK `f588436f`
(17/12/2026).

## Ramas y remotos

| Rama | Qué es |
|---|---|
| `main` | Espejo local de `upstream/develop` (sin cambios nuestros) |
| `paperdiy` | Nuestro fork: `main` + FreeInk SDK vendorizado + port + docs |
| `sdk-baseline` | Rama local con el SDK pristine del pin, solo para generar `sdk.patch` |

`paperdiy-next` es una rama temporal que crea `scripts/sync-upstream.sh` para
preparar el siguiente sync; no se conserva entre sincronizaciones. El historial
anterior a la reestructuración queda archivado en el tag
`archive/pre-restructure-2026-10-28`.

Remotos:

```bash
git remote -v
# upstream  https://github.com/crosspoint-reader/crosspoint-reader.git
```

`main` sigue a `upstream/develop`. `paperdiy` es la rama de trabajo.

## Por qué el SDK está vendorizado

Upstream tiene `freeink-sdk` como submódulo. Para que el fork se clone y
componga sin depender de un commit de submódulo, `paperdiy` lo vendoriza como
archivos normales. Es la divergencia estructural principal; el pin de expat
2.10.0 es la otra dependencia vendorizada que el fork mantiene por su cuenta.

Ventaja: `make build` funciona en cualquier clon.
Coste: al actualizar upstream hay que re-vendorizar el SDK y reaplicar
`patches/sdk.patch`.

## Actualizar desde upstream

### Comprobación

```bash
git fetch upstream --prune
git log --oneline main..upstream/develop
```

### Comprobación rutinaria (CrossPoint, SDK y M5)

```bash
make check-upstreams
```

`scripts/check_upstreams.py` es de solo lectura y revisa siempre las mismas
fuentes contra las bases de `scripts/upstreams.json`: CrossPoint, el pin del SDK
FreeInk y los repos de M5 de los que salieron componentes (M5GFX, M5PM1,
M5IOE1, M5PaperDIY-UserDemo, M5PaperS3-UserDemo, uiflow-micropython, M5Unified
y M5_Hardware). Clasifica ficheros nuevos, dependencias y posibles componentes;
no sincroniza nada. La primera ejecución clona esos repos en
`~/.cache/paperdiy-reader/upstream-check`, fuera del repositorio; las
siguientes reutilizan la caché.

La skill `upstream-sync` obliga a ejecutar este chequeo antes de responder a
una petición de actualización. Si se acepta un cambio de base, se actualiza a
mano en `scripts/upstreams.json`; el script no mueve las bases solo.

El pin de CrossPoint manda: no se vendorizan commits del `main` del SDK que
CrossPoint todavía no pinnea, ni se sube M5GFX de versión sin compilar y probar
en hardware.

### Actualización asistida

```bash
./scripts/sync-upstream.sh --apply
```

El script:

1. Actualiza `main` con `--ff-only`.
2. Crea `paperdiy-next` desde `main`.
3. Vendoriza el SDK del nuevo upstream.
4. Aplica `patches/sdk.patch` y `patches/firmware.patch` con `--3way`.
5. Copia docs, Makefile, scripts, workflows y los ficheros con edición del fork
   (`.agents/rules/release-versioning.md`, `lib/expat`, `test/firmware_version`,
   `test/test_release_license.py`, `test/test_battery_log.py`, las pruebas de
   los scripts del fork, `AGENTS.md`, `CLAUDE.md`, `.gitattributes`,
   `.gitignore`, `LICENSE`) desde `paperdiy`; añade las líneas
   downstream de `.agents/README.md` y los `CMakeLists` con
   `scripts/apply_downstream_overlay.py`, y apunta en `NOTICE` el commit de
   CrossPoint y el pin del SDK nuevos con `scripts/update_notice_pins.py`.
6. Deja el árbol listo e imprime el comando `make build`; la compilación es
   manual.

Si hay conflictos, el script se detiene para resolverlos a mano. No borra
`paperdiy`; la revisión y el cambio de rama son manuales. Si upstream toca
`lib/expat`, `.gitattributes`, `.gitignore`, `LICENSE` o `docs/file-formats.md`
(ficheros compartidos que el overlay reemplaza), el script se detiene antes de
mergear: hay que reconciliar la edición del fork con la versión nueva en vez de
pisarla.

`scripts/apply_downstream_overlay.py` solo añade las líneas propias del fork en
`.agents/README.md`, `test/CMakeLists.txt` y
`test/koreader_xpath_resolver/CMakeLists.txt`. Valida todas las anclas antes de
escribir y falla sin tocar el árbol si upstream movió alguna. Los cambios en
`scripts/` (incluido el propio helper) y en `.agents/skills/upstream-sync`
tienen que estar ya en `paperdiy` antes de ejecutar el sync: el overlay los
restaura desde esa rama.

### Actualización manual

```bash
# debe estar vacío: si no, reconcilia el overlay del fork antes de seguir
git diff --stat main..upstream/develop -- lib/expat .gitattributes .gitignore LICENSE docs/file-formats.md

git checkout main
git merge --ff-only upstream/develop
git checkout -b paperdiy-next main

# vendorizar el SDK nuevo (sin .git)
git submodule update --init --recursive freeink-sdk
rm -rf /tmp/sdk-new && cp -R freeink-sdk /tmp/sdk-new
git rm -f freeink-sdk
mkdir -p freeink-sdk
# El SDK vendorizado puede traer un .gitignore que ignore tools/ del propio
# SDK. git add normal respeta los demás ignorados (cachés __pycache__,
# generados de las herramientas, IDE): copia sin ellos y vuelve a añadir solo
# los directorios tools/ versionados.
rsync -a --exclude='.git' --exclude='__pycache__' --exclude='*.pyc' --exclude='.DS_Store' /tmp/sdk-new/ freeink-sdk/
git add freeink-sdk
find freeink-sdk -type d -name tools -print0 | xargs -0 -r git add -f --

# aplicar el port
git apply --3way patches/sdk.patch
git apply --3way patches/firmware.patch

# docs/infra y ficheros enteros del fork
git checkout paperdiy -- README.md README.en.md README.ja.md README.zh-CN.md \
  CHANGELOG.md Makefile NOTICE LICENSE .gitignore .gitattributes hardware m5burner \
  .agents/rules/release-versioning.md .agents/skills/upstream-sync \
  lib/expat test/firmware_version test/test_release_license.py test/test_battery_log.py \
  test/test_pio_core_dir.py test/test_pio_lock.py test/test_flash_script.py \
  test/test_m5burner_packages_dir.py AGENTS.md CLAUDE.md \
  docs/file-formats.md docs/paperdiy docs/README.md docs/upstream scripts patches .github
rm -f ROADMAP.md SCOPE.md GOVERNANCE.md USER_GUIDE.md .gitmodules
rm -rf .github && git checkout paperdiy -- .github

# Líneas del fork en ficheros que upstream también edita. Falla si el ancla
# cambió, en vez de sustituir el fichero entero y perder cambios de upstream.
python3 scripts/apply_downstream_overlay.py

# NOTICE: commit de CrossPoint y pin del SDK del sync. El LICENSE de la release
# lee de aquí la revisión del SDK vendorizado.
python3 scripts/update_notice_pins.py

# Refrescar el snapshot de docs de upstream
for doc in README AGENTS GOVERNANCE ROADMAP USER_GUIDE; do
  git show main:"${doc}.md" > "docs/upstream/${doc}-crosspoint.md"
done

make build
```

Si el build y el smoke test de hardware pasan:

```bash
git diff paperdiy-next   # debe quedar vacío antes de regenerar parches
git checkout paperdiy
git merge --no-ff -X theirs paperdiy-next
git diff paperdiy-next   # debe quedar vacío tras el merge
```

`paperdiy-next` nace de `main` y lleva el port reaplicado como parche, no
comparte los commits downstream de `paperdiy`; por eso el merge no puede ser
`--ff-only`. Como `paperdiy-next` ya contiene el árbol final (upstream + port +
docs + SDK vendorizado), `-X theirs` resuelve los conflictos de SDK/parches a
favor del árbol nuevo; `git diff paperdiy-next` debe quedar vacío.

Después del merge hay que regenerar los parches contra las bases nuevas. El
`paperdiy-next` deja de coincidir con `paperdiy` solo por estos artefactos:

```bash
# sdk-baseline debe tener el SDK pristine del pin actual, sin cambios del port.
git diff sdk-baseline..paperdiy -- freeink-sdk > patches/sdk.patch
git diff main..paperdiy -- platformio.ini src lib/GfxRenderer lib/hal lib/JsonParser lib/I18n/translations > patches/firmware.patch
cat patches/sdk.patch patches/firmware.patch > patches/paperdiy-support.patch
git apply --check patches/sdk.patch   # sobre un worktree de sdk-baseline
git apply --check patches/firmware.patch  # sobre un worktree de main
```

Si `sdk-baseline` está desactualizada, recrearla desde el pin del submódulo
antes de generar el patch:

```bash
git checkout -B sdk-baseline main
rm -rf freeink-sdk  # el árbol vendorizado tapa el checkout del submódulo
git submodule update --init --recursive freeink-sdk
rm -rf /tmp/sdk-pristine && cp -R freeink-sdk /tmp/sdk-pristine
git rm -rf -q freeink-sdk
mkdir -p freeink-sdk && rsync -a --exclude='.git' --exclude='__pycache__' --exclude='*.pyc' --exclude='.DS_Store' /tmp/sdk-pristine/ freeink-sdk/
git add freeink-sdk
find freeink-sdk -type d -name tools -print0 | xargs -0 -r git add -f --
git commit -m "chore: vendor pristine SDK for patch baseline"
```

## Patches

| Patch | Base (destino) | Contenido |
|---|---|---|
| `patches/sdk.patch` | FreeInk SDK `f588436f` | perfil, BoardPaperDiy, PM1/I2C lock, InputManager, PowerManager, driver LGFX, batería |
| `patches/firmware.patch` | CrossPoint `665c2ec2` | env, settings, UI, board tag, OTA, GfxRenderer, HalGPIO, HalPowerManager, main, teclado de Ir a % en dos botones, batería |
| `patches/paperdiy-support.patch` | ambos | concatenación de los dos anteriores |

Orden de aplicación: `sdk.patch` y luego `firmware.patch`. Hasta regenerarlos
tras el merge, los parches del árbol siguen usando las bases del release
anterior.

### No reformatear el SDK vendorizado

`patches/sdk.patch` se genera como diff contra el SDK pristine de
`sdk-baseline`. No reformatees ni reordenes los archivos vendorizados
(`clang-format`, formato al guardar, saltos de línea o imports): ese ruido entra
en el parche, lo hincha y aumenta el riesgo de conflictos en el próximo
`git apply --3way`. Mantén los cambios limitados a hunks funcionales y regenera
el parche solo para esos hunks.

## PRs de upstream que llevamos

El fork puede llevar commits de PRs de upstream que aún no están fusionados. Al
regenerar `patches/` quedan mezclados con el port de PaperDIY, así que se
listan aquí para poder quitarlos cuando upstream los fusione.

| PR | Commits originales | Qué aporta |
|---|---|---|
| — | — | Ninguno desde el sync `7286c815` |

Los últimos que se llevaron fueron los de la Waveshare 3.97:
[CrossPoint #3386](https://github.com/crosspoint-reader/crosspoint-reader/pull/3386)
(fusionado en `f69b10dd`) y
[FreeInk SDK #218](https://github.com/Free-Ink/freeink-sdk/pull/218) (fusionado
en `7b6dff4`, dentro del pin `19a5bcce`). En el sync de `2.1.0-7` sus hunks se
quedaron con la versión de upstream, que trae cosas que el fork no llevaba:

- apaga los raíles tras los grises absolutos (ws397) y reconoce la escalera
  ADC de OnePage en `hasHorizontalKeys()`;
- en placas sin táctil y sin teclas Left/Right (PaperDIY y ws397) oculta
  «Remap front buttons» (`canRemapFront` en `SettingsActivity`) y, al cargar
  los ajustes, devuelve el mapeo de botones frontales al de fábrica
  (`validateFrontButtonMapping()`). En la PaperDIY ese remapeo no podía
  completarse: pide cuatro teclas frontales distintas y con A/B solo se
  generan Atrás y Confirmar.

Al fusionar una rama que añade commits de este tipo, regenera `patches/` en el
mismo momento: `sync-upstream.sh` reconstruye `paperdiy-next` desde esos
parches, y un sync con parches viejos perdería esos commits sin avisar.

Cuando upstream fusione uno de estos PRs: en el sync, quédate con la versión
de upstream de sus hunks, conserva solo los cambios propios y borra la fila de
la tabla.

### Retirada de la ws397

Decisión del 10/12/2026: el código de la ws397 ya es de upstream y el fork solo
mantenía sus imágenes hasta que upstream publicara una release estable con la
placa. Con CrossPoint `2.1.0` (asset `crosspoint-2.1.0-ws397.bin`) se cumplió
la condición: la release `2.1.0-9` del fork fue la última con imágenes `ws397`
y avisó a sus usuarios de que pasaran al firmware de upstream; después se
retiraron los envs propios `ws397`/`ws397-test`, el override de
`scripts/git_branch.py`, CI, los assets de release y la documentación. Upstream
sigue manteniendo la placa en sus propias releases; aún no incluye los arreglos
del fork para placas con solo teclas laterales (navegación OPDS y teclado de
Ir a %), que sus usuarios pierden al cambiar.

### Cambios propios sobre el port PaperDIY

- `BaseTheme::buttonHintsHidden()` excluye `DigitalTwoButton`, para que la
  PaperDIY conserve la fila de pistas. `OptionPopup` usa ese mismo criterio.
- CI: `build-paperdiy.yml` compila `paperdiy` y comprueba sus imágenes; la
  release publica las dos imágenes de la PaperDIY.
- OPDS en placas con solo teclas laterales y sin táctil (PaperDIY): bloque
  propio al principio de `OpdsBookBrowserActivity::handleCustomInput()` y
  etiquetas de página en `drawFooter()`; la rama de upstream que reserva las
  teclas laterales para las páginas del feed queda intacta. `CatalogActivity`
  abre la búsqueda cuando pulsar y soltar llegan juntos (dos botones).
- Hooks serie: desde CrossPoint #4683 (`CROSSPOINT_SERIAL_TEST_HOOKS`) los
  comandos `CMD:KEY`, `CMD:TAP` y `CMD:LIGHT` solo existen en builds de
  desarrollo. `paperdiy-test` los activa para el banco; `paperdiy` de
  producción solo lleva `CMD:SCREENSHOT` y `CMD:BATLOG`. Los alias `CMD:KEY:`
  del fork siguen bajo `PAPERDIY_SERIAL_TEST`. Upstream #2832 añade `CMD:WIFI`
  (servidor web de depuración) dentro de los mismos hooks; mientras está
  activo, la placa no se duerme por inactividad.

## Release `2.1.0-10` (17/12/2026)

Sincronización con CrossPoint `665c2ec2` (5 commits desde `ebccd997`) y
FreeInk SDK `f588436f` (pin sin cambios). Mantiene CrossPoint `2.1.0`. Es la
primera release solo PaperDIY: retira la ws397 del fork tras la `2.1.0-9`.

- Upstream: el 100 % solo se muestra al final del libro (#4552; `section.bin`
  sube a v81 y cada capítulo se repagina una vez), reintento del escaneo Wi-Fi
  rechazado (#4752), timeout completo de 15 s en la primera auto-conexión Wi-Fi
  (#4740), el equipo no se duerme durante el paso de página automático (#4636)
  y render conectado del árabe AE U+06D5 (#3333). Ningún componente nuevo.
- Port: `sdk.patch` y `firmware.patch` aplican sin conflictos; parches
  regenerados contra `665c2ec2`/`f588436f` sin los envs `ws397`/`ws397-test`.
- Retirada de la ws397: se restaura el `[env:ws397]` de upstream, se quitan el
  `ws397-test` propio, el override de `scripts/git_branch.py`, CI, assets de
  release, documentación y la comprobación de la skill `upstream-sync`; el
  `docs/paperdiy/15-waveshare-397.md` se borra y la revisión de tamaño pasa a
  `15-revision-tamano-rendimiento.md`. Upstream sigue publicando la placa.
- Builds: `paperdiy` 5.430.047 B (82,8 % de flash, 34,6 % de RAM; +752 B);
  `paperdiy-test` compila; `eego_a4` compila. Tests de host 1312/1312; Python
  54 con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (`20261217-104631`). El build de producción
  queda por flashear y la OTA por probar cuando la release esté publicada.
- M5Burner: `2.1.0-10` enviada el 17/12/2026 desde la web (versión, notas,
  enlace, `crosspoint-paperdiy-latest.bin` de la release y la portada
  `m5burner/cover.png`). El panel la marca *Pending* hasta la revisión; el
  catálogo no se actualiza con el tag. La `2.1.0-9` no se subió.

## Release `2.1.0-9` (16/12/2026)

Sincronización con CrossPoint `ebccd997` (8 commits desde `e204e686`, incluye
la release estable `2.1.0`) y FreeInk SDK `f588436f` (19 commits desde
`ebbd3f59`). Mantiene CrossPoint `2.1.0`. Es la última release del fork con
imágenes `ws397`.

- Upstream: refresco con ventana para actualizaciones parciales (#4799),
  calibración VCOM de la EEGO A4 (#4813), comparación SemVer de OTA para que
  `2.1.0-dev` acepte `2.1.0` (#4827), no cargar el EPUB si el progreso está en
  caché (#4634), vocabulario en `/vocabulary.jsonl` (sin migrar
  `/Vocabulary.txt`) y traducciones/ajustes de sueño (#4802, #4810, #4815).
- SDK: historial de VCOM a prueba de cortes en NVS, espera al `BUSY` ausente,
  refresco parcial con ventana y LUT rápida en UC8179, menos parpadeo de texto,
  SPI de la Sticky y pruebas de la EEGO A4. Ningún componente nuevo; sin tocar
  el perfil PaperDIY.
- Port: conflictos en `BatteryMonitor` (se conserva la comprobación de la A4 y
  el backend PM1), `GfxRenderer`/`HalDisplay` (API de ventana de upstream,
  `displayWindowPortrait` y ruta LGFX), `SettingsActivity` (refresco parcial
  de popups con la bandera renombrada), `OtaUpdater` (se mantiene
  `FirmwareVersion`) y traducciones ES/CA/VA (se adoptan las de upstream).
  `sync-upstream.sh` y la receta de `sdk-baseline` copian el SDK sin cachés ni
  generados y reañaden solo los directorios `tools/` versionados. `patches/`
  regenerados contra `ebccd997`/`f588436f`.
- `device_regression.py` respalda `/vocabulary.jsonl` en vez de
  `/Vocabulary.txt`.
- Builds: `paperdiy` 5.429.295 B (82,8 % de flash, 34,6 % de RAM; +11.144 B);
  `ws397` 5.400.707 B (82,3 %, 34,6 %); `eego_a4` compila. Tests de host
  1307/1307; Python 54 con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (`20261216-151313`). El build de producción
  queda por flashear y la OTA por probar cuando la release esté publicada. No
  se repitió smoke en la ws397; su último smoke es el de `2.1.0-8`
  (`20261213-174117`).
- `2.1.0-9` es la última release del fork con imágenes `ws397`: el workflow
  avisa de que pasen al firmware de upstream (`crosspoint-2.1.0-ws397.bin`),
  que aún no incluye los arreglos del fork para navegación OPDS y teclado de
  Ir a % con solo teclas laterales. La retirada va en la rama `retire-ws397`,
  que se mergea después de publicar esta release.
- Subida a M5Burner pendiente; el catálogo no se actualiza con el tag.

## Release `2.1.0-8` (13/12/2026)

Sincronización con CrossPoint `e204e686` (10 commits desde `7286c815`) y el
SDK `19a5bcce` → `ebbd3f59` (14 commits). Mantiene CrossPoint `2.1.0`.

- Upstream: la caché de cada EPUB pasa a `epub_<hash>_<tamaño>_<fecha>`
  (#4766) y la antigua se migra la primera vez que se usa el libro (#4789);
  aviso al pie en los feeds OPDS truncados (#4767, dos cadenas nuevas en
  ES/CA/VA/RO); `device_time` en las subidas de sesiones (#4768); grises por
  panel con `imageGrayLevels` (#4774: PaperDIY y ws397 declaran el reparto
  uniforme de siempre); el despertar con el botón de power exige mantenerlo
  hasta `LONG_PRESS_MS` (#4765). Sin efecto en las dos placas: GT911 (#4773) y
  `WIFI_FAST_SCAN` (#4755, revertido en #4775).
- PaperDIY: #4765 no la toca, porque el power lo gestiona el PM1 y
  `input.power` no tiene GPIO.
- Waveshare 3.97: #4765 afecta a BOOT, que hace de power; un toque breve ya no
  la despierta. Retirada: upstream sigue sin release estable con la placa (la
  última es `2.0.0`, sin asset `ws397`) ni los arreglos del fork para teclas
  laterales, así que se queda en esta release.
- Port: los parches aplican sin conflictos. `sync-upstream.sh` se para porque
  upstream cambia `docs/file-formats.md`, que el fork superpone entero; se
  combinó a mano (ruta nueva de la caché de upstream y nota de `book.bin` v11
  del fork). `patches/` regenerados contra `e204e686`/`ebbd3f59`.
- Builds: `paperdiy` 5.418.151 B (82,7 % de flash, 34,6 % de RAM; +3.924 B);
  `ws397` 5.389.499 B (82,2 %); `paperdiy-test` y `ws397-test` compilan. Tests
  de host 1303/1303; Python 54 con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (`20261213-202148`) y Waveshare 3.97
  (`20261213-174117`). El build de producción queda por flashear y la OTA por
  probar cuando la release esté publicada. Quedan para el humano: en la ws397,
  que un toque corto de BOOT no la despierte y uno de medio segundo sí; en la
  PaperDIY, que un libro ya leído tarde una vez más en abrirse y conserve la
  posición.
- M5Burner: `2.1.0-8` enviada el 13/12/2026 desde la web (versión, notas,
  enlace, `crosspoint-paperdiy-latest.bin` de la release y la portada
  `m5burner/cover.png`). El panel la marca *Pending* hasta la revisión; el
  catálogo no se actualiza con el tag.

## Release `2.1.0-7` (10/12/2026)

Sincronización con CrossPoint `7286c815` (18 commits desde `c584cb67`) y el
SDK `fe8d01fd` → `19a5bcce`; M5GFX `0.3.0` → `0.3.1`. Mantiene CrossPoint
`2.1.0`.

- Upstream: render de imágenes acelerado en ESP32-S3 (#4575, `lib/ImageOps`
  con SIMD), lectura de BMP por ventanas (#4654) y grises que saltan líneas
  fuera de la franja (#4652); glifos escalados con antialiasing y versalitas
  (#4738), `text-transform` (#4712) y guion largo sin salto ante la puntuación
  (#4732), con `section.bin` v80 y caché CSS v22 (repaginación única por
  capítulo); diccionario con mayúsculas no ASCII (#4724, #4743); formato de
  nombre de descarga OPDS «Nombre en el servidor» (#4751); KOReader con
  XPointers indexados (#4688); `CMD:WIFI` (#2832) solo en builds de test.
- Waveshare 3.97: upstream fusiona CrossPoint #3386 y FreeInk SDK #218; sus
  hunks salen de `patches/`. El fork conserva su `[env:ws397]` de producción y
  `ws397-test`, y saca `ws397` de la lista de envs de desarrollo de
  `scripts/git_branch.py`. Se queda en esta release; la retirada sigue la
  regla de «Retirada de la ws397».
- Controles: con #3386 desaparece «Remap front buttons» en PaperDIY y ws397, y
  un mapeo frontal guardado vuelve al de fábrica.
- Port: conflictos en `main.cpp`, `BaseTheme` y `platformio.ini`;
  `docs/file-formats.md` combina las notas de upstream y del fork. `patches/`
  regenerados contra `7286c815`/`19a5bcce`.
- Builds: `paperdiy` 5.414.227 B (82,6 % de flash, 34,6 % de RAM); `ws397`
  5.385.503 B; `paperdiy-test` y `ws397-test` compilan. Tests de host
  1299/1299; Python 54 con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (`20261210-204000`) y Waveshare 3.97
  (`20261210-211421`). El build de producción queda por flashear y la OTA por
  probar cuando la release esté publicada.
- M5Burner: `2.1.0-7` enviada el 10/12/2026 desde la web (versión, notas,
  enlace, `crosspoint-paperdiy-latest.bin` de la release y la portada
  `m5burner/cover.png`) y publicada el 11/12/2026; comprobada en LauncherHub
  el 13/12/2026. LauncherHub replica M5Burner, así que el aviso de
  actualización del lector bajo M5Launcher ya la ve. El catálogo no se
  actualiza con el tag.

## Release `2.1.0-6` (07/12/2026)

Dos sincronizaciones en el mismo ciclo: CrossPoint `68d2bc00` y después
`c584cb67` (15 commits desde `1fc308cb`), con el SDK `de19f154` → `fe8d01fd`.
Mantiene CrossPoint `2.1.0`.

- Upstream: cola de hasta cuatro page turns durante el refresco (#4428),
  teclado numérico en Ir a % (#4717), versión instalada en el selector de
  plugins (#4597), kerning sin doble aplicación (#4691), hinting y pesos de las
  fuentes de UI (#4681), manifiesto de fuentes en streaming (#4695) y
  presupuesto del drenaje de plugins al dormir (#3908). Se retira el ajuste
  «Quick return from links» (#4102) y el frontlight se agrupa en su tarjeta
  web (#4316).
- Hooks serie: desde #4683 `CMD:KEY`, `CMD:TAP` y `CMD:LIGHT` solo existen en
  builds de desarrollo; `paperdiy-test` y `ws397-test` los conservan.
- Port: el teclado de Ir a % recorre las 12 teclas en orden lineal en placas
  sin Left/Right (PaperDIY y ws397); `BatteryMonitor` adopta la resolución de
  cargador de upstream y conserva el perfil PaperDIY; los clics de `CMD:KEY:`
  vuelven a contar como actividad.
- `patches/` regenerados contra `c584cb67`/`fe8d01fd`; `sdk-baseline`
  recreada en el pin nuevo y `sdk.patch` deja de reformatear
  `BatteryMonitor.h`. El arnés de smoke reintenta el OCR a 3× y usa un fixture
  de nombre corto para la pantalla de 800×480.
- Builds: `paperdiy` 5.400.688 B (82,4 % de flash, 34,5 % de RAM);
  `paperdiy-test`, `ws397` y `ws397-test` compilan. Tests de host 1208/1208;
  Python 54 con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (`20261207-120116`) y Waveshare 3.97
  (`20261207-115847`). El build de producción queda por flashear y la OTA por
  probar cuando la release esté publicada.
- M5Burner: `2.1.0-6` publicada y visible en el catálogo web el 07/12/2026, con
  la portada `m5burner/cover.png` y el `crosspoint-paperdiy-latest.bin` de la
  release. LauncherHub replica M5Burner, así que el aviso de actualización del
  lector depende de que lo indexe. El catálogo no se actualiza con el tag.

## Release `2.1.0-5` (04/12/2026)

Sincronización con CrossPoint `1fc308cb` (5 commits desde `f7e5e655`); el pin
del SDK sigue en `de19f154` y CrossPoint sigue en `2.1.0`. `src/main.cpp` dio
conflicto: se combinan los hooks de serie de upstream (`CMD:KEY`, `CMD:TAP`,
`CMD:LIGHT` y el interruptor `CROSSPOINT_NO_AUTO_SLEEP=1`) con la inyección de
test del fork
(`CMD:KEY:`), el guard de CDC de la auto-suspensión y `noteActivity()`; el
resto de los parches aplica limpio. `docs/file-formats.md` pasa a ser fichero
del overlay para conservar la documentación de `book.bin` v11, y el sync se
detiene si upstream la cambia. `CMD:KEY NEXT/PREV` en el lector pasa página en
el sentido de lectura, sin el swap de botones físicos. Deuda conocida: hay dos
superficies de entrada serie (el `CMD:KEY` de upstream y el `CMD:KEY:` del
fork); conviene unificarlas en un sync futuro. Detalle y checks en el
CHANGELOG.

- Builds: `paperdiy` 5.398.000 B (82,3 % de flash, 34,4 % de RAM); `ws397`
  5.377.568 B (82,0 %, 34,5 %); `paperdiy-test` y `ws397-test` compilan.
- Smoke: PASS 25 pasos en PaperDIY (`20261204-124639`). Waveshare 3.97 no se
  repitió en esta release; su último smoke es el de `2.1.0-3`
  (`20261130-125000`). Después se flasheó el build de producción `paperdiy`
  `2.1.0-5` y arranca en Home; la OTA queda por probar cuando la release esté
  publicada.

## Release `2.1.0-4` (01/12/2026)

Sincronización con CrossPoint `f7e5e655` (5 commits desde `20128df0`); el pin
del SDK sigue en `de19f154` y CrossPoint sigue en `2.1.0`. Los parches
aplicaron sin conflictos y su base documentada pasa a `f7e5e655`; ninguno de
los ficheros que cambia upstream está en el port, así que `sdk.patch` no
cambia y `firmware.patch` solo cambia por la línea de versión. `book.bin` sube
a la versión 11, así que cada libro se reindexa una vez al abrirlo. Detalle y
checks en el CHANGELOG.

- Builds: `paperdiy` 5.394.544 B (82,2 % de flash, 34,4 % de RAM); `ws397`
  5.374.224 B (81,9 %, 34,5 %); `paperdiy-test` y `ws397-test` compilan.
- Smoke: PASS 25 pasos en PaperDIY (`20261201-123825`). Waveshare 3.97 no se
  repitió en esta release; su último smoke es el de `2.1.0-3`
  (`20261130-125000`). Después se flasheó el build de producción `paperdiy`
  `2.1.0-4` con `scripts/flash.sh` y arranca en Home; la OTA queda por probar
  cuando la release esté publicada.

## Release `2.1.0-3` (30/11/2026)

Sincronización con CrossPoint `20128df0` (4 commits desde `dd86a5ec`); el pin
del SDK sigue en `de19f154` y CrossPoint sigue en `2.1.0`. Los parches
aplicaron sin conflictos. Upstream toca cuatro ficheros del port
(`GfxRenderer.cpp/.h`, `platformio.ini` y `main.cpp`), pero en hunks
distintos: `firmware.patch` se regenera solo por números de línea y su base
pasa a `20128df0`. El nuevo paso de build `share_builtin_tables.py` (#4609)
está en los `extra_scripts` de `base`, así que también corre en `paperdiy` y
`ws397`. Además, la PaperDIY deja de usar G45 como OE (M5GFX `a5fdf82`), lo
que cambia `sdk.patch`. Detalle y checks en el CHANGELOG.

- Smoke: PASS 25 pasos en PaperDIY (`20261130-121754`, con el cambio de OE) y
  Waveshare 3.97 (`20261130-125000`).
- Las dos placas se quedan con los builds de test y pasan a producción con la
  OTA de esta release.
- Avisado a upstream: crosspoint-reader#4658 (carrera al cerrar la barra del
  lector).

## Release `2.1.0-2` (27/11/2026)

Sincronización con CrossPoint `dd86a5ec` (2 commits desde `a2b0d48b`); el pin
del SDK sigue en `de19f154` y CrossPoint sigue en `2.1.0`. Los parches
aplicaron sin conflictos: ningún fichero que cambia upstream está en el port,
así que `patches/` solo cambia por la versión. Detalle y checks en el
CHANGELOG.

- Smoke: PASS 25 pasos en PaperDIY (`20261127-200312`) y Waveshare 3.97
  (`20261127-201807`).
- El build de producción `ws397` se flasheó antes del tag y arranca en Home;
  la PaperDIY pasa a producción con la OTA de esta release.
- La PaperDIY de pruebas conserva desde el 24/11 ajustes del smoke; ver
  `14-device-regression.md`.

## Release `2.1.0-1` (26/11/2026)

Sincronización con CrossPoint `a2b0d48b` / FreeInk SDK `de19f154`. Upstream
sube `[crosspoint] version` a `2.1.0` (`cfc76112`; tag `2.1.0rc` en
`d2270389`), así que la numeración del fork se reinicia en `2.1.0-1`.

El sync se preparó en dos tandas: hasta `d2270389` (conflictos resueltos en
`SDCardManager`, que conserva `StartupError` de upstream y
`isCardPresent`/`unmount`/`remount` del fork; el stub `SdFat.h`; y
`OpdsBookBrowserActivity`, donde upstream ya incluye nuestro #4576) y después
los cuatro commits hasta `a2b0d48b`. En esa segunda tanda solo chocaron las
traducciones ES/CA/VA: upstream (#4624) ya traduce cadenas que el fork
traducía por su cuenta (Sync On Sleep, pulsación larga, vocabulario, OPDS,
fuente de la interfaz, índice de la biblioteca). Se adoptan las de upstream y
el fork solo conserva las del perfil de batería; se eliminaron las claves
duplicadas `STR_UI_FONT` y `STR_UI_FONT_LOAD_FAILED`. Se quitan de la tabla
de PRs el `main` del SDK (CrossPoint ya fija `de19f154`) y CrossPoint #4576
(fusionado).

- Builds, tests y smoke: ver el CHANGELOG.
- El camino `@font-face` es nuevo y viene de upstream. Pendiente de medir en
  hardware el coste de un EPUB con fuentes incrustadas (PSRAM y reintentos si
  una fuente está corrupta), las fuentes distintas por página y el ghosting
  del camino PSRAM.

## Release `2.0.0-11` (22/11/2026)

Sincronización con CrossPoint `177d0694` / FreeInk SDK `995d9bd5`; mantiene
CrossPoint `2.0.0`. Conflictos resueltos en `BoardConfig.h` (E1001 junto a
PaperDIY), `HalPowerManager` (el nuevo `readBatteryPercentage` del Wi-Fi al
dormir usa la presentación de batería de PaperDIY bajo el mutex) y `main.cpp`.
Upstream quitó `UiListActivity::cleanNextRefresh` (`79ae14ff`); el fork lo
conserva porque el menú del lector lo usa para limpiar la página de debajo.
Parches regenerados y verificados con `git apply --check`.

- Build `paperdiy`: `firmware.bin` 5.528.960 B, 84,3 % de flash y 34,1 % de
  RAM. `paperdiy-test` compila; 1027 tests de host.
- Smoke 25/25 sobre el árbol del sync (`20261122-193337`); `2.0.0-11` solo
  cambia la versión y añade la traducción ES/CA/VA de `Sync On Sleep`.
- El build de producción `2.0.0-11` se flasheó en el PaperDIY y arranca en
  Home con el estado del usuario.
- `test/test_firmware_stats.py` falla en el fork desde antes de este sync: usa
  `.github/scripts/firmware-stats.py`, que el overlay de `.github` no lleva.
- Pendientes: ghosting (también el menú del lector), autonomía, sleep/wake,
  Sync On Sleep real, BLE real, Calibre completo y OTA completa; subida manual
  a M5Burner.

## Release `2.0.0-10` (19/11/2026)

Sincronización con CrossPoint `209cb53a` / FreeInk SDK `634a3f8c`; mantiene
CrossPoint `2.0.0`. Conflictos resueltos en `HalStorage` (se conservan
`ready`, `isCardPresent` y `remount`), `AboutActivity` (fila de batería sobre
el nuevo `ITEM_COUNT`) y `OtaUpdater` (camino de Launcher). Parches
regenerados y verificados con `git apply --check`.

- Build `paperdiy`: `firmware.bin` 5.446.032 B, 83,0 % de flash y 33,9 % de
  RAM. `paperdiy-test` compila.
- Smoke 25/25 sobre el árbol del sync (`20261119-120845`); `2.0.0-10` solo
  cambia la cadena de versión respecto a ese build.
- El build de producción `2.0.0-10` se flasheó en el PaperDIY y arranca en
  Home con el estado del usuario.
- Pendientes: ghosting, autonomía, sleep/wake, BLE real, Calibre completo y
  OTA completa; subida manual a M5Burner.

## Release `2.0.0-9` (18/11/2026)

Sincronización con CrossPoint `b6b7a6c1` / FreeInk SDK `77ae8c75`. Mantiene
CrossPoint `2.0.0`.

- Upstream: botones laterales en diccionario, liberación de cachés de fuentes
  al cerrar capítulos, opción de Recientes solo con libros abiertos, mensaje de
  error OPDS con redirects, fixes de EEGO A4/Picco y versión branch+hash.
- Port: conflictos resueltos en `CrossPointSettings`, `UiListActivity`
  (`cleanNextRefresh` de upstream sustituye a `cleanFirstRender`),
  `AboutActivity` (15 filas / 16 en EEGO) e `InputManager` (A+B + PaperDIY).
- PM1: el bus I²C se comparte con `I2cBusLock`, se configura una sola vez y el
  estado de batería se cachea durante `BATTERY_POLL_MS`; evita reinit y reads
  entre tareas.
- `Display Refresh` eliminado de Ajustes; las guías usan `Refresh Screen` +
  `Refresh Frequency`.
- Traducciones ES/CA/VA para las cadenas nuevas de Recientes.
- Build `paperdiy`: `firmware.bin` 5.446.272 B, 83,0 % de flash y 33,9 % de
  RAM. Tests: 935 host, `paperdiy-test` compila y `make smoke` 25/25
  (`20261118-132153`).
- Hardware: smoke completo sobre `paperdiy-test`; pendientes ghosting,
  autonomía, sleep/wake, BLE real, Calibre completo y OTA completa.

## Release `2.0.0-8` (16/11/2026)

Sincronización con CrossPoint `490813ff` / FreeInk SDK `3f3e4c1` y arreglos de
validación del port. Mantiene CrossPoint `2.0.0`.

- Upstream: desambiguación de gestos del botón power en reinicios suaves,
  arreglos varios de lector, Home, WebDAV, descarga de fuentes y servidor web,
  y stats de flash/RAM en CI.
- Port: reaplicado sobre el SDK nuevo. Los pulsos del PM1 se normalizan como
  clicks (duración 0) y el click que despierta no se reenvía a la app.
- Perfil de batería: el cambio Kit/Extendida se aplica en caliente desde la UI
  y la web, y persiste en `settings.json` con validación y fallback al kit.
- Traducción española de `Display Refresh`.
- Build `paperdiy`: `firmware.bin` 5.445.184 B, 83,0 % de flash y 33,9 % de
  RAM. Tests: 18 Python, 933 host, PMIC PaperDIY y `make smoke` 25/25
  (`20261116-194343`).
- Hardware: wake-click tras A+B, SD en caliente, persistencia y cambio web del
  perfil de batería validados. Pendiente el salto visual de la curva con
  batería <90 % y la autonomía.

## Release `2.0.0-7` (15/11/2026)

Corrección de la presentación de batería en carga sobre la `2.0.0-6`. Sin
cambios upstream: sigue CrossPoint `36b9430e` / FreeInk SDK `a8acebf`.

- Mientras hay USB, el porcentaje se congela en el último valor de descarga; al
  completar la carga muestra 100 % y, tras desenchufar, espera ~2 min antes de
  volver a la curva.
- El último porcentaje se guarda en NVS para sobrevivir al apagado.
- El hook `BATHOLD` es solo de `paperdiy-test`; no está en producción.
- Verificado en el PaperDIY: con el cargador aún activo, `BATHOLD:55` muestra
  55 % y el log registra `4168 mV / 55 % / chg=1`; el build de producción
  `2.0.0-7` arranca en Home.
- Build `paperdiy`: 5.438.679 B, 83,0 % de flash y 33,9 % de RAM.

## Release `2.0.0-6` (15/11/2026)

Estado: release `2.0.0-6` publicada (tag `v2.0.0-6`) sobre CrossPoint
`36b9430e` / FreeInk SDK `a8acebf`.

- Upstream: mejoras de refresco EPD para todos los paneles, optimizaciones TTF,
  profundidad de bits XTC, chevron de página anterior y los fixes de la sync
  anterior (Controles agrupados en la web y scroll de `OptionPopup`).
- Port: reaplicado sobre el SDK nuevo. Conflictos resueltos en la política
  PSRAM de `BoardConfig.h` y en las ventanas de refresco de `GfxRenderer.h`.
- Batería: log de descarga, `CMD:BATLOG`, modo de page-turning de test, curva
  medida de la 604050 (45,4 h / 5.448 páginas) y perfil kit/extendida. Todo
  forma parte de `paperdiy` en esta release.
- `patches/sdk.patch`, `patches/firmware.patch` y
  `patches/paperdiy-support.patch` regenerados y verificados con
  `git apply --check` contra `36b9430e` / `a8acebf`.
- Smoke básico de hardware de la release: Home, lector, giro de página, ajustes
  y perfil de batería (Extendida) OK. Pendiente la revisión visual de ghosting
  y sleep/wake.
- Smoke histórico pendiente: BLE real, Calibre completo y OTA completa.

> **Regresión.** La última ejecución completa de `make smoke` es la del
> 18/11/2026 sobre el árbol del sync `b6b7a6c1` (run `20261118-132153`, PASS 25
> pasos). `2.0.0-6` no tiene una ejecución propia. Queda pendiente completar la
> revisión de ghosting, autonomía y el salto visual de la curva de batería. Los
> resultados históricos no se reescriben como si hubieran pasado.

## OTA

El env `paperdiy` de `platformio.ini` fija dos cosas de la OTA standalone:

- `CROSSPOINT_OTA_RELEASES_URL`: las releases de este fork
  (`dcarnicer/paperdiy-reader`). Así un build local y el de CI son iguales.
- `CROSSPOINT_OTA_ASSET_FORMAT` = `crosspoint-paperdiy-%%s-ota.bin`: el
  nombre del asset que busca, con la versión del tag sin la `v`. El `%%` es el
  escape de `%` en `platformio.ini`.

El workflow `.github/workflows/release-paperdiy.yml` publica exactamente dos
`.bin`, que comprueba `scripts/check_release_assets.py` (la app de la imagen
completa debe ser idéntica a la de la OTA):

- `crosspoint-paperdiy-latest.bin`: imagen completa (`0x0`) para M5Burner,
  M5Launcher y esptool. Nombre fijo para que
  `releases/latest/download/crosspoint-paperdiy-latest.bin` dé siempre la
  última.
- `crosspoint-paperdiy-<versión>-ota.bin`: solo la app, para la OTA
  standalone.

Además adjunta `SHA256SUMS.txt` y `LICENSE`. Los binarios son GPLv3 porque
incluyen wolfSSL, así que cada release lleva los textos de licencia, los avisos
de terceros y las revisiones del código y del SDK
(`scripts/build_release_license.py`), y las notas lo indican. La revisión del
SDK sale de `NOTICE`; `python3 scripts/update_notice_pins.py --check` debe
pasar antes de crear el tag.

Tag: `v<versión>` (por ejemplo `v2.0.0-1`, ver Versionado).

Bajo M5Launcher el lector **no escribe en la flash**: `installUpdate` devuelve
`LAUNCHER_MANAGED` y `FirmwareFlasher` rechaza escribir otra partición.
`Verificar actualizaciones` consulta LauncherHub, que replica M5Burner, así
que **cada release debe subirse también a M5Burner** con el mismo nombre
(`CrossPoint for PaperDIY (community port)`) para que el aviso la vea: se sube
`crosspoint-paperdiy-latest.bin` y en el campo de versión va la del tag sin la
`v`. Ver `13-m5launcher.md`.

**No publiques** un `firmware.factory.bin` con `ota_0` si estás usando el
dual-boot de la PR de prateek; aquí no lo usamos.

## Versionado

La versión es la de CrossPoint sobre la que se construye más una revisión del
port, para que se vea de un vistazo qué upstream lleva cada release:
`<CrossPoint X.Y.Z>-<N>` (por ejemplo `2.0.0-1`). Es corta a propósito: el
campo de versión de M5Burner no admite cadenas largas y tiene que coincidir con
la de la release.

- `X.Y.Z` es `[crosspoint] version` de upstream `main` en el commit
  sincronizado (hoy `2.1.0`, `665c2ec2`). No se inventa ni se sube por libre.
- `N` empieza en 1 y sube en cada release pública (fixes, features, docs).
  Un sync a otra versión de CrossPoint lo reinicia: `2.1.0-1`.
- Tag `v2.0.0-1`; `[crosspoint] version` / `CROSSPOINT_VERSION` es
  la misma cadena sin la `v`.
- RC: `v2.0.0-2-rc.1`; el workflow la publica como pre-release y no
  aparece en `/releases/latest`. No se sube a M5Burner.
- Los builds locales de `paperdiy` llevan la versión tal cual; no se publican.
- Nunca se reutiliza un tag; para reconstruir una release se sube `N`.
- Orden (`src/network/FirmwareVersion.h`, OTA de GitHub y aviso de
  LauncherHub): versión de CrossPoint, luego `N`, y una RC antes de su release.
- El commit upstream y el pin del SDK van en el CHANGELOG y en las notas.
- Todas las versiones subidas a M5Burner siguen este esquema: el aviso coge la
  más alta del catálogo, y una `2.1.0` suelta se ofrecería a todos los
  `2.0.0-N`.
- `v0.1.0` y `v2.1.0` son anteriores a este esquema; `v2.1.0` se retiró de
  GitHub antes de publicar `v2.0.0-1`. Un aparato en 2.1.0
  (standalone o bajo Launcher) la compara como más nueva y hay que
  actualizarlo una vez a mano.
- El workflow de release valida tag y versión con
  `scripts/check_release_version.py`.
- Changelog con: upstream base, cambios PaperDIY, hardware validado, notas de
  flash.
- `firmware.factory.bin` siempre probado en una unidad antes de publicar.
- Regla operativa para agentes:
  [`release-versioning.md`](../../.agents/rules/release-versioning.md).

## Qué se queda downstream

- Perfil PaperDIY, PM1, botones, energía.
- Pin de expat 2.10.0 (incluye `xcs.c` y el shim de RNG del ESP32) y los tests
  de `FirmwareVersion`.
- UX de dos botones y atajos.
- BLE page turner, USB MSC (cuando se validen).
- Diccionario español, colecciones/stats, exportar citas.
- Formatos extra (FB2/MD/HTML/CBZ) y flujo PDF.
- Mods de hardware (batería, RTC, encoder, Hall).

## Qué se intenta upstream

- Perfil de placa y driver de panel (limpios, sin features de producto).
- Cambios de `HalGPIO`/`HalPowerManager`/`main` que no sean PaperDIY-specific.
- Correcciones de OTA o de build que beneficien a todos.

La issue [#4005](https://github.com/crosspoint-reader/crosspoint-reader/issues/4005)
sigue abierta. Sin hardware validado no hay aceptación; el fork no depende de
eso.

## Checklist antes de release

- [ ] `main` actualizado y `paperdiy` rebasado.
- [ ] `make build` limpio.
- [ ] `make smoke` con `paperdiy-test` sin fallos.
- [ ] `scripts/flash.sh` flashea una placa de 16 MB y rechaza las demás.
- [ ] Backup del firmware original.
- [ ] Flash factory en una unidad real.
- [ ] Pantalla/rotación/ghosting.
- [ ] A/B, power PM1, A+B, wake.
- [ ] Batería/carga, sleep current, autonomía.
- [ ] SD, Wi-Fi, OPDS/Calibre, OTA.
- [ ] Recuperación por download mode.
- [ ] Release notes incluyen el aviso de OTA bajo M5Launcher y el enlace a
      `13-m5launcher.md`.
- [ ] `NOTICE` al día: `python3 scripts/update_notice_pins.py --check`.
- [ ] Changelog y artefactos; la release incluye `LICENSE`.
- [ ] Descripción de M5Burner con la licencia (GPLv3) y el enlace al código.
- [ ] Portada de M5Burner elegida a mano como `m5burner/cover.png` y
      verificada en la vista previa; el formulario hereda una portada antigua
      que puede ser incorrecta.
