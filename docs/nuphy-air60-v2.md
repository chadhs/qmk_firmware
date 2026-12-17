# NuPhy Air60 V2 maintenance

**For daily wired use, change the layout in [VIA](https://usevia.app/) over
USB.** No firmware update is needed. If USB and wireless both work, archive
new releases and wait for a fix worth installing. Updates to the Sweep and
Microdox in this repo don't affect the Air60 V2.

## Find a backup

The private Google Drive folder `backups/hardware/keyboards/nuphy-air60-v2/`
holds the update log (`README.md`), a copy of this guide (`maintenance.md`),
and dated backups under `snapshots/`. Keep firmware, source archives, and
personal VIA exports out of Git.

To restore from a snapshot, download the entire dated folder and run
`sha256sum -c SHA256SUMS` from inside it. Stop if any file fails verification.
The first snapshot, `2026-12-15-v2.1.5/`, records the download date and
release. The exact firmware installed at the time remains unconfirmed.

## Restore a VIA layout without flashing

On compatible stock firmware, use the verified snapshot's `via/` folder.
The board definition and personal layout go in different places.

1. Connect over USB in **Wired** mode and open [VIA](https://usevia.app/).
   If VIA doesn't recognize the keyboard, enable **Show Design tab** in
   Settings and load `nuphy-air60-v2-via.json` in **Design**.
2. Use **Configure → Save + Load → Save Current Layout** to save a separate
   copy of the current settings before replacing them. Keep it private.
3. In **Load Saved Layout**, select `nuphy_air60_v2.layout.json`. This file
   includes layers and macro text. Keep `air60-v2-readback.json` for
   comparison only. If VIA reports an incompatible layout, stop and check
   the firmware and definition before retrying.
4. Check remaps, layer keys and macros, then reapply lighting settings as
   needed. The layout export doesn't include wireless pairings.

## Check versions without updating

Leave the keyboard in **Wired** mode and plug in the NuPhy receiver too.
On Linux, check each product's USB revision. Neither command writes to a
device. The second command also finds earlier connections across boots.

```sh
lsusb -v -d 19f5: 2>/dev/null | grep -E '^(Bus|  iProduct|  bcdDevice)'
journalctl --no-pager _TRANSPORT=kernel -g 'idVendor=19f5, idProduct=(3255|3247)'
```

I compared the USB device descriptors in the [published Air60 V2 files](https://pay.nuphy.com/pages/qmk-firmwares#firmwaredetails01)
after checking NuPhy's hashes. For the receiver, the descriptor is in
`app.bin` inside the updater's `dfu.zip`. The Windows and Mac packages for
v2.1.5 contain identical receiver firmware.

| NuPhy download | Wired keyboard `19f5:3255` | Dongle `19f5:3247` |
| --- | --- | --- |
| v2.1.5 | 1.17 | 2.09 |
| v2.1.0 | 1.15 | 2.04 |
| v2.0.2 | 1.00 | No dongle file listed |
| v1.1.2 | 0.03 | No dongle file listed |

Treat a matching `bcdDevice` as a clue. Other builds can reuse that value.
[VIA's protocol and firmware fields](https://github.com/nuphy-src/qmk_firmware/blob/nuphy-keyboards/quantum/via.h)
can report 12 and zero respectively. Neither identifies the NuPhy release.

The **Bluetooth / 2.4 GHz radio inside the keyboard** has separate firmware.
On an already paired Bluetooth host, check the keyboard's Device Information
service (`0x180A`) for the [optional Firmware Revision String](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/DIS_v1.2/out/en/index-en.html)
(`0x2A26`). If missing or ambiguous, record the RF version as unknown unless
there's a successful update on file. Both archived RF packages use the same
Nordic firmware version value (`2`). Avoid factory reset or DFU for this check.

## Check for updates and back up

1. Open [NuPhy's Air60 V2 releases](https://pay.nuphy.com/pages/qmk-firmwares#firmwaredetails01)
   and read the [release details](https://pay.nuphy.com/pages/qmk-firmwares#firmwaredetails11).
   Check the model carefully. The original Air60 and Air60 HE use different firmware.
   Compare each component with the last successful update in the Drive log.
   Record unknown versions as unknown. A USB device revision alone cannot
   establish which release is installed.
2. Connect in **Wired** mode with a USB data cable. In VIA,
   use **Configure → Save + Load → Save Current Layout**. Keep the resulting
   `.layout.json` private because it includes macros. Separately save the
   [Air60 V2 definition](https://pay.nuphy.com/pages/json-files-for-nuphy-keyboards).
   If VIA can't identify the board, enable **Show Design tab** in Settings
   and load the unzipped definition under **Design**. Note lighting settings
   and which hosts use each Bluetooth slot.
3. Create a temporary dated folder outside the repo, using the format
   `YYYY-MM-DD-vX.Y.Z/`. Keep the last working set intact. Save the
   original downloads, vendor hashes, source URLs, VIA files, and
   [quick guide](https://pay.nuphy.com/pages/user-manual). Where NuPhy
   publishes a SHA-1 hash, compare it with the output of `sha1sum` for the
   matching release and platform. Stop on any mismatch.

For a **new** snapshot, run these commands in the new folder after saving
all the files.

```sh
find . -type f ! -name SHA256SUMS -print0 | sort -z | xargs -0 sha256sum > SHA256SUMS
sha256sum -c SHA256SUMS
```

Upload the entire dated folder, including `SHA256SUMS`, to `snapshots/`
on Drive. Verify the uploaded filenames and SHA-256 hashes against the
local files before removing the temporary copy. Leave past snapshots unchanged.

**Stop here for a backup.** Holding Esc during USB connection invokes
[Bootmagic](https://docs.qmk.fm/features/bootmagic), which can clear saved
settings. The radio update also involves a factory reset.

## Troubleshoot repeating keys on 2.4 GHz

If typing works over USB, try [NuPhy's receiver checks](https://support.nuphy.com/hc/en-us/articles/28473827817372-Key-Issues-Troubleshooting)
before updating firmware. Test with the mouse off and its receiver unplugged.
Reconnect it in the original port and repeat the test. If the issue returns,
use a USB extension to separate the receivers. To rule out the KVM, test
the keyboard receiver directly in a USB 2.0 port on the computer.

## Install a stock release

On December 15, 2026, NuPhy listed **v2.1.5** (March 4, 2025) for Bluetooth
and 2.4 GHz stability. Complete all three steps in order for this release.
For a later release, check its own requirements before starting. Have a
second keyboard, a phone, and a Windows or Mac computer available. Use a
direct USB connection and keep power connected during each transfer.

1. **Keyboard over USB.** Unplug the dongle. Set the keyboard to **Wired**
   and disconnect the cable. Hold **Esc** while reconnecting it, then release
   Esc when the STM32 bootloader appears. In
   [QMK Toolbox](https://pay.nuphy.com/pages/update-instructions), select
   the verified Air60 V2 ANSI `.bin`, click **Flash**, and wait for
   **Flash Complete**. On Linux, use the [QMK CLI](https://docs.qmk.fm/cli_commands#qmk-flash)
   instead. With only this board in bootloader mode, run
   `qmk flash QMK_firmware_nuphy_air60_v2_ansi_v2.1.5.bin` from the archive's
   `firmware/` directory for this release. Confirm wired typing works before
   continuing.
2. **[Keyboard radio](https://pay.nuphy.com/pages/instructions-on-flashing-the-rf-firmwares).**
   Copy the **unopened RF ZIP** to an iPhone or Android phone. Scan in Nordic's
   **nRF Connect for Mobile**. With the board still powered over USB in
   **Wired** mode, hold `Fn + [` for three seconds to factory reset.
   Refresh and connect to the board's **DfuTarg**. On iOS, select the ZIP
   with **Open Document Picker** and tap **Start**. On Android, choose
   **DFU → Distribution packet (ZIP)**. Selecting the file starts the update.
   Keep the app open until 100% and success or automatic disconnection,
   then power cycle the keyboard.
3. **[2.4 GHz USB dongle](https://pay.nuphy.com/pages/dongle-firmware-update-instructions).**
   Disconnect other receivers and plug in the NuPhy dongle. Run **one**
   matching updater, the Windows `.exe` or the app extracted from the macOS
   ZIP. NuPhy lists no Linux updater for this release. Click **Start** and
   leave it connected until it reaches 100% and reports **Upgrade completed**.

## Reconnect and verify

- [ ] In **Wireless** mode, unplug the receiver. Hold **Fn + R** for three
  seconds until the green light flashes quickly, then insert the receiver.
  For Bluetooth, hold **Fn + Q**, **Fn + W**, or **Fn + E** for three seconds
  to pair slots 1, 2, or 3 from the corresponding host. A short press
  selects an existing pairing.
- [ ] Return to **Wired** mode. If the layout was reset,
  [restore the VIA layout](#restore-a-via-layout-without-flashing).
  Verify layer keys, shortcuts, macros, lighting, and the Mac/Win switch.
- [ ] Check typing after a USB reconnect, then test the dongle, Bluetooth
  slots in use, and sleep/wake. Watch for missed or repeated keys. Return
  to wired mode. Log the date, files installed per component, and results
  in the backup folder's top-level `README.md` on Drive. Mark
  anything skipped as untested.

If a transfer fails, stop before updating the next component. If holding
Esc no longer starts the bootloader after a failed keyboard flash, unplug
the keyboard and remove the Caps Lock keycap. If the
[hardware DFU button](https://github.com/ablasik/nuphy-qmk#flashing) is
present underneath, hold it while reconnecting USB in **Wired** mode.
Confirm the STM32 bootloader appears before retrying the verified stock
image. Reflashing QMK alone leaves the radio and receiver unchanged. If
wireless still fails after pairing, check the three versions against the
release notes and contact NuPhy before attempting a downgrade.

## If NuPhy stops publishing updates

The first snapshot's `source/` folder contains [NuPhy's QMK fork](https://github.com/nuphy-src/qmk_firmware)
and the [community fork](https://github.com/ablasik/nuphy-qmk) with their
pinned submodules. Extract each into a separate directory. These commands
only build the main keyboard firmware.

| Source | Build from that checkout's root |
| --- | --- |
| NuPhy | `make nuphy/air60_v2/ansi:via` |
| Community | `make nuphy/air60_v2/ansi:default` |

Keep the stock `.bin` for recovery. Builds from source can differ from the
published image. The community fork uses its own VIA definition and requires
compatible proprietary radio and dongle firmware. Keep those downloads even
if the keyboard usually stays on USB.
