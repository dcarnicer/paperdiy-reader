# Patches

El port está separado en dos patches para poder reaplicarlo sobre nuevas
versiones de upstream:

| Archivo | Contenido |
|---|---|
| `sdk.patch` | Perfil PaperDIY, `BoardPaperDiy`, PM1, InputManager, PowerManager, driver LGFX |
| `firmware.patch` | Env `paperdiy`, settings, UI, board tag, OTA, `GfxRenderer`, `HalGPIO`, `HalPowerManager`, `main` |
| `paperdiy-support.patch` | Concatenación de `sdk.patch` + `firmware.patch` |

Desde el sync `7286c815` la Waveshare 3.97 viene de upstream; los patches solo
llevan los cambios propios del fork para esa placa (env `ws397` de producción y
fila de pistas, entre otros): ver
[Cambios propios sobre la ws397 de upstream](../docs/paperdiy/10-fork-maintenance.md#cambios-propios-sobre-la-ws397-de-upstream).

Las bases de cada sync y la receta de generación están en
[`docs/paperdiy/10-fork-maintenance.md`](../docs/paperdiy/10-fork-maintenance.md);
no las dupliques aquí.

Orden de aplicación:

```bash
git apply --3way patches/sdk.patch
git apply --3way patches/firmware.patch
```

El repo `paperdiy` ya incluye ambos aplicados y el SDK vendorizado. Estos
patches son para:

- revisar el port sin navegar por todo el árbol;
- reaplicarlo sobre una copia limpia de upstream;
- proponer la capa de placa upstream (separando SDK y firmware).

Generación:

```bash
# sdk.patch: diff entre el SDK pristine vendorizado y el SDK de paperdiy
git diff sdk-baseline..paperdiy -- freeink-sdk > patches/sdk.patch

# firmware.patch: diff de todo el código no-SDK propio (incluye traducciones)
git diff main..paperdiy -- platformio.ini src lib/GfxRenderer lib/hal lib/JsonParser lib/I18n/translations > patches/firmware.patch

cat patches/sdk.patch patches/firmware.patch > patches/paperdiy-support.patch
```

`sdk-baseline` es una rama local con el SDK pristine vendorizado; ver
[`docs/paperdiy/10-fork-maintenance.md`](../docs/paperdiy/10-fork-maintenance.md)
para la receta y las bases de cada sync. No se publica y no la mantiene
`scripts/sync-upstream.sh`: antes de regenerar `sdk.patch` hay que recrearla
desde el pin actual del submódulo. Si la rama remota `fork/sdk-baseline` existe
y apunta a un pin antiguo, no debe usarse como base.

`lib/expat` (2.10.0), `.agents/rules/release-versioning.md`,
`test/firmware_version` y `docs/file-formats.md` no viven en estos patches: son
ficheros del fork que el overlay de `scripts/sync-upstream.sh` conserva. Las líneas del fork en
`.agents/README.md` y en los `CMakeLists` las añade
`scripts/apply_downstream_overlay.py`.
