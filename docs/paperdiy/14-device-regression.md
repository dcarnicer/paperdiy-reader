# 14 — Regresión determinista en hardware

`make smoke` ejecuta una secuencia fija sobre un PaperDIY conectado por USB.
No sustituye la validación física (ghosting, autonomía, botones power), pero
convierte las comprobaciones de UI y lector en algo repetible tras cada build.

## Requisitos

- Build `paperdiy-test` flasheado: el smoke usa los alias `A`/`B` y las
  pulsaciones largas (`CMD:KEY:`), que solo existen en `paperdiy-test`, igual
  que los hooks de entrada de upstream (`CMD:KEY`, `CMD:TAP`, `CMD:LIGHT`).
  El build de producción solo expone `CMD:SCREENSHOT` y `CMD:BATLOG`.
- `tesseract` con el modelo inglés (`brew install tesseract`).
- macOS, porque el montaje de la SD usa `diskutil`.
- El dispositivo conectado por USB y, preferiblemente, en Home.

## Uso

```bash
make build ENV=paperdiy-test
make flash ENV=paperdiy-test PORT=/dev/cu.usbmodemXXXX
make smoke PORT=/dev/cu.usbmodemXXXX
```

El runner se puede invocar directamente:

```bash
python3 scripts/device_regression.py --port /dev/cu.usbmodemXXXX
python3 scripts/device_regression.py --skip-prepare   # fixtures ya instalados
python3 scripts/device_regression.py --no-restore     # conservar estado para depurar
python3 scripts/device_regression.py --eject          # expulsar en vez de pedir power-cycle
python3 scripts/device_regression.py --restore-only build/device-regression/<run>
```

El script comprueba al arrancar que el firmware responde a `CMD:KEY:A`; si no,
falla con un mensaje que pide flashear `paperdiy-test`.

## Qué hace

1. Entra en **Unidad USB** y hace copia de seguridad de los ficheros que toca:
   `settings.json`, `recent.json`, `state.json`, `koreader.json`,
   `My Clippings.txt` y `vocabulary.jsonl`.
2. Instala fixtures deterministas:
   - `/SmokeTest/paperdiy-smoke-<run>.epub`: EPUB con dos capítulos, enlace,
     nota al pie y texto suficiente para dos páginas.
   - `/dictionaries/smoke`: diccionario StarDict mínimo con las palabras del
     fixture.
3. Fija idioma inglés, tema Lyra, diccionario `smoke` y auto-suspensión nunca.
4. Ejecuta la secuencia y valida el texto visible con OCR:
   - Home y apertura del libro por el explorador de archivos.
   - Page turn y vuelta atrás.
   - Menú del lector y TOC, incluyendo volver al capítulo 1.
   - Selector de enlaces y nota al pie.
   - Entrada y cancelación del modo recorte.
   - Búsqueda en el diccionario y definición.
5. Restaura los ficheros originales, elimina fixtures y borra las cachés EPUB
   creadas durante la prueba. Por defecto **no expulsa**: deja la SD restaurada
   y el equipo en modo USB para que hagas un ciclo de power. Así el firmware no
   sobrescribe el estado restaurado con el que tenía en memoria. Con `--eject`
   se expulsa y se vuelve a Home, pero el estado en memoria puede pisar la
   restauración.

## Resultado actual

> **Estado:** sync `665c2ec2` / SDK `f588436f` con la retirada de la ws397:
> PASS 25 pasos en PaperDIY (`20261217-104631`). El build de producción
> `paperdiy` queda por flashear y la OTA por probar cuando la release esté
> publicada.

`2026-12-17`, árbol del sync `665c2ec2` (SDK `f588436f`) tras retirar la ws397.
El build de test aún decía `2.1.0-9`; la release solo cambia la versión:

- PaperDIY, `paperdiy-test` con `make flash` (app en `0x10000`), run
  `20261217-104631`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.

`2026-12-16`, árbol del sync `ebccd997` (SDK `f588436f`). El build de test
aún decía `2.1.0-8`; la release solo cambia la versión:

- PaperDIY, `paperdiy-test` con `make flash` (app en `0x10000`), run
  `20261216-151313`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.

`2026-12-13`, árbol del sync `e204e686` (SDK `ebbd3f59`). Los builds de test
aún decían `2.1.0-7`; la release solo cambia la versión. Las dos placas traían
otro firmware con su propia tabla de particiones, copiado antes entero en
`backups/`:

- Waveshare 3.97, `ws397-test` con `make flash`, run `20261213-174117`:
  **PASS, 25 pasos**. Con `--eject` volvió a Home con el estado restaurado.
- PaperDIY, `paperdiy-test` con `make flash`, run `20261213-202148`:
  **PASS, 25 pasos**. Terminó en modo USB con el estado restaurado, a la
  espera del ciclo de power. Tras el flasheo se quedó en modo descarga hasta
  una pulsación corta de power, y el puerto cambió de número antes del smoke.

`2026-12-10`, árbol del sync `7286c815` (SDK `19a5bcce`, M5GFX `0.3.1`). Los
builds de test aún decían `2.1.0-6`; la release solo cambia la versión:

- PaperDIY, `paperdiy-test` con `make flash`, run `20261210-204000`:
  **PASS, 25 pasos**. Terminó en modo USB con el estado restaurado, a la
  espera del ciclo de power.
- Waveshare 3.97, `ws397-test` con `make flash` (bootloader, particiones y
  app: la placa traía un arranque múltiple de terceros, copiado antes entero
  en `backups/`), run `20261210-211421`: **PASS, 25 pasos**. Con `--eject`
  volvió a Home con el estado restaurado; los ajustes coinciden con los del
  run `20261207-115847`. Un primer flasheo se cortó porque otro proceso abrió
  el mismo puerto serie a mitad de escritura; el reintento pasó.

`2026-12-07`, árbol del sync `c584cb67` (SDK `fe8d01fd`) con el foco lineal del
teclado de Ir a % y el arnés con reintento OCR a 3× y fixture corto:

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`), run
  `20261207-120116`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power. El teclado de Ir a % no está
  cubierto por la secuencia; su comprobación es manual.
- Waveshare 3.97, `ws397-test` flasheado como app (`0x10000`), run
  `20261207-115847`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.

`2026-12-07`, árbol del sync `c584cb67` (SDK `fe8d01fd`):

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`), run
  `20261207-112957`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.

`2026-12-07`, árbol del sync `68d2bc00` (merge `5340a0c8`, SDK `fe8d01fd`):

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`), run
  `20261207-095646`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.

`2026-12-01`, árbol de `2.1.0-4` (sync `f7e5e655`, SDK `de19f154`). El build
de test aún decía `2.1.0-3`; la release solo cambia la versión:

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`), run
  `20261201-123825`: **PASS, 25 pasos**. Terminó en modo USB con el estado
  restaurado, a la espera del ciclo de power.
- PaperDIY, build de producción `paperdiy` `2.1.0-4` flasheado como app
  (`0x10000`) con `scripts/flash.sh`: escritura y verificación correctas,
  arranca en Home y responde a la captura por serie.

`2026-11-30`, árbol de `2.1.0-3` (sync `20128df0`, SDK `de19f154`, PaperDIY
sin G45 como OE). Los builds de test aún decían `2.1.0-2`; la release solo
cambia la versión:

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`):
  - run `20261130-112408`, árbol del sync sin el cambio de OE: **PASS, 25
    pasos**;
  - run `20261130-121754`, con el cambio de OE: **PASS, 25 pasos**. Antes de
    flashear, `esptool verify-flash` confirmó que la placa aún llevaba el
    build anterior. El usuario vio después que el panel se ve como siempre.
  - Las dos veces arrancó en Home sin quedarse en modo descarga y terminó en
    modo USB, a la espera del ciclo de power.
- Waveshare 3.97, `ws397-test`, `--board ws397 --eject`, run
  `20261130-125000`: **PASS, 25 pasos**.

`2026-11-27`, árbol de `2.1.0-2` (sync `dd86a5ec`, SDK `de19f154`). Los
builds de test aún decían `2.1.0-1`; la release solo cambia la versión:

- PaperDIY, `paperdiy-test` flasheado como app (`0x10000`), run
  `20261127-200312`: **PASS, 25 pasos**. Esta vez arrancó en Home sin quedarse
  en modo descarga.
- Waveshare 3.97, `ws397-test`, `--board ws397 --eject`, run
  `20261127-201807`: **PASS, 25 pasos**. Antes del tag se flasheó el build de
  producción `ws397` `2.1.0-2`, que arranca en Home con el estado del usuario.
  El primer intento se lanzó justo cuando la placa despertaba, el USB se cortó
  a mitad de la escritura y la dejó sin app (`No bootable app partitions` en
  bucle); se recuperó reflasheándola con la placa ya en marcha.
- PaperDIY: desde el run `20261124-115531` (también `20261126-203815` y
  este), la copia de seguridad ya trae los ajustes que pone el smoke (idioma
  `EN`, diccionario `smoke`, auto-suspensión «Nunca»), y los recientes
  incluyen el libro del smoke, que sigue en
  `/read/paperdiy-smoke-20261124-100709.epub`. La última copia con los
  ajustes del usuario es la de `20261124-100709`. Cada run guarda y restaura
  esos mismos valores, así que hay que corregirlos a mano en el aparato. Un
  PASS no prueba que el estado del usuario siga intacto: compara
  `backup/.crosspoint/settings.json` con la de `20261124-100709`.

`2026-11-26`, árbol de `2.1.0-1` (sync `a2b0d48b`, SDK `de19f154`):

- Waveshare 3.97, `ws397-test` con unidad USB, `--board ws397 --eject`, run
  `20261126-193226`: **PASS, 25 pasos**. Después se flasheó el build de
  producción `ws397` `2.1.0-1`, que arranca en Home.
- PaperDIY: tras `make flash` del build `paperdiy-test`, cada reset arrancaba
  en modo descarga (`boot:0x21`, `waiting for download`) porque el PM1
  mantenía GPIO0 en bajo (camino de descarga por pulsación larga; el firmware
  nunca envía `SYS_CMD` de descarga). El primer intento (`20261126-191633`)
  falló en la sonda `CMD:KEY` antes de tocar la SD. Hace falta una pulsación
  corta de power en el aparato. Tras pulsarlo arrancó `paperdiy-test` y el run
  `20261126-203815` dio **PASS, 25 pasos**; el script restauró los ficheros y
  dejó la SD en modo USB; tras el ciclo de power se flasheó el build de
  producción `paperdiy` `2.1.0-1`, que arranca en Home.


> **Estado:** smoke completo ejecutado el 22/11/2026 sobre el árbol del sync
> `177d0694` / SDK `995d9bd5` (`paperdiy-test` `2.0.0-10`; la release
> `2.0.0-11` solo cambia la versión y añade traducciones): PASS, 25 pasos.
> Tras el ciclo de power, el build de producción `2.0.0-11` arranca en Home
> con el estado restaurado. Queda pendiente la revisión visual del menú del
> lector (limpieza de la página de debajo), el salto visual de la curva de
> batería (necesita <90 %) y la revisión de autonomía.

`2026-11-24`, árbol de `2.0.0-12` (sync `92e8714a`, SDK `main` `a7eb4cc`,
M5GFX `0.3.0`, arreglo de OPDS), con el script de `--board`:

- PaperDIY, `paperdiy-test`, run `20261124-115531`: **PASS, 25 pasos**.
- Waveshare 3.97, `ws397-test` con unidad USB,
  `--board ws397 --eject`, run `20261124-121804`: **PASS, 25 pasos**. Los
  intentos previos fallaron en el OCR de la fila seleccionada (tramado) y en
  la pista de *Look Up*, que esta placa no muestra; los dos se corrigieron en
  el script, no en el firmware.

`2026-11-22`, PaperDIY `2.0.0-11` (smoke sobre el árbol del sync `177d0694` /
SDK `995d9bd5` con `paperdiy-test` `2.0.0-10`; la release solo cambia la
versión y añade traducciones), run `20261122-193337`: **PASS, 25 pasos**. El
script restauró los ficheros y dejó la SD en modo USB; tras el ciclo de power
se flasheó el build de producción `2.0.0-11`, que arranca en Home con el estado
restaurado.

`2026-11-19`, PaperDIY `2.0.0-10` (smoke sobre el árbol del sync `209cb53a` /
SDK `634a3f8c` con `paperdiy-test` `2.0.0-9`; la release solo cambia la
versión), run `20261119-120845`: **PASS, 25 pasos**. El script restauró los
ficheros y dejó la SD en modo USB; se expulsó la unidad y el lector volvió a
Home con el estado restaurado. El build de producción `2.0.0-10` se flasheó y
arranca en Home con el mismo estado.

`2026-11-18`, PaperDIY `2.0.0-9` (árbol del sync `b6b7a6c1` / SDK
`77ae8c75`), run `20261118-132153`: **PASS, 25 pasos**. Tras restaurar y hacer
un ciclo de power, el dispositivo volvió a Home.

> **Nota:** el PASS se repitió sobre el build final con los tres ajustes finos
> del PM1 (init solo si responde, no cachear fallos y suavizado una vez por
> muestra). Es la ejecución que cubre el código publicado en `2.0.0-9`.

`2026-11-16`, PaperDIY `2.0.0-8` (árbol del sync `490813ff`; el smoke se
ejecutó antes del bump de versión), run `20261116-194343`: **PASS, 25 pasos**.
Tras restaurar y hacer un ciclo de power, el dispositivo volvió a Home en
español con los recents originales y sin `SmokeTest`.

Pruebas manuales del 16/11/2026 sobre el build de producción del árbol mergeado
(release `2.0.0-8`):

- Wake-click tras A+B en batería: vuelve a la misma página, sin pasar página
  ni abrir menús.
- SD en caliente: en Home no aparece aviso (la UI sigue respondiendo); con un
  libro abierto sale `Insert SD card` y no se cuelga; al reinsertar vuelve a
  Home.
- Perfil de batería: `Extendida` persiste tras apagar/encender; el cambio
  desde la web se refleja en el lector sin reiniciar.
- Click de power durante un refresco: no reproducible a mano por la duración
  del refresco; la normalización del pulso PMIC está cubierta por
  `freeink-sdk/libs/hardware/InputManager/test/host/test_paperdiy.cpp`.
- Pendiente: salto visual de la curva al cambiar de perfil, que requiere
  batería por debajo del ~90 %.

`2026-11-12`, PaperDIY `2.0.0-4` (`paperdiy-test`), run `20261112-124506`:
**PASS, 25 pasos**. Es una repetición sobre las mismas fuentes que la release
`2.0.0-5`, que solo cambia la versión y el test de licencias. Tras restaurar y
hacer un ciclo de power, el dispositivo volvió a Home en español con los
recents originales y sin `SmokeTest`.

El guardado de un recorte no se valida por serie: el modo selección consume
los `Confirm` de forma poco fiable con la inyección actual. El runner valida
que el modo recorte abre y se cancela; el guardado sigue siendo una prueba
manual con los botones físicos.

Las capturas, el `report.json` y la copia de seguridad quedan en
`build/device-regression/<fecha-hora>/`.

## Qué no cubre todavía

- OPDS, KOReader Sync y Calibre wireless (tienen su propio componente de red;
  se pueden añadir como escenarios separados).
- USB MSC como prueba funcional independiente: el runner lo usa para instalar
  fixtures, pero no valida escritura/expulsión como caso de test.
- Guardado de recortes (limitación del arnés serie; validar con botones
  físicos).
- BLE real (hace falta un mando), sleep/wake físico, corriente de sueño,
  autonomía y ghosting visual.
- El número exacto de refrescos e-ink: el Home se valida por contenido, no por
  contador de refrescos.

Los pendientes manuales siguen en
[`06-porting.md`](06-porting.md#checklist-de-validación-en-hardware).
