# Changelog

## 2.1.0-10 — 2026-12-17

Sincronización con CrossPoint `665c2ec2` (5 commits desde `ebccd997`) y
FreeInk SDK `f588436f` (pin sin cambios). Mantiene CrossPoint `2.1.0`. Primera
release solo PaperDIY tras retirar la Waveshare 3.97 del fork.

- Progreso: solo se muestra 100 % al final del libro (#4552); `section.bin`
  sube a la versión 81 y cada capítulo se repagina una vez al abrirlo.
- Wi-Fi: se reintenta un escaneo rechazado antes de enseñar la lista vacía
  (#4752) y la primera auto-conexión tiene el timeout completo de 15 s (#4740).
- Lector: el equipo no se duerme mientras el paso de página automático está
  activo (#4636) y el árabe AE (U+06D5) se dibuja conectado (#3333).
- Port: los parches aplican sin conflictos; `patches/` regenerados contra
  `665c2ec2`/`f588436f`. El estado de batería y el resto del port no cambian.
- Waveshare 3.97: se retira del fork. `2.1.0-9` fue su última release; los
  usuarios de la placa deben seguir con el firmware de upstream
  (`crosspoint-<versión>-ws397.bin`), que aún no incluye los arreglos del fork
  de navegación OPDS y teclado de Ir a % con solo teclas laterales. Se quitan
  los envs `ws397`/`ws397-test` del fork, el override de `git_branch.py`, CI,
  assets de release y documentación.
- Builds: `paperdiy` 5.430.047 B (82,8 % de flash, 34,6 % de RAM; +752 B);
  `paperdiy-test` y `eego_a4` compilan. Tests de host: 1312/1312. Tests de
  Python: 54, con el fallo conocido de `test_firmware_stats`. Smoke: PASS 25
  pasos en PaperDIY (`20261217-104631`); el build de producción queda por
  flashear y la OTA por probar cuando la release esté publicada.

## 2.1.0-9 — 2026-12-16

Sincronización con CrossPoint `ebccd997` (8 commits desde `e204e686`) y
FreeInk SDK `f588436f` (19 commits desde `ebbd3f59`). Mantiene CrossPoint
`2.1.0`.

- CrossPoint: el refresco con ventana de tinta electrónica (#4799) actualiza
  solo la región que cambia (catálogo, progreso de descargas, avisos de
  actualización) en los paneles compatibles; la PaperDIY mantiene su refresco
  parcial de popups y la franja de pistas. La calibración VCOM (#4813) solo
  afecta a la EEGO A4.
- OTA: upstream separa la comparación SemVer en `OtaVersion.h` para que un
  `2.1.0-dev` acepte la `2.1.0` estable (#4827). El fork conserva
  `FirmwareVersion` para ordenar `2.1.0-N` y las revisiones del port.
- Lector y diccionario: no se carga el EPUB si el progreso ya está en caché
  (#4634) y el vocabulario pasa a `/vocabulary.jsonl`; el `/Vocabulary.txt`
  anterior no se migra y queda huérfano en la SD.
- Traducciones: se adoptan las de upstream para ES/CA/VA (límite del feed
  OPDS, pulsación para el teclado de Ir a %, nombre de descarga del servidor);
  los nombres de los ajustes de suspensión se aclaran en inglés y guía
  (#4802).
- SDK: historial de VCOM a prueba de cortes en NVS, espera al `BUSY` ausente,
  refresco parcial con ventana y LUT rápida para UC8179, menos parpadeo de
  texto y pruebas de `SDCardManager` para la EEGO A4. Ningún componente nuevo;
  en la PaperDIY solo entra el código común de refresco y batería.
- Port: conflictos resueltos en `BatteryMonitor` (se conserva la comprobación
  de la EEGO A4 y el backend PM1 de la PaperDIY), `GfxRenderer`/`HalDisplay`
  (API de ventana de upstream, `displayWindowPortrait` y ruta de ventana para
  la LGFX de la PaperDIY), `SettingsActivity` (refresco parcial adaptado al
  nuevo nombre de la bandera) y `OtaUpdater` (se mantiene
  `FirmwareVersion`). Las traducciones propias repetidas se sustituyen por las
  de upstream. Con la nueva base, `sync-upstream.sh` (y la receta de
  `sdk-baseline`) copia el SDK sin cachés ni generados y vuelve a añadir
  aparte los `tools/` versionados que su `.gitignore` ignora.
- Builds: `paperdiy` 5.429.295 B (82,8 % de flash, 34,6 % de RAM; +11.144 B);
  `ws397` 5.400.707 B (82,3 %, 34,6 %); `eego_a4` compila. Tests de host:
  1307/1307. Tests de Python: 54, con el fallo conocido de
  `test_firmware_stats`. Smoke: PASS 25 pasos en PaperDIY (`20261216-151313`); el
  build de producción queda por flashear y la OTA por probar cuando la release
  esté publicada. No se repitió smoke en la ws397: compila, pero su último
  smoke es el de `2.1.0-8` (`20261213-174117`).
- Waveshare 3.97: esta es la última release del fork con imágenes `ws397`.
  Upstream publica desde `2.1.0` imágenes para la placa; la próxima release del
  fork la retira y sus usuarios deben pasar al firmware de upstream
  (`crosspoint-<versión>-ws397.bin`). Upstream aún no incluye los arreglos del
  fork de navegación OPDS y teclado de Ir a % con solo teclas laterales.

## 2.1.0-8 — 2026-12-13

Sincronización con CrossPoint `e204e686` (10 commits desde `7286c815`) y
FreeInk SDK `ebbd3f59` (14 commits desde `19a5bcce`). Mantiene CrossPoint
`2.1.0`.

- CrossPoint: la caché de cada EPUB se nombra con la ruta, el tamaño y la
  fecha del fichero (`epub_<hash>_<tamaño>_<fecha>`), para que un libro
  sustituido por otro con el mismo nombre no herede la caché vieja (#4766). La
  caché anterior se mueve al nombre nuevo la primera vez que el lector usa el
  libro (al abrirlo o al mostrar su portada en Home): conserva el progreso,
  pero los capítulos se vuelven a paginar una vez (#4789). Ese primer uso
  (también el primer Home tras actualizar, con el libro más reciente) puede
  tardar unos segundos más sin aviso en pantalla. Si el fichero
  cambia de tamaño o de fecha (por ejemplo, al volver a copiarlo), el libro
  empieza con una caché nueva y la vieja se queda en la SD.
- OPDS: aviso al pie cuando un feed tiene más entradas de las que se pueden
  mostrar (#4767; dos cadenas nuevas traducidas a ES/CA/VA/RO).
- Sesiones de lectura (CrossPoint Sync, #4768): cada subida añade la hora del
  lector para que el servidor corrija un reloj adelantado. La PaperDIY, sin
  RTC, sigue fechando las sesiones con la hora de red; la Waveshare 3.97 usa
  su PCF85063 si tiene una fecha válida.
- Imágenes: el tramado usa los grises que declara cada panel (#4774). La
  PaperDIY y la Waveshare 3.97 declaran el reparto uniforme de siempre, así
  que sus imágenes, portadas y nombres de caché no cambian.
- Botón de power (#4765): al despertar con él hay que mantenerlo hasta 400 ms
  después del arranque, salvo con «Pulsación corta = Suspender». En la PaperDIY
  no cambia nada, porque el power lo gestiona el PM1 y no es un GPIO; en la
  Waveshare 3.97 afecta a BOOT, que hace de power.
- Sin efecto en PaperDIY ni ws397: táctil GT911 (#4773) y `WIFI_FAST_SCAN` en
  ESP32-C3, que entra y se revierte (#4755, #4775).
- SDK: medida de VCOM y grises calibrados de otros paneles (UC8179, UC8279,
  X4 Pro, Picco, EEGO A4), cola táctil del TMA525C, SPI a 16 MHz en Xteink,
  límites de Wi-Fi y SD en la Sticky y el soporte del aviso OPDS (#272). Nada
  de esto toca el perfil de la PaperDIY ni el de la ws397.
- Port: los parches aplican sin conflictos. `docs/file-formats.md` combina la
  ruta nueva de la caché de upstream con la nota de `book.bin` v11 del fork.
- Builds: `paperdiy` 5.418.151 B (82,7 % de flash, 34,6 % de RAM; +3.924 B);
  `ws397` 5.389.499 B (82,2 %, 34,6 %); `paperdiy-test` y `ws397-test`
  compilan. Tests de host: 1303/1303. Tests de Python: 54, con el
  fallo conocido de `test_firmware_stats`. Smoke: PASS 25 pasos en PaperDIY
  (run `20261213-202148`) y en Waveshare 3.97 (run `20261213-174117`); el build
  de producción queda por flashear y la OTA por probar cuando la release esté
  publicada.

## 2.1.0-7 — 2026-12-10

Sincronización con CrossPoint `7286c815` (18 commits desde `c584cb67`) y
FreeInk SDK `19a5bcce` (16 commits desde `fe8d01fd`); M5GFX `0.3.0` → `0.3.1`.
Mantiene CrossPoint `2.1.0`.

- CrossPoint: render de imágenes acelerado en ESP32-S3 (#4575, nueva
  `lib/ImageOps` con rutas SIMD; activo en PaperDIY y ws397) y lectura de filas
  BMP por ventanas (#4654); las pasadas de gris saltan líneas fuera de la franja
  (#4652). Texto: glifos escalados con antialiasing y versalitas en la primera
  línea (#4738), `text-transform` de CSS (#4712) y sin salto de línea entre un
  guion largo y la puntuación que lo sigue (#4732); por estos tres cambios
  `section.bin` pasa a la versión 80 y la caché CSS a la 22, así que cada
  capítulo se repagina una vez al abrirlo. Diccionario: encuentra palabras
  griegas, cirílicas y acentuadas en mayúscula (#4724); el paso a minúsculas
  se unifica en `Utf8ToLower` (#4743). OPDS: formato de nombre de descarga
  «Nombre en el servidor» (#4751, cadena nueva traducida a ES/CA/VA/RO).
  KOReader: reanuda desde XPointers indexados (#4688). Home dibuja la
  cuadrícula de portadas una vez por visita (#4714) y las portadas PNG se
  decodifican sin Adler32 (#4734); los ditherers BMP se reinician al reabrir
  (#4653) y los plugins se escanean una vez por entrada (#4651).
  `CMD:WIFI` (#2832) une la placa a una Wi-Fi y abre el servidor web desde el
  puerto serie; solo existe en los builds de test. Sin efecto en PaperDIY:
  toque central con el táctil apagado (#4700) y barra de estado del EEGO A4
  (#4713).
- Waveshare 3.97: upstream fusiona CrossPoint #3386 y FreeInk SDK #218, que el
  fork llevaba como parche. Sus hunks pasan a la versión de upstream, que
  además apaga los raíles del panel tras los grises absolutos (imágenes y
  portadas) y reconoce la escalera ADC de OnePage en `hasHorizontalKeys()`. El
  SDK mantiene en bajo el RESET del panel durante el sueño profundo
  (`19a5bcc`). El fork conserva su `[env:ws397]` de producción (core
  `qio_opi` y flash QIO, sin hooks serie, versión y OTA de este fork) en lugar
  del env de desarrollo de upstream, más `ws397-test`; los `ws397-gh_release*`
  de upstream quedan sin usar.
- Controles (PaperDIY y ws397): con #3386, en placas sin táctil y sin teclas
  Left/Right desaparece «Remap front buttons» de Ajustes → Controles → Botones
  frontales, y un mapeo frontal guardado vuelve al de fábrica al cargar los
  ajustes. En la PaperDIY ese remapeo no podía completarse (pide cuatro teclas
  frontales distintas); el resto del grupo no cambia.
- SDK: los demás cambios (VCOM medido en UC8179/UC8279/X4 Pro, LUT de texto de
  Metalio, IT8951) son de otras placas.
- PaperDIY: M5GFX `0.3.1`. El EPD (`Panel_EPD`, `Bus_EPD`) no cambia; cambian
  las esperas en bucles de sondeo (`delay`/`task_delay`), el I²C (sobre todo el
  puerto LP) y `Bus_SPI`. El cambio de G45 que trae ya estaba en la
  configuración del fork desde `2.1.0-3`.
- Port: conflictos resueltos en `main.cpp` (el servidor web de depuración de
  `CMD:WIFI` cuenta como actividad, junto con `noteActivity()` del fork),
  `BaseTheme` (la fila de pistas se mantiene en placas de dos botones) y
  `platformio.ini`. `docs/file-formats.md` combina las notas de `section.bin`
  de upstream con la de `book.bin` v11 del fork. `scripts/git_branch.py` no
  trata `ws397` como env de desarrollo: con el cambio de upstream, la imagen
  `ws397` se habría anunciado como `2.1.0-7-dev-…`.
- Builds: `paperdiy` 5.414.227 B (82,6 % de flash, 34,6 % de RAM; M5GFX
  `0.3.1` suma 284 B); `ws397` 5.385.503 B (82,2 %, 34,6 %); `paperdiy-test` y
  `ws397-test` compilan. Tests de host: 1299/1299. Tests de Python: 54, con el
  fallo conocido de `test_firmware_stats`. Smoke: PASS 25 pasos en PaperDIY
  (run `20261210-204000`) y en Waveshare 3.97 (run `20261210-211421`); el build
  de producción queda por flashear y la OTA por probar cuando la release esté
  publicada.

## 2.1.0-6 — 2026-12-07

Sincronización con CrossPoint `c584cb67` (15 commits desde `1fc308cb`, 3 desde
`68d2bc00`) y FreeInk SDK `fe8d01fd` (18 commits desde `de19f154`). Mantiene
CrossPoint `2.1.0`.

- CrossPoint: las pulsaciones de página durante un refresco se recuerdan, hasta
  cuatro por sentido, y se aplican juntas al liberar la pantalla (#4428); el
  slider de Ir a % gana un teclado numérico al mantener Selecc. (#4717, cadena
  nueva traducida a ES/CA/VA/RO) y el selector de plugins muestra la versión
  instalada (#4597). Desaparece el ajuste «Quick return from links» (#4102) y el
  frontlight pasa a agruparse en su tarjeta web (#4316, sin cambio en
  PaperDIY); auto hinting y pesos variables en las fuentes de la UI (#4681);
  kerning sin doble aplicación con tablas `kern` y GPOS (#4691, `5b0c7c65`);
  el manifiesto de fuentes se lee en streaming (#4695) y el drenaje de plugins
  al dormir tiene presupuesto acotado (#3908). Fuentes Noto Sans/Arabic/Hebrew
  y Ubuntu SemiBold/ExtraBold nuevas.
- Serie (#4683): `CROSSPOINT_SERIAL_TEST_HOOKS` limita `CMD:KEY`, `CMD:TAP` y
  `CMD:LIGHT` a los builds de desarrollo. `paperdiy-test` y `ws397-test` los
  conservan para el banco; `paperdiy` y `ws397` de producción solo exponen
  `CMD:SCREENSHOT` y `CMD:BATLOG`. La inyección de test del fork (`CMD:KEY:`)
  sigue bajo `PAPERDIY_SERIAL_TEST` y sus clics vuelven a contar como
  actividad, así que una sesión por serie no se duerme a mitad.
- Port: `BatteryMonitor` adopta la resolución de cargador de upstream
  (`activeCharger()`, con AW32001 para Picco) y conserva el perfil PaperDIY y
  la lectura de CHG_STAT del PM1; la cabecera vuelve al formato de upstream,
  así que el `sdk.patch` regenerado deja de reformatearla. `main.cpp` combina
  el `remoteActed` de upstream con el `remoteTurn()` del lector y el guard de
  CDC de la auto-suspensión. El teclado de Ir a % recorre las 12 teclas en
  orden lineal en las placas sin botones Left/Right (PaperDIY y ws397), así que
  OK y todos los dígitos quedan accesibles. El ED047TC1 no cambia (el fix de
  refresco de grises es solo para UC8179/UC8279X4).
- Build `paperdiy`: 5.400.688 B (82,4 % de flash, 34,5 % de RAM). Tests de
  host: 1208/1208. Tests de Python: 54, con el fallo conocido de
  `test_firmware_stats`. Smoke: PASS 25 pasos en PaperDIY (run
  `20261207-120116`) y en Waveshare 3.97 (run `20261207-115847`); el build de
  producción y la OTA quedan por probar.

## 2.1.0-5 — 2026-12-04

Sincronización con CrossPoint `1fc308cb` y FreeInk SDK `de19f154` (el pin del
SDK no cambia). Mantiene CrossPoint `2.1.0`.

- CrossPoint `f7e5e655` → `1fc308cb` (5 commits). Serie (#4678): el firmware de
  producción gana `CMD:KEY CONFIRM|BACK|HOME|NEXT|PREV`, `CMD:TAP` y
  `CMD:LIGHT`, y el interruptor de compilación `CROSSPOINT_NO_AUTO_SLEEP=1`
  para dejar la placa despierta en el banco; la inyección de test del fork
  (`CMD:KEY:`) sigue solo en
  `paperdiy-test`. Fuentes SD (#4662, #4674): catálogo de japonés (Mincho,
  Gothic, Kyokasho) y chino, con sus licencias. Web (#4666, #4668): el
  optimizador de EPUB conserva las fuentes incrustadas utilizables y el pie de
  la web UI ya no deja hueco en páginas cortas.
- Port: conflicto solo en `src/main.cpp`, resuelto combinando los hooks de
  upstream con la inyección de test y el guard de CDC de la auto-suspensión; el
  resto de `sdk.patch` y `firmware.patch` aplica limpio. `CMD:KEY NEXT/PREV`
  en el lector pasa página en el sentido de lectura, sin el swap de botones
  físicos.
- `docs/file-formats.md` entra en el overlay: conserva la documentación de
  `book.bin` v11 y el sync se detiene si upstream la cambia.
- Builds `paperdiy` y `ws397`: `firmware.bin` 5.398.000 B (3.456 B más) y
  5.377.568 B (3.344 B más), 82,3 % / 82,0 % de flash y 34,4 % / 34,5 % de
  RAM. `paperdiy-test` y `ws397-test` compilan. Tests de host: 1167/1167.
  Tests de Python: 54, con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (run `20261204-124639`). Waveshare 3.97 no
  se ejecutó en esta release; su último smoke es el de `2.1.0-3`
  (run `20261130-125000`). El build de producción `paperdiy` se flasheó
  después y arranca en Home; la OTA queda por probar cuando la release esté
  publicada.

## 2.1.0-4 — 2026-12-01

Sincronización con CrossPoint `f7e5e655` y FreeInk SDK `de19f154` (el pin del
SDK no cambia). Mantiene CrossPoint `2.1.0`.

- CrossPoint `20128df0` → `f7e5e655` (5 commits). Índice (#4659): los títulos
  del TOC se guardan sin guiones blandos (U+00AD) y compuestos a NFC; la
  versión de `book.bin` sube a 11, así que cada libro se reindexa una vez al
  abrirlo. Reposo (#4620): menos pantalla en blanco antes de la imagen; el
  popup de generación queda visible mientras se prepara la portada y el
  limpiado blanco pasa a cada modo de pintado, con el mismo número de
  refrescos. Lector TTF (#4661): precalienta las páginas ociosas en el sentido
  de lectura. Fuentes en SD (#4664) y presets (#4663): fuente de respaldo por
  familia y CJK/símbolos comunes en los intervalos; el formato `.cpfont` no
  cambia.
- Port: los parches aplican sin conflictos. Ninguno de los ficheros que cambia
  upstream está en el port, así que `sdk.patch` no cambia y `firmware.patch`
  solo cambia por la línea de versión.
- Builds `paperdiy` y `ws397`: `firmware.bin` 5.394.544 B (1.408 B más) y
  5.374.224 B (1.488 B más), 82,2 % / 81,9 % de flash y 34,4 % / 34,5 % de
  RAM. `paperdiy-test` y `ws397-test` compilan. Tests de host: 1167/1167.
  Tests de Python: 54, con el fallo conocido de `test_firmware_stats`.
- Smoke: PASS 25 pasos en PaperDIY (run `20261201-123825`). Waveshare 3.97 no
  se ha vuelto a ejecutar en esta release; su último smoke es el de `2.1.0-3`
  (run `20261130-125000`). El build de producción `paperdiy` se flasheó
  después y arranca en Home; la OTA queda por probar cuando la release esté
  publicada.

## 2.1.0-3 — 2026-11-30

Sincronización con CrossPoint `20128df0` y FreeInk SDK `de19f154` (el pin del
SDK no cambia). Mantiene CrossPoint `2.1.0`.

- CrossPoint `dd86a5ec` → `20128df0` (4 commits). Fuentes (#4609): las
  fuentes integradas comparten 33 tablas iguales (cobertura Unicode, kerning y
  ligaduras) y guardan cada glifo en 8 bytes en vez de 16; lo hace un paso
  nuevo de build, `lib/EpdFont/scripts/share_builtin_tables.py`. Las fuentes de
  la SD y las TTF no cambian. TXT y Markdown (#4643): los bytes que no son
  UTF-8 válido (textos antiguos en Windows-1252 o Latin-1) pasan a U+FFFD y el
  fichero abre en vez de fallar con «not well-formed»; la versión de las dos
  cachés sube a 2, así que el HTML ya convertido se regenera una vez. Lector
  (#4584): el menú de barra de herramientas abierto durante el render de una
  página ya no se pinta dos veces. Portadas (#4600): un EPUB sin portada
  declarada deja una miniatura vacía y no se reintenta en cada visita a Home;
  la cuadrícula de portadas solo muestra «Loading» mientras convierte una
  imagen.
- Port: `sdk.patch` y `firmware.patch` aplican sin conflictos. Upstream toca
  `GfxRenderer.cpp/.h`, `platformio.ini` y `main.cpp`, que también están en el
  port, pero en otros hunks: `firmware.patch` se regenera solo por números de
  línea y su base pasa a `20128df0`; el sync no cambia `sdk.patch`.
- PaperDIY: el bus del panel ya no usa G45 como OE. En esta placa XOE sigue el
  rail EPD del M5PM1 y G45 es MCLK del conector FPC-I2S de expansión (M5GFX
  `a5fdf82`, según el PinMap y el esquema oficiales); antes el port lo
  conmutaba en cada encendido y apagado del panel, como en la PaperS3. Cambia
  `sdk.patch`.
- Fuentes M5 (`make check-upstreams`): sin componentes nuevos. M5GFX tiene la
  `0.3.1` y M5Unified avanza en `master`, pero no se suben: M5GFX sigue en
  `0.3.0` hasta compilar y probar en hardware, y M5Unified es solo referencia.
  El resto de fuentes de M5 no cambia en las rutas vigiladas.
- Build `paperdiy`: `firmware.bin` 5.393.136 B (266.608 B menos), 82,2 % de
  flash y 34,4 % de RAM. Build `ws397`: `firmware.bin` 5.372.736 B (266.544 B
  menos), 81,9 % de flash y 34,5 % de RAM. `paperdiy-test` y `ws397-test`
  compilan; los cuatro builds generan las tablas compartidas. Tests de host:
  1166/1166. Tests de Python: 54, con el fallo conocido de
  `test_firmware_stats`.
- Upstream: avisado de una carrera al cerrar la barra del lector
  (`closeOverlayToPage()` libera `toolbarUi` sin el `RenderLock`),
  crosspoint-reader#4658. Encontrada leyendo el código; sin reproducir.
- Smoke en hardware: PASS 25 pasos en PaperDIY sobre el árbol del sync
  (`20261130-112408`) y con el cambio de OE (`20261130-121754`), y en
  Waveshare 3.97 (`20261130-125000`). El smoke comprueba el framebuffer, no lo
  que muestra el panel.
- Revisión a mano del usuario (30/11): OK el texto con las fuentes integradas,
  un TXT en Latin-1, el menú de barra durante un cambio de página y la
  cuadrícula de portadas con un EPUB sin portada; el panel de la PaperDIY se ve
  como siempre sin G45.
- Las dos placas se quedaron con los builds de test (versión `2.1.0-2`) y
  pasan a producción con la OTA de esta release.
- Pendiente de hardware: esa OTA en las dos placas (primer arranque de
  producción de `2.1.0-3` e instalación OTA completa).

## 2.1.0-2 — 2026-11-27

Sincronización con CrossPoint `dd86a5ec` y FreeInk SDK `de19f154` (el pin del
SDK no cambia). Mantiene CrossPoint `2.1.0`.

- CrossPoint `a2b0d48b` → `dd86a5ec` (2 commits). Biblioteca (#4603): el
  índice recorre las carpetas (hasta cinco niveles bajo la raíz, como antes)
  con el directorio padre abierto, en vez de cerrarlo y reabrirlo tras cada
  subcarpeta. Las carpetas cuyo nombre empieza o acaba en espacio, o acaba en
  punto, se reabren por su ruta. Diccionario (#4633): la definición en texto
  plano usa el interlineado del lector en vez de un 2,0 fijo.
- Port: `sdk.patch` y `firmware.patch` aplican sin conflictos; ningún fichero
  que cambia upstream está en el port, así que `patches/` solo cambia por la
  versión y su base pasa a `dd86a5ec`.
- Build `paperdiy`: `firmware.bin` 5.659.744 B, 86,3 % de flash y 34,4 % de
  RAM. Build `ws397`: `firmware.bin` 5.639.280 B, 86,0 % de flash y 34,5 % de
  RAM. `paperdiy-test` y `ws397-test` compilan. Tests de host: 1158/1158.
  Tests de Python: 52, con el fallo conocido de `test_firmware_stats`.
- Smoke en hardware: PASS 25 pasos en PaperDIY (`20261127-200312`) y
  Waveshare 3.97 (`20261127-201807`). El build de producción `ws397` arranca
  en Home; la PaperDIY se queda con el build de test y pasa a producción con
  la OTA de esta release.
- Smoke: la PaperDIY de pruebas conserva desde el 24/11 los ajustes que pone
  el smoke (idioma, diccionario y auto-suspensión «Nunca»); no es un cambio
  del firmware. Ver `14-device-regression.md`.
- Pendiente de hardware: arranque del build de producción `paperdiy` e
  instalación OTA completa (la primera prueba es la OTA de esta release en la
  PaperDIY),
  reconstrucción del índice con carpetas anidadas, extraer la SD durante la
  reconstrucción y definiciones de diccionario en texto plano con varios
  interlineados.

## 2.1.0-1 — 2026-11-26

Sincronización con CrossPoint `a2b0d48b` y FreeInk SDK `de19f154`. Upstream
sube la versión a **CrossPoint 2.1.0** (tag `2.1.0rc` en `d2270389`), así que
la numeración del fork se reinicia en `2.1.0-1`. Primera release del fork con
las fuentes incrustadas en el EPUB y el render PSRAM nuevo.

- Lector: fuentes `@font-face` incrustadas en el EPUB, con el ajuste
  **Publisher Fonts** en el menú del lector → **Ajustes de texto → Estilo**:
  `Off`, `Ignore Body Font` (por defecto: solo los estilos que no son el
  cuerpo) y `All Text`. Solo en las placas con PSRAM (PaperDIY y ws397) y con
  **Estilo integrado** activado; el EPUB debe traer fuentes incrustadas
  compatibles. Los bytes de cada familia se leen a PSRAM y se cachean por
  tamaño; un EPUB con muchas familias puede ocupar varios cientos de KB de
  PSRAM.
- Render: en placas con PSRAM y páginas sin imágenes, el paso de grises usa
  dos planos a la vez y elimina una pasada de render (#4601); el lector
  reutiliza el EPUB abierto en vez de reabrir el ZIP (#4619). Falta medir la
  mejora y revisar el ghosting en hardware.
- Caché: sube la versión de las secciones y de las fuentes incrustadas
  (77/20). Tras actualizar, la primera apertura de cada libro reconstruye sus
  secciones; es esperado y ocurre una sola vez por libro.
- Biblioteca: los títulos largos se ajustan en varias líneas; los BMP nativos
  de 4 bits ya no salen lavados; los iconos de la cabecera se alinean con el
  texto.
- Flash: se elimina la lista de glifos Adobe y se recortan las features de
  FreeType que no usamos.
- OPDS/TLS: llega el fix completo de reserva de registro TLS y rango de
  descarga (#4576); el fork ya llevaba la parte de `src/`, ahora upstream
  incluye también los parches de wolfSSL. El reserve de entradas OPDS cuenta
  la PSRAM.
- SD: errores de arranque clasificados y protección de guardados y
  transferencias USB frente a interrupciones. La detección de tarjeta y
  `unmount`/`remount` del fork se conservan.
- Barra de estado: se refresca de forma independiente en páginas con
  antialiasing; redondeo de AA corregido.
- Traducciones: upstream actualiza doce idiomas (#4624), incluidos ES/CA/VA.
  El fork adopta las traducciones de upstream para las cadenas que antes
  traducía por su cuenta (Sync On Sleep, pulsación larga, vocabulario, OPDS,
  fuente de la interfaz, índice de la biblioteca) y solo conserva las del
  perfil de batería.
- Sincronización: CrossPoint `92e8714a` → `a2b0d48b` (13 commits) y SDK
  `995d9bd5` → `de19f154` (27 commits, 4 ya adelantados). Se quitan de la
  tabla los PRs ya fusionados (CrossPoint #4576 y los commits del `main` del
  SDK hasta `a7eb4cc`); siguen SDK #218 y CrossPoint #3386 (ws397).
- Port: conflictos resueltos en `SDCardManager` (se conservan `StartupError`
  de upstream y `isCardPresent`/`unmount`/`remount` del fork), el stub
  `SdFat.h`, `OpdsBookBrowserActivity` (se elimina el hunk duplicado de
  #4576) y las traducciones ES/CA/VA. `patches/` regenerados contra
  `de19f154` / `a2b0d48b` y verificados con `git apply --check`.
- Build `paperdiy`: `firmware.bin` 5.658.768 B, 86,3 % de flash y 34,4 % de
  RAM. Build `ws397`: `firmware.bin` 5.638.320 B, 86,0 % de flash y 34,5 % de
  RAM. `paperdiy-test` y `ws397-test` compilan. Tests de host: 1157/1157;
  tests de host del SDK (SD, USB, OPDS, InputManager y su variante PaperDIY):
  OK.
- Smoke en hardware: PASS 25 pasos en PaperDIY (`20261126-203815`) y
  Waveshare 3.97 (`20261126-193226`, con unidad USB). El build de producción
  `ws397` arranca en Home y el de PaperDIY, flasheado tras el ciclo de power,
  también.
- PaperDIY: tras flashear, el aparato quedó en modo descarga en cada reset
  (el PM1 sujetaba GPIO0); se recupera con una pulsación corta de power. No lo
  causa el firmware, que nunca pide ese modo al PM1.
- Pendiente de hardware: fuentes `@font-face`, ghosting del camino PSRAM, SD
  sin tarjeta e inserción en caliente, unidad USB y catálogo OPDS grande.

## 2.0.0-12 — 2026-11-24

Primera release con dos placas: M5Stack PaperDIY y Waveshare
ESP32-S3-ePaper-3.97 (experimental). Sincronización con CrossPoint `92e8714a`
y FreeInk SDK `995d9bd5` más su `main` hasta `a7eb4cc`; M5GFX `0.3.0`.
Mantiene CrossPoint `2.0.0`.

- Waveshare 3.97: primera release con la placa. Cada release publica también
  `crosspoint-ws397-latest.bin` (imagen completa, se instala con esptool en
  `0x0`) y `crosspoint-ws397-<versión>-ota.bin` (actualización desde el
  lector). Activa la unidad USB (`Transferir archivos → Unidad USB`); con ella
  el heap libre baja de unos 209 KB a 172 KB. READMEs en los cuatro idiomas con
  una sección para la placa y nota de usuario
  [`15-waveshare-397.md`](docs/paperdiy/15-waveshare-397.md) ampliada.
- Smoke en hardware: `device_regression.py --board ws397` (capturas de
  800×480, SD `NO NAME`) y una segunda lectura OCR sin el tramado de la fila
  seleccionada, que el texto más pequeño de la Waveshare confundía.
- PaperDIY: en los catálogos OPDS con varias páginas, A/B vuelven a mover la
  selección; antes B cargaba la página siguiente y no se podía elegir nada.
  B en la última entrada carga la página siguiente y A en la primera, la
  anterior; la fila de pistas lo indica. A en la primera entrada abre la
  búsqueda también en la PaperDIY, que antes no reaccionaba. El mismo cambio
  aplica a la Waveshare 3.97, probado allí con el mismo catálogo. Las demás
  placas no cambian.
- Sincronización con CrossPoint `92e8714a` (10 commits desde `177d0694`):
  ajuste de fuente personalizada para la interfaz, selección de estilos de
  fuentes vectoriales por nombre de fichero, caché de prefijos TTF según el
  directorio sfnt, carpetas de diccionario con nombres de más de 31 bytes,
  cajas sombreadas legibles en EPUB, cabecera compacta de Home, detalle HTTP
  en errores al descargar plugins, limpieza de la caché DNS en el contexto
  TCP/IP y luz frontal apagada antes al dormir. El pin del SDK no cambia
  (`995d9bd5`). Conflicto resuelto en `SettingsActivity`: los popups siguen
  con refresco parcial, salvo cuando falla cargar una fuente de la interfaz y
  hay que redibujar el fondo.
- FreeInk SDK: se adelantan los 4 commits de `main` hasta `a7eb4cc` que
  CrossPoint aún no ha fijado. El login OPDS solo se envía al servidor
  configurado (también en la primera petición) y las credenciales no siguen a
  otro origen. Además, despierta el táctil de la Picco al arrancar. El
  explorador OPDS se adapta a la API nueva con el commit `15b04ea8` del PR
  de upstream #4576.
- PaperDIY: M5GFX `0.2.36` → `0.3.0`. En el bus y el panel EPD que usamos
  solo cambian comentarios; la versión trae además la nueva detección de
  placas, que no usamos porque configuramos el panel a mano.
- Waveshare ESP32-S3-ePaper-3.97 (experimental): envs `ws397` y `ws397-test`.
  Lleva los PRs de upstream CrossPoint #3386 y FreeInk SDK #218 (Alexey
  Pazyuk), todavía sin fusionar. En el SDK: el refresco HALF usa la secuencia
  rápida del fabricante, los raíles del panel se apagan tras la pasada de
  grises (solo ws397) y se añade `hasHorizontalKeys()`. Ver
  [`15-waveshare-397.md`](docs/paperdiy/15-waveshare-397.md).
- PaperDIY: en el teclado en pantalla, A/B recorren ahora todas las teclas en
  orden de lectura y saltan de fila al final de cada una; antes solo se
  llegaba a la primera columna. La fila de pistas de botones se mantiene en
  las placas de dos botones; en las de botonera lateral (ws397) se oculta.
- En placas donde Atrás y encendido son la misma tecla, Atrás actúa solo con
  pulsación corta. No afecta a la PaperDIY.
- Validado el 23/11/2026: `make smoke` PaperDIY PASS 25 pasos (run
  `20261123-173924`) y teclado probado a mano en las dos placas; ws397 en una
  unidad (arranque, lector, Ajustes, Wi-Fi, botonera, dormir y despertar con
  BOOT). El CI compila también `ws397`.
- Hardware: carcasa v21 en STL (`hardware/3d/v21/`): tapa trasera con
  hendidura para un anillo MagSafe (Ø 56,4/44,6 mm, 0,8 mm), marco frontal
  orientado boca abajo, barra basculante A/B y palanca del botón C
  (power), con vista previa. El remix `PaperDIY_kit_completo.3mf` se conserva
  como versión anterior.
- Licencias: el firmware compilado es GPLv3 (incluye wolfSSL). Las releases
  adjuntan `LICENSE` con los textos completos, los avisos de terceros y las
  revisiones del código y del SDK, y sus notas lo indican; se añadió a
  `v2.0.0-11`. Los READMEs distinguen código MIT y binario GPLv3, y el enlace
  de FreeInk apunta a su repositorio. La descripción de M5Burner incluye la
  licencia.
- M5Burner: descripción de la app al día y guardada en `m5burner/README.md`;
  `m5burner.json` usa el nombre del catálogo, `CrossPoint for PaperDIY
  (community port)`, el mismo que busca el aviso de actualizaciones, y
  `PACKAGE_README.md` añade funciones, actualizaciones bajo M5Launcher y
  limitaciones vigentes.
- `NOTICE` vuelve a registrar el commit de CrossPoint y el pin del SDK
  (estaban en `b6b7a6c1` / `77ae8c75`); `scripts/update_notice_pins.py` los
  actualiza en cada sync.

## 2.0.0-11 — 2026-11-22

Sincronización con CrossPoint `177d0694` y FreeInk SDK `995d9bd5`. Mantiene
CrossPoint `2.0.0`.

- CrossPoint `209cb53a` → `177d0694` (14 commits): Sync On Sleep, sesiones de
  lectura y sincronización de marcadores con servidores CrossPoint Sync;
  soporte de escrituras índicas sin HarfBuzz; reloj y batería normalizados en
  las cabeceras de los temas; progreso de lectura en Lyra; navegación de
  plugins en la WebUI; nombre del fichero en el popup del explorador;
  renombrar en la web conserva la extensión; la imagen de sleep se limpia al
  sustituirla; y fixes de recortes y BMP.
- SDK `634a3f8c` → `995d9bd5` (8 commits): nuevo Seeed reTerminal E1001,
  lectura de ficheros de la SD con límite de tamaño, y mejoras de refresco en
  modo oscuro y del driver UC8279C A4. Sin cambios previstos en PaperDIY.
- Conflictos resueltos: `BoardConfig.h` lista E1001 junto a PaperDIY;
  `HalPowerManager::readBatteryPercentage` (nuevo, usado por el Wi-Fi al
  dormir) pasa en PaperDIY por la presentación de batería del PM1 y el mutex;
  `main.cpp` conserva los dos includes. Upstream quitó
  `UiListActivity::cleanNextRefresh`; el fork lo mantiene para limpiar la
  página bajo el menú del lector.
- Traducción ES/CA/VA de `Sync On Sleep`.
- `patches/sdk.patch`, `patches/firmware.patch` y
  `patches/paperdiy-support.patch` regenerados contra `995d9bd5` / `177d0694`
  y verificados con `git apply --check`.
- Build `paperdiy`: `firmware.bin` 5.528.960 B, 84,3 % de flash y 34,1 % de
  RAM. `paperdiy-test` compila, 1027 tests de host y `make smoke` 25/25
  (`20261122-193337`).
- `2.0.0-11` solo cambia la cadena de versión y las traducciones respecto al
  árbol probado en el smoke; el build de producción se flasheó en el PaperDIY
  y arranca en Home con el estado del usuario.
- Hardware: smoke completo sobre `paperdiy-test`; pendientes ghosting (incluido
  el menú del lector), autonomía, sleep/wake, Sync On Sleep real, BLE real,
  Calibre completo y OTA completa.

## 2.0.0-10 — 2026-11-19

Sincronización con CrossPoint `209cb53a` y FreeInk SDK `634a3f8c`. Mantiene
CrossPoint `2.0.0`.

- CrossPoint `b6b7a6c1` → `209cb53a`: full-tone para imágenes en EPUB en
  EEGO/Picco, conservación de KOReader Sync al apagar Bluetooth, auto-sleep sin
  contar el tiempo bloqueado y limpieza de código muerto.
- SDK `77ae8c75` → `634a3f8c`: refresco rápido tras Gray3, overlay de grises,
  LUTs/drivers SSD2677 y UC8279C A4, y orden hold/release de pines en Picco.
  El port se reaplicó; no hay cambios de comportamiento previstos en PaperDIY.
- Conflictos resueltos: `HalStorage` conserva `ready`, `isCardPresent` y
  `remount`; `AboutActivity` mantiene la fila de batería sobre el nuevo
  `ITEM_COUNT`; `OtaUpdater` conserva el camino de Launcher.
- `patches/sdk.patch`, `patches/firmware.patch` y
  `patches/paperdiy-support.patch` regenerados contra `634a3f8c` / `209cb53a`
  y verificados con `git apply --check`.
- Build `paperdiy`: `firmware.bin` 5.446.032 B, 83,0 % de flash y 33,9 % de
  RAM. `paperdiy-test` compila y `make smoke` 25/25 (`20261119-120845`).
- `2.0.0-10` solo cambia la cadena de versión respecto al árbol probado en el
  smoke; el build de producción se flasheó en el PaperDIY y arranca en Home
  con el estado del usuario.
- Hardware: smoke completo sobre `paperdiy-test`; pendientes ghosting,
  autonomía, sleep/wake, BLE real, Calibre completo y OTA completa.

## 2.0.0-9 — 2026-11-18

Sincronización con CrossPoint `b6b7a6c1` y FreeInk SDK `77ae8c75`. Mantiene
CrossPoint `2.0.0`.

- CrossPoint `490813ff` → `b6b7a6c1`: botones laterales en páginas de
  diccionario, liberación de cachés de fuentes al cerrar capítulos, opción de
  Recientes solo con libros abiertos, mensaje de error OPDS con redirects,
  auto-sleep y UID de EEGO A4, upload app-only de Picco y versión branch+hash.
- SDK `3f3e4c1` → `77ae8c75`: nuevo `InputManager` con supresión del chord A+B,
  listas interactivas, mejoras de pantalla para Picco/EEGO y cabeceras de
  `SecureNet`. Port reaplicado sobre el pin nuevo.
- PM1: el bus I²C se serializa con `I2cBusLock` entre las tareas de render y
  loop, se configura una sola vez y el estado de batería se cachea durante
  `BATTERY_POLL_MS`. Evita reinit y lecturas entre tareas.
- `Display Refresh` eliminado de Ajustes (upstream); las guías usan `Refresh
  Screen` y `Refresh Frequency`.
- Traducciones ES/CA/VA para las nuevas cadenas de Recientes; ayuda de
  recuperación CA/VA alineada con `-ota.bin`.
- Build `paperdiy`: `firmware.bin` 5.446.272 B, 83,0 % de flash y 33,9 % de
  RAM. Tests: 935 host, `paperdiy-test` compila y `make smoke` 25/25
  (`20261118-132153`).
- Hardware: smoke completo sobre `paperdiy-test`; pendientes ghosting,
  autonomía, sleep/wake, BLE real, Calibre completo y OTA completa.

## 2.0.0-8 — 2026-11-16

Sincronización con CrossPoint `490813ff` y FreeInk SDK `3f3e4c1`, más los
arreglos de validación del port. Mantiene CrossPoint `2.0.0`.

- CrossPoint `36b9430e` → `490813ff`: desambiguación de gestos del botón power
  en reinicios suaves, arreglos varios de lector, Home, WebDAV, descarga de
  fuentes y servidor web, y stats de flash/RAM en CI.
- SDK `a8acebf` → `3f3e4c1`, con el port de PaperDIY reaplicado y el nuevo
  `InputManager` de gestos. Los pulsos del PM1 se normalizan como clicks
  (duración 0) y el click que despierta no se reenvía a la app.
- Perfil de batería: el cambio Kit/Extendida se aplica en caliente desde la UI
  y desde la web, sin reinicio. Se persiste en `settings.json` con validación
  y fallback a `Kit original`.
- Traducción española de `Display Refresh`.
- Docs: pins de sync, estado de release/M5Burner, checklist de hardware y
  resultados del smoke.
- Build `paperdiy`: `firmware.bin` 5.445.184 B, 83,0 % de flash y 33,9 % de
  RAM. Tests: 18 Python, 933 host, PMIC PaperDIY y `make smoke` 25/25.
- Hardware: wake-click/A+B, SD en caliente, persistencia y cambio web del
  perfil de batería validados. Pendiente el salto visual de la curva con
  batería <90 % y la autonomía.

## 2.0.0-7 — 2026-11-15

Corrección de la presentación de batería en PaperDIY. Mantiene CrossPoint
`36b9430e` y FreeInk SDK `a8acebf`.

- El PM1 no tiene coulomb counter y la tensión de carga no sirve para estimar
  el estado de carga. Mientras hay USB, el porcentaje se congela en el último
  valor de descarga; al completar la carga muestra 100 %.
- Tras desenchufar, se mantiene el último valor durante ~2 min para que la
  celda se relaje, y después vuelve a la curva de descarga.
- El último porcentaje de descarga se guarda en NVS, así que sobrevive al
  apagado y a un arranque mientras carga.
- Hook `BATHOLD` solo en `paperdiy-test` para verificar el camino de retención.
- Build `paperdiy`: `firmware.bin` 5.438.679 B, 83,0 % de flash y 33,9 % de
  RAM. `paperdiy-test` compila. Tests de batería 5/5.

## 2.0.0-6 — 2026-11-15

Revisión sobre CrossPoint `2.0.0` (`36b9430e`) y FreeInk SDK `a8acebf`.
Mantiene el esquema `<CrossPoint X.Y.Z>-<N>`.

- CrossPoint `622e5de9` → `36b9430e`: mejoras de refresco EPD para todos los
  paneles, optimizaciones TTF, profundidad de bits XTC, chevron de página
  anterior y los fixes de la sync anterior (Controles agrupados en la web y
  scroll de `OptionPopup`).
- SDK: `6a208c0c` → `a8acebf`. Se reaplicó el port de PaperDIY y se resolvieron
  los conflictos de la política PSRAM y de `GfxRenderer` (ventana de refresco).
- Batería: log de descarga en `/battery-log.csv` (muestra cada 5 min, rotación
  a 1 MB), descarga por serie con `CMD:BATLOG` y modo de page-turning autónomo
  en `paperdiy-test` con contador `pages`.
- Curva de la 604050 de 1500 mAh medida con una descarga real de **45,4 h y
  5.448 páginas** (30 s/página, sin WiFi). Ancla superior en **4,10 V en
  reposo** y anclajes inferiores ajustados para no mostrar 0 % durante horas.
- Nuevo ajuste **Ajustes > Sistema > Perfil de batería**: `Kit original
  (140 mAh)` por defecto o `Extendida (1500 mAh)`. Solo cambia la curva del
  porcentaje; la carga no cambia.
- Lecturas de batería del PM1 serializadas en la HAL y `About` usando el mismo
  camino.
- Build `paperdiy`: `firmware.bin` 5.438.295 B, 83,0 % de flash y 33,9 % de
  RAM. `paperdiy-test` compila. Tests de batería 5/5; test de selección y
  `OptionPopup` OK.

## 2.0.0-5 — 2026-11-12

Revisión de mantenimiento sobre CrossPoint `2.0.0` (`fa17b9ca`) y FreeInk SDK
`6a208c0c`, sin cambios de firmware. Mantiene el esquema
`<CrossPoint X.Y.Z>-<N>`.

- Corrige `test/test_release_license.py` para el SDK vendorizado: el mock de
  `git` incluye la llamada `cat-file -t` que distingue submódulo de árbol
  vendorizado. `scripts/sync-upstream.sh` preserva el test como archivo propio
  del fork.
- Tests Python 15/15.
- Build `paperdiy`: idéntico a `2.0.0-4` salvo la cadena de versión;
  `firmware.bin` 5.432.192 B, 82,8 % de flash y 33,9 % de RAM.
- Smoke de hardware repetido sobre las mismas fuentes (`paperdiy-test`, run
  `20261112-124506`): **PASS, 25 pasos**. El build de producción `2.0.0-5` se
  flasheó y arranca en Home.

## 2.0.0-4 — 2026-11-12

Cuarta revisión del port sobre CrossPoint `2.0.0` (`fa17b9ca`) y FreeInk SDK
`6a208c0c`. Mantiene el esquema `<CrossPoint X.Y.Z>-<N>`. Commit de sync:
`f82a332f` en `paperdiy-next`; merge en `paperdiy`: `1c420918`.

- CrossPoint `8276d518` → `fa17b9ca` (16 commits): Controles reorganizado en
  submenús (botón de encendido, botones frontales, laterales y gestos), OPDS
  movido a File Transfer, ajuste «Mostrar extensiones de archivo», corrección
  de rotación de capturas, margen inferior del lector con barra de progreso,
  contador de página en la última página, sin división de palabras en títulos,
  redondeo de avances TTF, PageLink a cero, tokens de plugin, credenciales
  WebDAV, Basic auth en clipping sync, marcas hebreas/árabes en el diccionario
  y caché de portadas del Home.
- FreeInk SDK sin cambios (`6a208c0c`). La `main` del SDK ya está en `e637713`
  e incluye `d2600e9`, que corrige el límite de cabeceras de SecureNet; se
  adopta cuando CrossPoint mueva el pin.
- Traducciones nuevas al español para los grupos de Controles, extensiones de
  archivo y descripción de OPDS; las guías recogen las rutas nuevas de
  Controles y OPDS.
- Build `paperdiy`: `firmware.bin` 5.432.192 B, 82,8 % de flash
  (5.426.903 / 6.553.600 B) y 33,9 % de RAM (110.932 B).
- Tests host 922/922.
- Smoke determinista en PaperDIY real (`paperdiy-test`, `2.0.0-4`, run
  `20261112-115404`): PASS 25 pasos (Home, explorador, page turn, menú, TOC,
  enlaces, nota al pie, cancelación de recorte y diccionario). El build de
  producción `paperdiy` (`2.0.0-4`) se flasheó y arranca en Home.
- `patches/sdk.patch`, `patches/firmware.patch` y
  `patches/paperdiy-support.patch` regenerados y verificados con
  `git apply --check` contra `fa17b9ca` / `6a208c0c`.
- Pendiente de validación física: ghosting/autonomía, sleep/wake, emparejamiento
  BLE real, envío Calibre completo y una instalación OTA completa. Riesgos y
  estado en `docs/paperdiy/10-fork-maintenance.md`.

## 2.0.0-3 — 2026-11-10

Tercera revisión del port sobre CrossPoint `2.0.0` (`8276d518`) y FreeInk SDK
`6a208c0c`. Sustituye a `2.0.0-2` y mantiene el esquema de versión
`<CrossPoint X.Y.Z>-<N>`. Commit de sync: `c50630b0` en `paperdiy-next`.

- CrossPoint `f8db833f` → `8276d518` (3 commits): Home pinta la rejilla de
  portadas en un solo refresco con caché caliente; TLS vuelve a pedir registros
  de 2 KB (`HAVE_MAX_FRAGMENT`) con fallback a 16 KB; actualización del SDK para
  descargas de fuentes.
- FreeInk SDK `ac146e4` → `6a208c0c` (1 commit): SecureNet descarta cabeceras
  `Content-Security-Policy` sobredimensionadas de GitHub en vez de fallar.
- Build `paperdiy`: `firmware.bin` 5.428.032 B, 82,7 % de flash
  (5.422.747 / 6.553.600 B) y 33,9 % de RAM.
- Tests host 914/914; tests host de SecureNet OK.
- Smoke por serie en PaperDIY real (`paperdiy-test`, `2.0.0-3`): arranque, Home,
  navegación A/B, lector con 9 page turns, OTA sin actualizaciones, catálogo y
  descarga/instalación de una fuente, orientación, OPDS con descarga y borrado
  del EPUB, USB MSC (DABI, escritura/lectura y expulsión), BLE activado/escaneo
  y servidor de Calibre inalámbrico. El build de producción `paperdiy` se
  flasheó y arranca en Home.
- `sdk-baseline` recreada en `6a208c0c`; `patches/sdk.patch`,
  `patches/firmware.patch` y `patches/paperdiy-support.patch` regenerados y
  verificados contra `8276d518` / `6a208c0c`.
- Añadido `make smoke`: runner determinista con fixtures EPUB/StarDict,
  aserciones OCR, backup/restore del estado y `--restore-hold` para el ciclo de
  power. Ver `docs/paperdiy/14-device-regression.md`.
- Pendiente de validación física (no repetida en esta release):
  ghosting/autonomía, sleep/wake, emparejamiento BLE real, envío Calibre
  completo y una instalación OTA completa. Riesgos y estado en
  `docs/paperdiy/10-fork-maintenance.md`.

## 2.0.0-2 — 2026-11-09

Segunda revisión del port sobre CrossPoint `2.0.0` (`f8db833f`) y FreeInk SDK
`ac146e4`. Mantiene el esquema de versión `<CrossPoint X.Y.Z>-<N>` y publica
las mismas dos imágenes que `2.0.0-1`.

- CrossPoint actualizado de `818a1540` a `f8db833f` (3 commits): la selección
  de palabras para enlaces y footnotes reutiliza la del diccionario y respeta
  el formato; corregido el subrayado al seleccionar en clipping; el catálogo
  de Manage Fonts incluye `NotoSansCJKJP` (aparecerá cuando se republique el
  manifiesto externo de fuentes).
- FreeInk SDK actualizado de `fb7e926` a `ac146e4` (8 commits): correcciones
  de EEGO A4 (pantalla grisácea en idle, estabilidad Gray3, toque en el borde
  inferior, arranque del táctil en background y brillo del frontlight). No
  cambia el comportamiento esperado del PaperDIY; los parches se reaplican
  limpios.
- El overlay de `scripts/sync-upstream.sh` conserva `.agents/rules/release-versioning.md`,
  `lib/expat` y `test/firmware_version`; las líneas del fork en
  `.agents/README.md` y los `CMakeLists` las añade
  `scripts/apply_downstream_overlay.py`. Si upstream toca `lib/expat`,
  `.gitattributes`, `.gitignore` o `LICENSE`, el sync se detiene en vez de
  pisar la versión nueva.
- `patches/sdk.patch`, `patches/firmware.patch` y
  `patches/paperdiy-support.patch` regenerados contra `ac146e4` / `f8db833f`;
  `git apply --check` limpio sobre `sdk-baseline` y `main`.
- Build `paperdiy` correcto: `firmware.bin` 5.427.376 B y 82,7 % de uso de
  flash (5.422.079 / 6.553.600 B). Tests host 914/914 en serie.
- Smoke en un PaperDIY real (09/11): arranque, Home, lector, page turn,
  recorte multipalabra con A/B, selector de enlaces con subrayado, TOC,
  orientación, About y USB MSC. Sleep/wake no se repitió; el camino de
  energía no cambia en este sync. Quedan pendientes ghosting físico,
  autonomía y Wi-Fi/OPDS/OTA/BLE con esta base.

## 2.0.0-1 — 2026-11-08

Primera release con el esquema de versión `<CrossPoint X.Y.Z>-<N>`:
CrossPoint `2.0.0` (`818a1540`) y revisión 1 del port. Es corta porque el
campo de versión de M5Burner no admite cadenas largas. Sustituye a `v2.1.0`,
que se retiró porque su número no correspondía a ninguna versión de
CrossPoint. Un PaperDIY en 2.1.0, standalone o bajo M5Launcher, ve 2.1.0
como más nueva: hay que actualizarlo una vez a mano.

- La OTA de GitHub y el aviso de Launcher comparan versión de CrossPoint,
  revisión del port y RC (`FirmwareVersion`, con tests de host).
- La release publica solo dos `.bin`: `crosspoint-paperdiy-latest.bin`
  (imagen completa para M5Burner, M5Launcher y esptool, con enlace `latest`
  permanente) y `crosspoint-paperdiy-<versión>-ota.bin` (solo para la OTA
  standalone). Desaparecen `firmware.bin`, los `.bin` de Launcher solo-app y
  `scripts/make_launcher_package.py`: Launcher instala la imagen completa.
- La URL de releases del fork se fija en `platformio.ini`, así que un build
  local busca actualizaciones en este repo igual que el de CI.
- Un PaperDIY en v0.1.0 busca el asset con el nombre antiguo y no verá esta
  actualización: hay que instalarla una vez a mano.
- Si guardaste en Favoritos de Launcher el enlace a
  `PaperDIYReader-launcher.bin`, cámbialo por
  `…/releases/latest/download/crosspoint-paperdiy-latest.bin`.

### Aviso de actualización bajo M5Launcher

- Bajo M5Launcher vuelve `Verificar actualizaciones`, solo como aviso: busca
  `CrossPoint for PaperDIY (community port)` en LauncherHub (réplica de
  M5Burner) y, si hay versión nueva, ofrece `Salir a M5Launcher` para
  instalarla desde `OTA`, y recuerda borrar la versión anterior: Launcher
  instala cada versión junto a la vieja. El lector sigue sin escribir en la
  flash bajo Launcher; la actualización por SD sigue oculta.
- Validado en un PaperDIY con M5Launcher 3.0.0 con un build temporal: aviso,
  salida con tecla A, por deep sleep y por reset del PM1. Falta probarlo con la
  app publicada en M5Burner.

## 2.1.0 — 2026-11-08 (retirada, ver 2.0.0-1)

Primera release sobre CrossPoint `818a1540`. Incluye el sync del motor, la
actualización de expat/ArduinoJson/NimBLE/M5GFX y las correcciones encontradas
en la prueba de hardware. El detalle está en las entradas siguientes.

- Build `paperdiy` correcto y 905/905 tests host.
- Smoke validado en un PaperDIY real: arranque, Home, menús, About, lector,
  paginación, orientación vertical/horizontal, USB MSC, diccionario StarDict y
  `/Vocabulary.txt`.
- Pendiente: Wi-Fi/OPDS/OTA, BLE, ghosting físico y autonomía.

## 2026-11-08 — correcciones de la prueba en hardware

- `VocabularyStore`: elimina el terminador NUL de las definiciones StarDict y
  ya no marca `definition_truncated` cuando el único recorte era ese byte.
- Traducido al español el nuevo ajuste `Guardar vocabulario`.
- Verificado en un PaperDIY real: arranque, Home, menús, About, lector,
  paginación, orientación vertical/horizontal y USB MSC. Diccionario StarDict
  y `/Vocabulary.txt` probados con un diccionario de prueba.

## 2026-11-08 — dependencias

- expat vendorizado actualizado de 2.7.3 a 2.10.0. El firmware usa el RNG del
  ESP32 para la sal del hash (`lib/expat/esp_random_shim.c`); los tests host
  que compilan expat incluyen ahora `xcs.c`.
- ArduinoJson 7.4.2 → 7.4.3 y NimBLE-Arduino 2.5.1 → 2.5.2.
- M5GFX 0.2.33 → 0.2.36 dentro de la serie 0.2.x; no se sube a 0.3.0 por el
  cambio de semántica de rotación. Build correcto; falta validar pantalla,
  rotación y refresco en hardware.

## 2026-11-08 — upstream `818a1540`

- CrossPoint actualizado de `5d731041` a `818a1540` (9 commits): historial de
  vocabulario del diccionario, `FtFont` compartido entre tamaños de la misma
  fuente, exclusión de carpetas especiales de la Library, fixes de portadas en
  Home/Classic y de navegación del diccionario.
- SDK sin cambios: sigue en `fb7e926`; `patches/sdk.patch` no cambia.
  `patches/firmware.patch` regenerado contra `818a1540`.
- El overlay de `scripts/sync-upstream.sh` conserva ahora `m5burner/`.
- Build `paperdiy` correcto: firmware 5.413.083 B, 82,6 % de la partición de
  app. Falta el smoke test en una unidad real antes de mergear a `paperdiy`.

## 2026-11-07 — compatibilidad con M5Launcher

- Añadido `src/platform/LauncherEnv`: detecta el firmware residente de
  [bmorcelli/Launcher](https://github.com/bmorcelli/Launcher) por su partición
  `APP_TEST` y lee la configuración de arranque de Launcher (`DDLB`,
  `LauncherOnKey`, `LauncherKeyLvl`), que registra en el log de arranque.
- Nuevo `Ajustes > Sistema > Salir a M5Launcher`, visible siempre bajo
  Launcher y adaptado a su modo de arranque: con tecla configurada pide
  mantenerla y reinicia con ella pulsada (`LauncherExitActivity`); sin tecla
  usa un deep sleep de 1 ms o, si `DeepSleep starts Launcher` está desactivado,
  un reset del ESP32 a través del M5PM1 (`SYS_CMD 0xA2`), que el bootloader ve
  como encendido.
- Documentada la configuración recomendada para despertar directamente en el
  lector: `CFG > GPIO on boot starts Launcher` = A. El sueño del PaperDIY es un
  apagado del PM1, así que despertar es un encendido; por defecto Launcher se
  muestra en cada encendido y `DeepSleep starts Launcher` no lo cambia. Con
  tecla configurada, el bootloader solo abre Launcher si A está pulsado.
- Bajo Launcher no se entra en el modo recuperación por SD al arrancar con A
  pulsado: es la forma de abrir Launcher.
- Bajo Launcher se ocultan `Buscar actualizaciones` y `Actualizar firmware por
  tarj. SD`; `OtaUpdater` y `FirmwareFlasher` rechazan escribir particiones OTA
  para no pisar otras apps ni el registro de Launcher.
- Nuevo `scripts/make_launcher_package.py` y `make launcher`: empaqueta el
  `firmware.bin` solo de aplicación como
  `PaperDIYReader-<versión>-launcher.bin` y genera el alias estable
  `PaperDIYReader-launcher.bin`. El workflow de release publica ambos; para
  instalar y actualizar hay que usar siempre el alias estable, porque Launcher
  crea una app por nombre de archivo y el archivo versionado crearía una app
  nueva.
- Documentación en `docs/paperdiy/13-m5launcher.md` (ES/EN) con instalación,
  actualización, salida a Launcher y notas de particiones.
- Validado en hardware (07/11/2026) con M5Launcher 3.0.0: instalación por
  consola serie (`flash firmware`), arranque, reentrada y actualización con
  `flash overwrite` conservando la SD y la posición de lectura. Salida a
  Launcher validada en los tres modos (deep sleep, reset del PM1 y tecla A).
  Con tecla A, suspender y encender arranca el lector directamente.
- Publicado el release `v0.1.0` con el `.bin` de Launcher y el factory
  image. Instalación limpia validada: borrado de 16 MB, M5Launcher 3.0.0
  oficial e instalación del asset desde la SD; la partición `paperd` coincide
  byte a byte con el release (`sha256 05f68e10…`) y se conservan los datos de
  la SD (`/.crosspoint/`) y la configuración de Launcher (`/config.conf`).

## 2026-11-06 — paquete M5Burner

- Añadido `m5burner/m5burner.json`, README de publicación y
  `scripts/make_m5burner_package.py`: genera un `.bin` para el diálogo Publish
  de M5Burner y un ZIP (`m5burner.json`, `firmware/`, portada, README y
  `LICENSE`) para la ruta de repositorio/PR.
- El paquete usa solo el build `paperdiy`; no incluye `paperdiy-test` ni
  credenciales NVS.
- `scripts/build_release_license.py` entiende el SDK vendorizado (no submódulo)
  y toma la revisión de `NOTICE`, necesario para el `LICENSE` GPLv3 del paquete.
- Checklist legal/publicación en `m5burner/README.md`: fuente por tag, avisos,
  LPPL pendiente y revisión de M5Stack.
- M5Burner usa versionado propio independiente de CrossPoint: primera
  publicación `0.1.0`; la base upstream va en la descripción.

## 2026-11-06 — upstream `5d731041` y SDK `fb7e926`

- CrossPoint actualizado de `bb93a462` a `5d731041` (About con tamaño/usado/libre
  de la SD).
- FreeInk SDK actualizado de `5e94fe7` a `fb7e926` (38 commits): mejoras de
  BLE HID, SD, táctil EEGO/Picco, waveforms Murphy y varios fixes.
- Conflictos resueltos en `BoardConfig.h` (renombrado de-link → Silkscreen
  conviviendo con PaperDIY) y en `AboutActivity` (filas SD + batería PM1 +
  controlador en vivo; 15 filas).
- `paperdiy` y `paperdiy-test` compilan; tests host de BLE, SD e InputManager
  pasan; About muestra SD 7,4 GB / 550 MB / 6,9 GB y batería 4,10 V / 100 %.
- `sdk.patch` y `firmware.patch` regenerados contra `fb7e926` y `5d731041`, y
  verificados aplicándolos sobre árboles limpios (pre y post-imagen).
- Las traducciones propias pasan a `firmware.patch`; el overlay ya no pisa
  `lib/I18n/translations` de upstream.
- `FirmwareBoardTag` reconoce el nuevo flag `FREEINK_DEVICE_SILKSCREEN`.

## 2026-11-06 — bring-up BLE

- El Keychron Q1 Pro no es un periférico BLE HID: no aparece en un escaneo
  CoreBluetooth del Mac y tampoco en el del PaperDIY; usa Bluetooth Classic,
  que el ESP32-S3 no soporta.
- Se levantó un teclado HID BLE de prueba en macOS con CoreBluetooth
  (`PaperDIY Test Keyboard`). El PaperDIY lo ve en el escaneo, pero el
  emparejamiento falla con `Pairing failed` (NimBLE `0x508`) incluso probando
  Secure Connections y sin cifrado. Falta un mando BLE real para cerrar la
  validación.
- El build de diagnóstico usó `FREEINK_BLE_HID_SHOW_UNNAMED_DEVICES`,
  `CONFIG_BT_NIMBLE_EXT_ADV` y `FREEINK_BLE_HID_SCAN_DEBUG`; se revirtió. El
  equipo queda con `paperdiy-test` normal y BLE desactivado.

## 2026-11-06 — sincronización con upstream `bb93a462`

- CrossPoint actualizado de `308cd522` a `bb93a462` (6 commits): remapeo de
  botones al soltar, `HalDisplay::controllerName()`, navegación/previsualización
  rotada, ajuste “Orient Side Buttons” y captura en EEGO A4.
- SDK FreeInk sin cambios de pin (`5e94fe7`); `sdk.patch` se reaplicó limpio.
- `firmware.patch` aplicó con un conflicto en `AboutActivity`: se combinó el
  nombre de controlador en vivo de upstream con la lectura de VBAT/estado del
  PM1 del fork.
- `paperdiy` y `paperdiy-test` compilan. Tests de remapeo y orientación pasan.
  Smoke test en hardware: arranque, Home, A/B, lectura y `About`
  (VBAT 4,08 V, 90 %, `LovyanGFX EPD`).
- `sdk.patch` y `firmware.patch` regenerados contra las bases nuevas y
  verificados con `git apply --check` sobre árboles limpios.
- KOReader Sync validado antes del sync contra un servidor KOSync local:
  autenticación, pull sin progreso, subida, comparación y aplicación de
  progreso remoto (página 13→17). Credenciales de prueba eliminadas después.

## 2026-11-06 — lectura larga y tiempos de refresco

- Lectura larga automatizada por USB: 250+ cambios de página (spines 10→24,
  varios capítulos) sin reinicios, errores de render ni fugas. Heap libre
  120,6–120,8 KB y PSRAM ~6,36 MB; mínimo transitorio de heap 81,7 KB.
- Tiempos medidos con los logs `ERS` (página completa, una sola base B/W porque
  el log no muestra pasada de grises): `fast` 569–620 ms de display (total
  651–726 ms); `text` limpio 1538–1542 ms (total 1637–1651 ms). Prewarm
  38–58 ms; render B/W 49–59 ms.
- `quality` no lo usa el port (`Full/Half` van a `epd_text`). Con un mapeo
  temporal `Half→quality` el refresco limpio midió 1538 ms, prácticamente igual
  que `text`; el código se restauró después de medir.
- La inyección `CMD:KEY` no reinicia el temporizador de actividad: a los 10 min
  el equipo se auto-suspendió en plena prueba y el USB desapareció. Power
  despertó conservando la página. Para pruebas largas hay que poner
  `Auto suspensión = Nunca` o hacer que el comando cuente como actividad; el
  ajuste se restauró a 10 min.
- La captura por serial devuelve el framebuffer: la estabilidad está validada,
  pero el ghosting físico tras la lectura larga sigue pendiente de revisión
  visual.

## 2026-11-05 — validación OPDS, fuentes y energía

- OPDS validado con Project Gutenberg: alta del servidor por la API web,
  navegación del catálogo, descarga de *Pride and Prejudice* a la raíz de la
  SD y lectura posterior. Standard Ebooks devuelve 401 y requiere
  credenciales.
- Estrés de paginación: 96 cambios de página sin entradas perdidas, reinicios
  ni fugas de heap/PSRAM. Página normal ~0,86 s; refresco completo cada 5
  páginas ~1,8 s (EPUB de texto, ruta B/W).
- Cambio de tamaño de fuente 14/16 pt y reflow verificados.
- BLE: el escaneo de mandos funciona; falta emparejar un mando real.
- CrossPoint Sync: pantalla de configuración correcta; falta probar el sync
  con credenciales.
- Auto-suspensión a 1 min con sleep screen de portada (`Fondo = Portada`,
  `Modo = Ajustar`); power despierta y conserva la página.
- Energía: A+B con USB en el equipo de prueba apagó vía PM1 y A no despertó;
  power encendió conservando la página. Corregida la nota de testing.
- La captura serial devuelve el framebuffer, no el ghosting físico del panel.
  Revisión visual tras 24 páginas: sin ghosting apreciable; falta lectura
  muy larga. El contador de páginas pasó de 1/35 a 1/50 al completarse la
  construcción de la sección.

## 2026-11-04 — sincronización con upstream

- CrossPoint actualizado a `308cd522` (18 commits): web/plugins, diccionario,
  bidi, selección de texto, fuentes TTF, traducciones y avisos de licencia.
- FreeInk SDK vendorizado en `5e94fe7`.
- `sdk.patch` y `firmware.patch` reaplicados sin conflictos.
- `scripts/sync-upstream.sh` recupera `patches/` tras cambiar a `main` y limpia
  el SDK vendorizado antes de inicializar el submódulo.
- Añadida la carcasa 3D `hardware/3d/PaperDIY_kit_completo.3mf`, un remix del
  modelo oficial del M5Stack PaperDIY Complete Kit (MIT).
- README principal, README de hardware, índice de documentación, guía de
  usuario y notas de hardware/port traducidos al inglés, chino simplificado y
  japonés (`*.en.md`, `*.zh-CN.md`, `*.ja.md`).
- Añadido el entorno `paperdiy-test` con `CMD:KEY` por USB y
  `scripts/paperdiy_serial.py` para capturas y pruebas de UI automatizadas.
- Corregida la recuperación de SD en caliente: reintentos de montaje y pantalla
  de error recuperable; al reinsertar la tarjeta reinicia y vuelve a Home.

## 2026-10-31 — refresco parcial y detección de SD

- `GfxRenderer::displayWindow()` y `HalDisplay::displayWindow()` exponen el
  refresco de una región; `LgfxEpdDriver` lo implementa sobre `Panel_EPD`
  empujando solo el rectángulo solicitado.
- `OptionPopup` refresca solo el diálogo y la tira de botones. Activado en
  Settings, File Browser, Library y el menú del lector. El resto de pantallas
  conserva el refresco completo.
- `SdPins.detect` (GPIO48 en PaperDIY, activo bajo) y
  `SDCardManager::isCardPresent()/remount()`. Al arrancar sin tarjeta se espera
  la inserción; en caliente se reintenta el montaje al insertar.
- Test host de SD ampliado con la lógica de card-detect.
- Log de diagnóstico de refresco parcial en `GFX`.
- El firmware se mantiene despierto mientras haya un host CDC USB conectado,
  para no competir con el auto-sleep durante desarrollo/flasheo.

## 2026-10-31 — batería, carga y PM1

- PaperDIY: curva de porcentaje propia para la celda de 140 mAh. El LGS4056H
  termina la carga y la celda queda en ~4,10 V; la curva genérica de 4,20 V
  mostraba 90 % con la batería llena. Ahora 4,10 V = 100 %.
- `About` muestra `VBAT`, porcentaje y estado de carga (charging/idle/USB) para
  diagnosticar la batería sin conectar el serial.
- El icono de rayo usa `CHG_STAT` real, no solo la presencia de USB.
- PM1: protección de baja tensión configurada a 3,4 V (`REG_BATT_LVP`).
- Log de arranque con `VBAT`, `VIN`, `5VOUT`, `PWR_SRC`, `PWR_CFG` y
  `GPIO_IN` para futuras calibraciones.
- Nota de hardware: el esquema K159 usa `R11=2K` en el LGS4056H (500 mA). Para
  la celda de 140 mAh era ~3,6C; una 604050 de ~2000 mAh queda en ~0,25C.

## 2026-10-31 — sincronización con upstream `b6605a51`

- `main` avanza de `31dc683f` a `b6605a51` (20 commits).
- SDK de FreeInk actualizado de `44427f8` a `2d383f8` (52 commits) y
  re-vendorizado; el port PaperDIY se reaplicó sobre la base nueva.
- Incluye mejoras de diccionario, fuentes, plugins, portal cautivo, imágenes
  de suspensión aleatorias y correcciones de red/UI de upstream.
- `patches/sdk.patch` y `patches/firmware.patch` regenerados contra las nuevas
  bases; `firmware.patch` ahora incluye también settings y UI propios.
- Build `paperdiy` correcto tras resolver el conflicto árbol/submódulo del SDK.

## 2026-10-31 — ajuste de ghosting al pasar página

- PaperDIY: se probó `cleanBankNeedsFreshBackground=true` con una LUT
  no-drive en `lutFastest`. No redujo el ghosting y añadía refrescos completos
  visibles, así que se revirtió.
- PaperDIY: `lutFast`/`lutFastest` usan ahora la waveform AA de ED047TC1 que
  ya usa el LilyGo T5 S3. Mantiene la base B/W y el plano de grises en el
  mismo offset de LUT, evita el flash negro de `lut_fast` y da un empuje
  específico a los grises del antialiasing.
- El intervalo de refresco limpio por defecto pasa de 15 a 5 páginas. La
  migración única también mueve el 1 heredado de la prueba anterior a 5 para
  evaluar la LUT con pasada rápida; después se respeta lo que elija el lector.
- `Settings > Display > Refresh Frequency` sigue permitiendo volver a 1 página.

## 2026-10-28 — primera validación PaperDIY

- Port de CrossPoint 2.0 a M5Stack PaperDIY K159:
  - perfil `M5PAPER_DIY` y `BoardPaperDiy`;
  - bus ED047TC1 en paralelo, rail EPD del M5PM1;
  - batería/carga por PM1 (VBAT, PWR_SRC, CHG_STAT);
  - botón power del PM1 como `BTN_POWER`;
  - shutdown en batería y deep sleep con wake A/B por USB;
  - framebuffer en PSRAM, OTA configurable y tag `paperdiy`.
- Fork downstream: `main` espejo de upstream, `paperdiy` de trabajo, SDK
  vendorizado y patches separados.
- Primera validación en hardware:
  - pantalla/UI correctas en vertical;
  - A/B, batería, SD FAT32 y lectura EPUB;
  - lectura de `Amar-o-depender.epub` y `Reconciliacion.epub`;
  - Wi-Fi, web UI y subida de libros verificadas.
- Fix de ghosting al abrir el menú del lector: la primera pintada usa
  `HALF_REFRESH` y limpia la página anterior; el resto de la navegación del
  menú sigue en `FAST_REFRESH`.
- Pendiente: OPDS, Calibre/KOReader Sync, consumo/autonomía, power/shutdown,
  wake, OTA y ghosting general tras muchas páginas.
