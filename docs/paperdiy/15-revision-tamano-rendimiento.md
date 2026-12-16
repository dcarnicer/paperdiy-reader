# 15 — Revisión adversaria: tamaño y rendimiento (2.1.0-7)

Revisión del 11/12/2026 sobre `paperdiy` en `f4d43ae1` (release `2.1.0-7`).
Documento histórico: los envs `ws397` de producción y `ws397-test` del fork que
menciona existieron hasta la retirada tras `2.1.0-9`; `[env:ws397]` sigue siendo
el env de desarrollo de upstream.

Método:

- Mapa del linker del build de release.
- Cinco revisiones independientes de solo lectura: datos estáticos, código y
  dependencias, render y panel, pipeline EPUB y SD, y arranque, energía y red.
- Cada hallazgo se contrastó con el código antes de entrar aquí.
- Trece builds de medida de `paperdiy` en un directorio temporal, sin tocar
  `.pio/` ni el árbol.

**No se ha probado nada en hardware.** Las verificaciones en la placa son
tareas para hacer.

Marcas usadas:

- **[M]**: medido en un build.
- **[C]**: cálculo exacto sobre los artefactos.
- **[V]**: mecanismo verificado en el código; la ganancia está sin medir.
- **[H]**: hipótesis.

1 kB = 1.000 B.

## Resumen

- La imagen ocupa 5.419.520 B de 6.553.600 (82,7 % del slot OTA).
- **Tamaño sin perder funciones (~166 kB).** Una línea de build en los envs
  del fork y recuperar el script de la web UI de upstream bastan para bajar a
  ~5,25 MB (80,2 %). Liberan además ~4,5 kB de RAM interna estática.
- **Tamaño con renuncias (~1 MB más).** Idiomas, tries de separación
  silábica y fuentes integradas son decisiones de producto.
- **Paso de página.** El panel se lleva ~85 % del tiempo. Cada página con
  antialiasing hace **dos pushes completos** al panel. En las páginas FAST
  (4 de cada 5) el segundo push no aporta nada que no pudiera ir en el
  primero, porque M5GFX convierte esos grises en un tramado blanco y negro.
  Juntarlos ahorra un push completo por página.
- **Batería.** Entre páginas la CPU nunca entra en light sleep: solo baja a
  80 MHz y sigue girando el loop. Es el mayor margen probable de autonomía,
  pero antes hay que medir el consumo (pendiente en el roadmap).

## Dónde está la flash

Bytes cargables por bloque (texto + rodata + IRAM + data), build de release:

| Bloque | kB | % |
|---|---:|---:|
| Fuentes bitmap integradas (16 NotoSans + 5 Ubuntu) | 944 | 17,5 |
| Aplicación (`src/`, sin fuentes ni web) | 871 | 16,2 |
| Librerías del proyecto (`lib/`, SDK, dependencias) | 765 | 14,2 |
| Traducciones de la UI (35 idiomas) | 470 | 8,7 |
| Tries de separación silábica | 352 | 6,5 |
| WiFi (blobs + supplicant) | 316 | 5,9 |
| Literales de cadena fusionados | 257 | 4,8 |
| Resto de ESP-IDF | 245 | 4,5 |
| Bluetooth (controlador + NimBLE) | 204 | 3,8 |
| wolfSSL | 179 | 3,3 |
| FreeType | 177 | 3,3 |
| lwIP / netif / mDNS | 159 | 3,0 |
| libc / libstdc++ / libgcc | 116 | 2,2 |
| Web UI incrustada | 110 | 2,0 |
| mbedTLS (lo arrastra el WiFi) | 66 | 1,2 |
| M5GFX | 59 | 1,1 |
| USB (TinyUSB / MSC) | 52 | 1,0 |
| Core Arduino | 45 | 0,8 |

El bloque de literales aparece en el mapa como `Wire.cpp.o`. No es Wire: el
linker fusiona ahí todas las cadenas del programa.

## Builds de medida

Todos parten del mismo árbol que la release. Δ es la diferencia con
`firmware.bin` de release (5.419.520 B).

| Variante | `firmware.bin` | Δ (B) | Nota |
|---|---:|---:|---|
| `-DLOG_LEVEL=1` | 5.375.744 | −43.776 | |
| `-DCORE_DEBUG_LEVEL=0` | 5.377.184 | −42.336 | Rutas absolutas en el binario: de 28 a 2 |
| Las dos anteriores | 5.333.328 | −86.192 | |
| `-DESP32_ARDUINO_NO_RGB_BUILTIN` | 5.396.512 | −23.008 | IRAM −3.912 B |
| Sin `M5GFX.cpp` (autodetección de placas) | 5.388.336 | −31.184 | Enlaza sin errores |
| `-DNOBYFOUR` | 5.411.920 | −7.600 | |
| **Conjunto de las cinco anteriores** | **5.274.608** | **−144.912** | 80,5 % del slot; RAM interna estática −4.548 B |
| Sin `-fstack-protector` | 5.348.848 | −70.672 | Decisión de seguridad (A7) |
| Sin `ENABLE_SERIAL_LOG` | 5.294.896 | −124.624 | Descartado: vacía el log de los informes de crash |
| `-DNO_GZIP` (PNGdec) | 5.417.856 | −1.664 | Descartado: no compensa |
| `-O2` global en vez de `-Os` | 6.546.720 | +1.127.200 | Descartado: 99,9 % del slot |

Con el `-O2` global, `GfxRenderer` crece un 51 %, `ParsedText` un 62 % y el
parser HTML un 55 %. Si alguna vez se quiere `-O2`, tiene que ser por
función.

## Coste de mantener cada cambio

Lo que se lleva entre syncs:

- `patches/firmware.patch` solo cubre `platformio.ini src lib/GfxRenderer
  lib/hal lib/JsonParser lib/I18n/translations` (ver `patches/README.md`).
- El SDK va en `patches/sdk.patch`.
- `scripts/` se copia entero desde `paperdiy` en cada sync
  (`scripts/sync-upstream.sh`).

Un cambio en `lib/Epub`, `lib/EpdFont` o `lib/I18n/*.cpp` **se pierde en el
próximo sync**. Para esos cambios hay dos opciones: mandarlos a upstream o
ampliar la receta del patch.

## A. Tamaño: configuración del fork, sin perder funciones

Todos van en `[env:paperdiy]` y `[env:ws397]` de `platformio.ini`, o en
`scripts/`. Coste de mantenimiento mínimo.

**A1. Logs de release a `LOG_LEVEL=1`.** [M −43.776 B]

- Hoy `[env:paperdiy]` y `[env:ws397]` compilan los `LOG_DBG` (662 llamadas);
  las release de upstream usan 1.
- `[env:paperdiy-test]` y `[env:ws397-test]` heredan
  `${env:paperdiy.build_flags}`. Hay que dejarlos en 2 con
  `-ULOG_LEVEL -DLOG_LEVEL=2` o reorganizar los flags comunes. Redefinir sin
  `-U` genera cientos de avisos `"LOG_LEVEL" redefined`.
- Pierdes las líneas DBG por serie y en el anillo de 16 líneas del informe de
  crash, que queda con INF y ERR. También las líneas `ERS Page render`, pero
  las medidas ya se toman con `paperdiy-test` (doc 12). `make smoke` usa OCR y
  comandos `CMD:`, no logs.
- Verificar: build y `make smoke`.

**A2. Logs del core Arduino fuera: `-DCORE_DEBUG_LEVEL=0`.** [M −42.336 B]

- Sin esa macro, cada `log_e` del core lleva formato, `__FUNCTION__` y la ruta
  absoluta del fichero.
- **Privacidad:** el `.bin` publicado lleva 28 rutas
  `/Users/<usuario>/.platformio-cores/...`. Con el flag quedan 2. Las que
  quedan (`i2c_ll.h`, `esp32-hal-uart.c`) podrían quitarse con
  `-fmacro-prefix-map` [H].
- Pierdes los mensajes `[E][Wire.cpp:...]` del core, útiles al depurar el PM1
  por I²C. No entran en el anillo de crash: ese anillo solo lo alimenta
  `logPrintf`.

**A3. Sin LED RGB fantasma: `-DESP32_ARDUINO_NO_RGB_BUILTIN`.** [M −23.008 B, IRAM −3.912 B]

- La variante `esp32s3` define `RGB_BUILTIN`, así que cada `digitalWrite`
  arrastra el driver RMT por si el pin es el LED.
- La PaperDIY no tiene ese LED. Es el interruptor documentado del propio core
  (`cores/esp32/esp32-hal-gpio.c`).
- No se pierde nada. La ws397 usa la misma variante (no medido).
- Verificar: botones, SD y panel en `make smoke`.

**A4. Quitar la autodetección de placas de M5GFX.** [M −31.184 B]

- pioarduino enlaza los objetos sueltos, así que `M5GFX.cpp` entra entero por
  su inicializador estático. Nada lo referencia: el driver solo usa
  `LGFX_Device`, `Bus_EPD`, `Panel_EPD` y `LGFX_Sprite`.
- Cambio: un script `pre:` propio del fork con
  `env.AddBuildMiddleware(lambda env, node: None, "*/M5GFX/src/M5GFX.cpp")`,
  en `extra_scripts` de `[env:paperdiy]`. Así se hizo en la medida; el build
  enlaza y no quedan símbolos `board_detect`.
- Solo afecta a paperdiy: la ws397 no enlaza M5GFX.
- Riesgo: si un bump de M5GFX necesitara ese objeto, el fallo sería al
  enlazar, no en silencio.
- Verificar en hardware: arranque, refresco FAST y HALF, y sleep.

**A5. Tabla CRC pequeña en el zlib de PNGdec: `-DNOBYFOUR`.** [M −7.600 B]

- Ocho tablas de 1 kB (cuatro big-endian, muertas en Xtensa) pasan a una.
- El CRC de los chunks PNG pasa a calcularse byte a byte; es despreciable
  frente al inflate.
- Verificar: portadas e imágenes PNG dentro de libros.

**A6. `scripts/build_html.py` está desfasado respecto a upstream.** [C −21.403 B]

- La copia del fork es anterior a upstream `057e16a4` ("minify web UI ...
  save 23KB") y no minifica JS ni CSS. `scripts/vendor/rjsmin.py` y
  `rcssmin.py` ya están en el árbol, sin usar.
- Por qué pasó: el sync copia `scripts/` entero desde `paperdiy`, y nada
  compara esa carpeta con `main`.
- Medida: con los dos scripts ejecutados en memoria sobre el `src/` actual,
  los assets pasan de 109.987 a 88.584 B. Por ejemplo, `FilesPage.html`
  baja de 35.520 a 25.635 B y `epub-optimizer.js` de 18.834 a 12.414 B.
- Cambio: `git checkout main -- scripts/build_html.py`. Reduce la
  divergencia en vez de aumentarla.
- Verificar en el navegador: File Transfer, Settings, Fonts y Plugins.
- Tarea de proceso: añadir a `upstream-sync` un
  `git diff main..paperdiy -- scripts/` revisado a mano. Hoy
  `generate_hyphenation_trie.py` también difiere (una línea de comentario).

**Total A1–A6:** ~166 kB (de 82,7 % a ~80,2 %) y −4,5 kB de RAM interna
estática. Esto último viene bien con el heap mínimo de ~2,7 kB visto en OPDS
(roadmap). Es un cambio de build: pasa por `firmware-handoff` y `make smoke`.

**A7. Decisión de seguridad: `-fstack-protector`.** [M −70.672 B]

- Viene de los flags del framework e instrumenta ~1.230 funciones.
- Se quita con `build_unflags`, no con `-fno-stack-protector` en
  `build_flags`.
- Pierdes el canario por función en el código que parsea EPUB, CSS y datos
  de red no confiables. La detección de desbordamiento de pila de FreeRTOS
  sigue activa.
- **Recomendación: mantenerlo**, salvo que haga falta el espacio.

## B. Tamaño: decisiones de producto

**B1. Idiomas de la UI.** [V; bytes del mapa]

- Son 470 kB para 35 idiomas, entre 7 y 25 kB cada uno; el inglés siempre
  está.
- `custom_i18n_builtin_langs` ya existe (`scripts/gen_i18n.py`): basta una
  línea por env, con la misma lista en paperdiy y ws397, porque CI compila los
  dos en una invocación y los ficheros generados se comparten.
- Ejemplos:
  - Quitar solo los 8 idiomas de alfabeto no latino (uk, kk, ru, he, be, bg,
    fa, ar): −153 kB.
  - Dejar solo los de Europa occidental: ~−340 kB.
- Pierdes esos idiomas en el selector. Un idioma guardado que ya no esté cae
  a inglés.
- Los README (4 idiomas) y `03-feature-matrix.md` anuncian 35 idiomas.
- Alternativa sin pérdida, de esfuerzo medio: guardar cada idioma comprimido
  y descomprimir el activo a PSRAM. Ahorra ~265 kB, pero toca `lib/I18n`, que
  no está en la receta del patch.

**B2. Tries de separación silábica.** [V]

- Ocupan 352 kB; el alemán solo, 206 kB. No hay selección en tiempo de build
  (`lib/Epub/Epub/hyphenation/LanguageRegistry.cpp`).
- La separación silábica viene **desactivada** por defecto
  (`hyphenationEnabled = 0`).
- Opciones:
  - Selección de idiomas en build, como en i18n: PR a upstream.
  - Cargar los tries desde la SD a PSRAM al abrir un libro de ese idioma.
- Lo que se pierde depende de los idiomas que se quiten.

**B3. Fuentes de lectura integradas.** [V; bytes del mapa]

- Ocupan 944 kB. Es la mayor reserva de espacio, y cualquier recorte se nota.
- Quitar las 4 negrita-cursiva: −191 kB. Esos textos caen a negrita y pierden
  la inclinación; además hay que invalidar las cachés de sección.
- Dejar un solo tamaño integrado y el resto por SD o TTF: −532 kB.
  `NOTOSANS_18` se usa también en diálogos de la UI.
- Comprimir las 5 Ubuntu de la UI, hoy 1-bit sin comprimir: ~−75 kB [H].
  Tienen que seguir en flash, porque USB Drive y las pantallas sin SD las
  usan.
- **Recomendación: no tocar** mientras A dé margen.

## C. Tamaño: código compartido (mejor como PR a upstream)

- **C1. `std::from_chars<float>` en `lib/Epub/Epub/css/CssParser.cpp`**
  (`tryParseNumber`). [V −20.566 B] Es la única referencia a `fast_float` de
  libstdc++ (`floating_from_chars.o`). Basta un parser decimal pequeño o
  `strtof` sobre una copia; `strtod` ya está enlazado. Ahorra lo mismo en el
  C3, así que es un buen PR.
- **C2. `sscanf` de enteros arrastra el motor de scanf con flotantes.**
  [V −9.632 B]
  - Los usos con enteros están en `ContentProtection/src/LcpLicense.cpp`
    (SDK) y `src/network/LcpDevice.cpp`.
  - Usar `siscanf` en esos sitios. No usar `--defsym=sscanf=siscanf`: el
    hook `CMD:TAP` de los builds de test (`src/main.cpp`) lee `%f`.
- **C3. `FrontlightPanelActivity` se enlaza sin frontlight.** [V −5,5 kB]
  `src/activities/ActivityManager.cpp` la crea sin comprobar la capacidad.
  Hay que envolverla en `#if FREEINK_CAP_FRONTLIGHT`, como pide
  `.agents/rules/hardware-resources.md`.
- **C4. LTO, sin probar.** [H] La toolchain lo trae, pero pioarduino solo lo
  activa con `custom_sdkconfig`, que esta placa no puede usar. Probarlo en un
  env de prueba con `-flto` a mano, `make smoke` y una auditoría de pilas.

## D. Rendimiento: paso de página

**D0. Medir primero.** No hay ninguna medida de una página de texto **con
antialiasing**: las dos tandas del doc 12 no ejecutaron la pasada de grises.
Con `paperdiy-test` y AA activado (el valor por defecto), capturar la línea
`Page render (tiled async): ... display= gray_render= gray_display= cleanup=
total=` de una página FAST y de una HALF. Sustituye las estimaciones de
abajo.

**D1. Un solo push al panel por página con AA.** [V] Es el mayor ahorro
percibido.

- Hoy:
  - El driver declara `GrayscaleBase::Separate`
    (`freeink-sdk/.../driver/LgfxEpdDriver.h`).
  - El lector empuja la base B/N, superpone los grises y vuelve a empujar el
    canvas entero.
  - En `epd_fast`, `Panel_EPD::_draw_pixels` (M5GFX) umbraliza cada píxel a
    0 o 15 con una matriz Bayer. Los grises 0x55 y 0xAA del AA salen como
    tramado blanco y negro (11/16 y 5/16 de negro).
- Consecuencias:
  - El búfer final es el mismo con uno o con dos pushes, así que el segundo
    es puro coste.
  - Las columnas 1–6 y 9–14 de `kFastLut` en
    `BoardPaperDiy/src/PaperDiyLgfxConfig.cpp` (el "AA nudge" del
    comentario) nunca se usan en modo FAST. Los grises reales solo salen en
    las páginas HALF (`epd_text`).
- Cambio:
  - El driver declara `Combined` y guarda la base sin empujarla.
    `displayGray` superpone y empuja una vez; `cleanupGrayscaleBuffers`,
    `display`, `displayWindow` y `deepSleep` empujan una base pendiente.
  - El lector ya tiene ese camino (`ReaderUtils::displayBaseWithRefreshCycle`,
    que usa la Paper Mono).
  - Va en `sdk.patch`. En las páginas de texto no cambia el lector.
- Ganancia:
  - Un push FAST completo por página: 569–620 ms medidos por push (doc 12).
  - En las páginas HALF, el segundo push en `epd_text` se midió en ~1,3 s
    (cómics).
- Riesgos:
  - Revisar los demás llamadores (`SleepActivity`, `BmpViewerActivity`,
    `XtcReaderActivity`).
  - Revisión visual de contraste y ghosting.
  - `REFRESH_5` se justificó por los dos pushes por página; con uno, vale la
    pena probar un intervalo mayor.
- Prueba previa sin código: desactivar el AA y comparar velocidad y aspecto
  en páginas FAST.

**D2. `cleanupGrayscaleBuffers` repite la expansión del canvas.** [V, ~56 ms medidos]

- Llama a `fillCanvasBW` y lo único que hace es eso. Todos los consumidores
  posteriores (`display` y `displayWindow`) rellenan el canvas antes de
  usarlo.
- Cambio: tres líneas en `sdk.patch`. Si se hace D1, queda incluido.
- Verificar: `cleanup=` cerca de 0 y abrir un menú sobre una página con AA.

**D3. La caché de glifos integrados se vacía en cada página.** [V]

- El scope de prewarm del render no acumula, así que al empezar borra la
  caché (`lib/GfxRenderer/FontCacheManager.cpp`). Cada página vuelve a
  descomprimir sus grupos: 38–58 ms medidos de prewarm.
- El prewarm en reposo de la página siguiente se tira con las fuentes
  integradas: el render siguiente vacía la caché.
- Cambios:
  - Pequeño: `getIdleLookaheadPages` devuelve 0 para las fuentes
    integradas.
  - Mayor: en PSRAM, dejar residentes los grupos descomprimidos (un estilo
    de NotoSans 14 ocupa ~87 kB).
- Va en `lib/GfxRenderer`, que está en la receta.
- Verificar: `prewarm=` con y sin pausa entre páginas.

**D4. El progreso se guarda en cada página.** [V]

- Tras cada página, y bajo el `RenderLock`, `ProgressFile::writeAtomic` crea
  `progress.bin.tmp`, escribe, hace flush, borra `progress.bin` y renombra.
  Son ~4 recorridos de directorio y varias escrituras de sector para 10 B.
- `.agents/rules/hardware-resources.md` ya pide que los guardados de
  progreso tengan debounce.
- Cambio: guardar N segundos después del último paso, y al salir, al dormir y
  al cambiar de capítulo.
- Riesgo: un corte del PM1 pierde hasta N segundos de progreso. El tmp y el
  rename vienen del issue #2275; no volver a escribir sobre el fichero con
  truncado.
- Medir antes: el tiempo entre `Rendered page in` y `Progress saved` en el
  log de `paperdiy-test`.

**D5. La página siguiente se lee dos veces de la SD.** [V]

- El prewarm en reposo carga la página N+1, la recorre y la descarta. Al
  pasar de página se vuelve a cargar.
- Cada carga reabre el fichero de sección por su ruta completa
  (`Section::loadPageAt`).
- Cambio: conservar el `Page` del prewarm y mantener abierto un handle de
  lectura mientras la sección esté completa.

**D6. Filas vacías al final de la forma de onda de texto.** [H]

- El `lut_text` de M5GFX tiene 12 filas que mueven tinta y 19 filas `~0u`
  que no hacen nada pero mantienen el escaneo y `waitDisplay()` bloqueado.
- Estimación: ~0,7 s de los 1,54 s de cada push `epd_text` (páginas HALF y
  de imagen).
- No se sabe por qué M5GFX las rellena; puede tener una razón física. Es
  solo un experimento: una `lutText` propia en `PaperDiyLgfxConfig.cpp` y una
  comparación A/B a ojo de contraste y ghosting.

## E. Rendimiento: libros y SD

**Contexto.** `SECTION_FILE_VERSION` (`lib/Epub/Epub/Section.cpp`) ha
cambiado 51 veces desde mayo (`git log -G`), 3 en diciembre. Casi cada
release con sync obliga a rehacer la maquetación de cada capítulo en su
primera visita, así que lo que cuesta construir una sección se paga una y
otra vez.

**E1. SD en `SHARED_SPI` aunque tiene el bus para ella sola.** [V mecanismo, H ganancia]

- `SDCardManager.cpp` abre siempre con `SHARED_SPI`. En la PaperDIY la SD es
  lo único en su bus.
- En modo compartido cada sector leído es CMD18 + CMD12, y cada sector
  escrito un CMD24 aislado con su espera.
- En modo dedicado (`ENABLE_DEDICATED_SPI` ya está a 1 en SdFat) las
  lecturas y escrituras consecutivas siguen la misma transferencia.
- Cambio: un flag de placa en `sdk.patch`.
- Riesgos: un corte del PM1 con una escritura multibloque abierta; el paso
  a USB Drive debe sincronizar.
- Medir: los logs `Time to parse and build pages` y
  `Total indexing completed`, antes y después, con la misma tarjeta.

**E2. Las secciones se escriben campo a campo.** [V]

- `Page` y `TextBlock` serializan con escrituras pequeñas sobre `HalFile`,
  sin búfer. `lib/Serialization/BufferedFile.h` existe justo para esto: su
  cabecera documenta 31 s en `buildBookBin` sin búfer.
- Cambio: un búfer de escritura opcional en `HalFile` (`lib/hal`, en la
  receta) que `Section` active para el `.bin.part`. Sin cambio de formato.
- El formato además guarda una cadena ruby vacía por palabra (4 B y 2
  llamadas por palabra). Quitarla cambia el formato: PR a upstream.

**E3. Construir el capítulo siguiente en reposo.** [V ausencia]

- `backgroundBuildTick` solo continúa la sección actual. Cada frontera de
  capítulo sin caché muestra la pausa de indexado, y tras cada update eso
  pasa en todos los capítulos.
- Cambio grande en `EpubReaderActivity.cpp`, el fichero con más conflictos.
  Hacerlo después de D1–D5.

**E4. Las imágenes a página completa no caben en la caché en RAM.** [V]

- `ImageBlock.cpp` limita la caché a 6 bloques de 16 KB (96 KB, pensada para
  480×800). Una imagen de 540×960 a 2 bpp ocupa 129.600 B.
- Las imágenes a página completa caen al camino de streaming y se leen de la
  SD tres veces por página (B/N, LSB y MSB).
- Cambio: con `BOARD_HAS_PSRAM`, reservar en PSRAM según el tamaño de la
  imagen. Va en `lib/Epub`, fuera de la receta.
- Antes, repetir el benchmark de cómics: el del doc 12 es anterior a
  upstream #4575.

**E5. El salto de línea recalcula el espacio entre palabras.** [V]

- En `ParsedText::computeLineBreaks`, el espacio antes de la palabra j se
  recalcula para cada inicio de línea posible. Son unas 13 veces más
  consultas de fuente de las necesarias.
- Precalcularlo por párrafo da el mismo resultado: PR a upstream.

**E6. Constantes pensadas para el C3.** [V]

- La caché CSS se rehidrata en cada apertura de libro y en cada
  construcción de sección.
- Las búsquedas en `book.bin` se hacen sobre la SD.
- `LARGE_SPINE_THRESHOLD = 400`.
- Cada una con `BOARD_HAS_PSRAM` en `lib/Epub`: candidatas a PR conjunto.

## F. Energía y arranque

**F1. Medir el consumo.** Es la tarea pendiente del roadmap (activo, reposo
y deep sleep). La autonomía medida, 45,4 h con 1500 mAh a 30 s por página,
da ~33 mA de media [C]. La ventana activa es ~0,7 s de cada 30, así que manda
el consumo en reposo. Sin este dato, F2 y F3 son apuestas.

**F2. Light sleep entre páginas.** [V ausencia, H ganancia]

- El sdkconfig precompilado no tiene `CONFIG_PM_ENABLE`. En reposo el loop
  baja a 80 MHz y gira con `delay(10)` (`src/main.cpp`, final de `loop()`),
  con el tick de FreeRTOS a 1 kHz.
- Cambio: llamar a `esp_light_sleep_start()` en esa rama, con despertar por
  GPIO en A/B y por temporizador para el sondeo del PM1.
- Condiciones: sin host USB, WiFi y BLE apagados, render libre y panel
  parado.
- Ya hay un uso de light sleep para la Picco en
  `HalPowerManager::holdWhileUsbPowered`. Va en `src/` y `lib/hal`, los dos
  en la receta.

**F3. Reinicios silenciosos alrededor del WiFi.** [V mecanismo, H seguridad]

- Al salir de File Transfer, OPDS, sync, OTA o Calibre se llama a
  `silentRestart*()` (`src/main.cpp`).
- Cada reinicio repite la validación de la imagen de 5,4 MB por el
  bootloader, todo `setup()` y el primer pintado.
- Existen para desfragmentar el heap del C3. En una placa con PSRAM pueden
  sobrar, pero el heap interno mínimo de 2,7 kB en OPDS aconseja probarlo con
  20 ciclos y log de heap interno antes de quitarlos.

**F4. Cada despertar con batería es un arranque en frío.** [V mecanismo, H magnitud]

- El sleep con batería es un apagado del PM1, así que el bootloader valida la
  imagen entera en cada despertar. Cada kB que se quita acorta el despertar.
- Medir: vídeo a 240 fps desde la pulsación hasta el primer cambio del panel,
  con batería (arranque en frío) y con USB (deep sleep, sin validación).

**F5. La OTA borra el slot entero antes de empezar.** [V]

- `src/network/OtaUpdater.cpp` llama a `esp_ota_begin(..., OTA_SIZE_UNKNOWN,
  ...)` aunque ya conoce `otaSize`. Borra el slot entero (6,55 MB) en vez de
  los ~5,4 MB de la imagen, y la barra se queda en 0 % mientras tanto.
- Cambio de una línea: pasar el tamaño o `OTA_WITH_SEQUENTIAL_WRITES`.

**F6. Arranque.** [V; pequeño]

- Dos `APP_STATE.saveToFile()` en el mismo despertar camino del lector.
- `batteryLog.begin()` antes de la pantalla.
- Cuatro stores de red que se cargan aunque no se usen.
- Antes de mover nada, guardar `millis()` en cada etapa de `setup()` para
  saber qué pesa.

**Baja prioridad:**

- La unión al WiFi escanea todos los canales a propósito, para elegir el AP
  más fuerte.
- TLS usa AES-GCM por software sin tablas; `-DGCM_TABLE_4BIT` es una prueba
  barata.
- La ventana TCP precompilada es de 5.760 B y no se puede cambiar sin
  recompilar el core.

## G. UX (no es tamaño ni rendimiento)

**G1. "Salir a M5Launcher" en la ws397 pide "Mantén pulsado GPIO 4".**

- `labelForPin()` en `src/activities/settings/LauncherExitActivity.cpp`
  solo traduce los pines A y B de la PaperDIY. En la ws397, GPIO 4 es el
  botón **Arriba**.
- Cambio: buscar el pin entre los botones lógicos de
  `BoardConfig::ACTIVE.input` y mostrar su nombre traducido, para cualquier
  placa. El texto nunca debería nombrar un GPIO.

## Descartado

- `-O2` global: +1,13 MB, 99,9 % del slot.
- `NO_GZIP` en PNGdec: solo 1,7 kB.
- Partición de datos para fuentes, idiomas o tries: los equipos ya
  instalados conservan su tabla de particiones, la OTA y M5Launcher solo
  instalan la app, y el límite de 6.553.600 B no cambia.
- Framebuffer en RAM interna: 64,8 kB frente a un mínimo de heap de 81,7 kB.
- Quitar todo el log serie: deja sin contexto los informes de crash.
- `-ggdb`: no afecta al `.bin`.

## Comprobado y correcto

- Los assets web se sirven con gzip y ETag; jszip y el optimizador se cargan
  bajo demanda.
- Las flags de wolfSSL corresponden a código vivo: X25519, LCP y PKCS#12/RC2
  para la activación.
- El gating de dispositivo del SDK funciona: Imu, Rtc y Frontlight ocupan
  decenas de bytes.
- El render de glifos resuelve recorte y rotación una vez por glifo.
- Los planos de grises se renderizan en una sola pasada con PSRAM.
- Las páginas se localizan por tabla (LUT), no saltando.
- La separación silábica solo se calcula para la palabra que desborda la
  línea.
- La biblioteca no se reescanea si no hay cambios.
- Ajustes, estado y recientes no se escriben en cada página.
- Los botones se muestrean cada 10 ms; las pulsaciones durante un refresco se
  encolan y no se pierden.
- `CROSSPOINT_WAIT_FOR_USB_SERIAL` no está activo en `[env:paperdiy]`.

## Orden recomendado

1. **A1–A6** en un solo cambio de build: −166 kB sin perder funciones.
   Pasa por `firmware-handoff`, `make smoke` y una prueba visual de la web UI
   y del panel.
2. **D0** (medir AA), **D2** (trivial) y después **D1**: el mayor ahorro de
   tiempo por página.
3. **F1** (medir consumo) y después **F2**.
4. **D3, D4, D5** y **E1, E2**.
5. Decisiones de producto **B1–B3** solo cuando haga falta espacio.
6. PRs a upstream: **C1, C3, E5, E2** (formato), **E4, E6**.
