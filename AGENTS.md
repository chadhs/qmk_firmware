# Repository Instructions (`chadhs` QMK Fork)

This is a personal QMK fork for two split keyboards: `ferris/sweep:chadhs` (Blok RP2040) and `boardsource/microdox/v1:chadhs` (Bit-C Atmel DFU).

Read [docs/chadhs-maintenance.md](docs/chadhs-maintenance.md) before upstream updates, hardware validation, or recovery work.

## Flashing Rules

- Flash **one half at a time** with the **TRRS cable disconnected**.  Disconnect USB power before reconnecting the TRRS cable.
- Always confirm which physical half (left or right) is connected before running a split flash command.  Never flash a left-hand target onto the right half or vice versa.
- Never use a generic `qmk flash` command on the Ferris Sweep.  Always use the explicit left/right `make` targets below so `EE_HANDS` is set for the correct side.

### Ferris Sweep (`ferris/sweep:chadhs`, Blok RP2040)

Enter the Blok bootloader by double-tapping the reset button within 500 ms.  Avoid Bootmagic (holding a corner key while plugging in), which clears EEPROM and resets saved lighting settings.

- **Left half:**
  ```sh
  make CONVERT_TO=blok ferris/sweep:chadhs:uf2-split-left
  ```
- **Right half:**
  ```sh
  make CONVERT_TO=blok ferris/sweep:chadhs:uf2-split-right
  ```

### Microdox (`boardsource/microdox/v1:chadhs`, Bit-C Atmel DFU)

Press the reset button on the half connected via USB-C before flashing.

- **Routine updates (handedness already intact, preserves EEPROM/lighting):** run once per half, with only that half connected:
  ```sh
  make boardsource/microdox/v1:chadhs:dfu
  ```
- **Initial setup or handedness recovery only** (writes an EEPROM image that clears saved configuration and lighting):
  - **Left half:**
    ```sh
    make boardsource/microdox/v1:chadhs:dfu-split-left
    ```
  - **Right half:**
    ```sh
    make boardsource/microdox/v1:chadhs:dfu-split-right
    ```

## Build and Lint Checks (No Flashing)

```sh
qmk lint -kb ferris/sweep -km chadhs --strict
make CONVERT_TO=blok ferris/sweep:chadhs -j4

qmk lint -kb boardsource/microdox/v1 -km chadhs --strict
make boardsource/microdox/v1:chadhs -j4
```
