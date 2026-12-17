# Personal keyboard maintenance

Preserve the behavior of `boardsource/microdox/v1:chadhs` and
`ferris/sweep:chadhs CONVERT_TO=blok` when updating QMK. A passing build is only
the software gate. Each physical keyboard must pass the hardware checklist
before a release is marked validated.

The [NuPhy Air60 V2 maintenance guide](nuphy-air60-v2.md) covers its separate
stock firmware, VIA layout, wireless radio, and USB receiver.

## November 2026 reconciliation

- Source baseline: `ed31fd69ec82c7578cb28bd5e0927772e31dfb6d`, the April 23 sync
  incorporating upstream 0.32.12. Backup branch:
  `backup/2026-11-15-before-qmk-0.34.8`.
- Update target: QMK `0.34.8`, commit
  `ec8a1b6549` including the ChibiOS USB control OUT buffer fix.
- Reconciliation branch: `2026-11-15-reconcile-upstream`.
- Local archive: `../qmk_firmware-backups/2026-11-15-reconcile-0.34.8/`.
  `existing-firmware/` preserves the preexisting binaries with SHA-256 hashes;
  their original build settings and whether they are currently flashed are not
  established. `baseline-builds/` contains fresh builds of the source baseline.
  `updated-builds/` contains candidate firmware, generated settings, and logs.
- Hardware accepted on November 15, 2026: the owner flashed both halves of both
  keyboards from this branch and reported that everything works as expected.
  Firmware source at acceptance: `085490b84c923e3d8d296831e1714861e4f09a9c`.

The April sync was squash-merged. Its preserved `codex/qmk-2026-sync` branch had
an identical tree, so merging that branch restored ancestry without changing
files. The next merge integrated 0.34.8 with its exact dependency revisions,
including ChibiOS, ChibiOS-Contrib, Pico SDK, and googletest.

The cleanup reconciled 104 differences whose blobs matched historical upstream
content, plus stale edits to the merge-conflict tutorial, `tbkmini/info.json`,
the docs and VIA conversion CLI commands, an unused core include, and Microdox
whitespace. These changes restore the upstream versions or upstream deletions;
they are not new keyboard features. The archive records the reviewed paths in
`historical-upstream-leftovers.txt` and `differences-to-review.txt`.

Personal changes are limited to the two `chadhs` keymaps, Microdox's feature
overrides and saved VIA files, personal documentation, and the existing local
tool settings. The saved VIA files are retained for reference; neither active
`chadhs` build enables VIA. QMK core, drivers, build tooling, and submodule pins
match the pinned upstream release.

CI-only bootstrap exceptions are in `.github/workflows/bootstrap_testing.yml`. The
Debian 11 container uses `archive.debian.org/debian-security` for security
packages. Its live security mirror returned 404s before repository checkout.
[Debian 11 LTS ended on August 31, 2026](https://www.debian.org/News/2026/20260831).
The archived repository retains signature verification, and the Debian 11 test
remains enabled. Revisit this override when upstream updates that CI job.

The macOS matrix omits the retired `macos-14` runner, which GitHub rejects before
executing any job steps. GitHub Actions
[retired macOS 14 on November 2, 2026](https://github.blog/changelog/2026-10-01-github-actions-macos-14-runner-image-retirement/).
The existing macOS 15 and 26 jobs still cover both Apple Silicon and Intel.

For this fork, keyboard lint compares against the ancestor commit recorded in
`.github/qmk-upstream-base`, rather than re-linting every imported upstream board
against the old personal branch. All 49 files reported for missing license
headers in the initial keyboard lint run matched upstream 0.34.8 byte for byte.
Fork-specific keyboard changes still receive lint/format checks, both personal
keymaps always receive strict lint, and global target/alias checks remain enabled.
Update the recorded commit to the reviewed upstream tag on every sync; the job
fails if that commit is missing or is not an ancestor of the tested branch.

## Behavior to preserve

| Setting | Microdox v1 | Sweep with Blok |
| --- | --- | --- |
| Layout | Five existing layers; outer thumb keys unused | Same five functional layers with four thumb keys |
| Tap and hold | 200 ms base, 275 ms for the eight home-row mods | Same |
| Quick tap | 150 ms for number/backspace, function/space, command/enter; existing defaults elsewhere | Same |
| Combos | All 18 entries, 50 ms term, existing action-key behavior | Same |
| Caps Word | Existing continuation rules, 3-second timeout | Same |
| Lighting | 12 LEDs, 6 per side, D3, brightness limit 150 | 2 controller LEDs, 1 per side, GP25, brightness limit 72 |
| Lighting states | Existing white base, blue gaming, green caps, orange anti-idle layers and their priority | Same colors and priority |
| KVM double taps | Right Ctrl, Right Ctrl, port 1–4, with 100 ms delays | Same sequence plus Enter |
| KVM single taps | KVM 1–4 emit A/R/S/T | Same |
| Anti-idle | Z on the existing 30-second timer when enabled | X on the existing 30-second timer when enabled |
| USB and split | NKRO disabled, 500 ms wake delay, EEPROM handedness, matrix/layer/LED synchronization | Same |
| Board-specific behavior | Bit-C status LED off; Bootmagic, OLED, mouse keys disabled | Blok converter and Bootmagic retained |

Do not enable new tap-hold algorithms, unify the two KVM sequences, alter RGB
layers, or reset EEPROM as incidental cleanup. Move the Microdox feature
overrides from its shared `info.json` into keymap configuration only in a separate
change with equivalent generated settings verified.

The owner confirmed that both keyboards' current behavior is correct and that
Microdox uses Bit-C controllers with DFU. The personal Microdox keymap now sets
`BOOTLOADER=atmel-dfu`, replacing the inherited Caterina setting to match the
installed bootloader and existing flashing procedure. This is the intentional
build-configuration difference from the archived source baseline; layouts,
timings, combos, and lighting remain unchanged.

## Sweep left-hand gamepad

The regular `ferris/sweep:chadhs` Blok build handles both setups. With USB
unplugged, disconnect the TRRS cable, then plug USB into the left half. Wait
about four seconds before playing. The left half starts in Colemak and switches
to the existing blue gaming layer if the right half never responds. Combos
are disabled for solo play so keys such as Q and W can be held together.

Gamepad mode stops all further split traffic until reboot. To return to the
full keyboard, unplug USB, reconnect TRRS, then plug USB back in. No setting
is saved to EEPROM. A successful exchange at startup keeps normal split
operation, including recovery from later communication errors. USB on the
right always uses normal split behavior.

When updating QMK, verify the Blok keymap still wraps `transport_master`.
The first failed retry at or after 3.5 seconds only selects gamepad mode
if QMK already considers the link disconnected and no exchange has succeeded.
This allows time for the right Blok's two-second USB detection window.

## Repeatable upstream update

1. Start with a clean checkout. Archive existing `.hex`, `.uf2`, and `.bin` files
   outside the repository before running any build or clean command. Record
   `git rev-parse HEAD`, `git submodule status`, `qmk doctor`, compiler versions,
   the exact build commands, and SHA-256 hashes. Preserve a dated backup ref.
   A Git ref alone does not save ignored firmware files or settings on hardware.
2. Create a dated reconciliation branch from the current personal branch. Fetch
   upstream tags, choose a reviewed stable tag, and read every intervening
   breaking-change changelog. Merge that tag with `git merge --no-ff <tag>`.
   Resolve submodules to the release's pins and run
   `git submodule update --init --recursive`; do not update them to arbitrary
   newest revisions. Inspect `git diff <tag>` to explain every remaining fork
   difference.
   Update `.github/qmk-upstream-base` to the selected tag's full commit SHA so
   fork keyboard lint uses the same release baseline.
3. Build both baseline and candidate targets in clean build directories. Compare
   generated `info_config.h`, `info_rules.mk`, layouts, enabled features, custom
   source, and flash sizes. Retain firmware and build logs separately for each
   version. Run strict lint and the relevant input regression suites below.
4. Confirm the baseline behavior on hardware, then test one complete keyboard
   while keeping the other usable. Complete the checklist below. Preserve saved
   lighting configuration and handedness. Roll back the entire keyboard if a
   regression appears.
5. After hardware acceptance, merge the reconciliation branch with a regular
   merge commit, preserving upstream ancestry. Do not squash or rebase-merge the
   sync PR. Tag the hardware-validated commit and archive its firmware, commands,
   dependency pins, checksums, and checklist results for the next update.

Release tags: https://github.com/qmk/qmk_firmware/tags

Breaking changes: https://docs.qmk.fm/breaking_changes_history

## Software checks

These commands build and test only; none flashes a keyboard. Archive outputs
before `make clean` and before producing a different handedness variant.

```sh
qmk doctor
qmk lint -kb boardsource/microdox/v1 -km chadhs --strict
qmk lint -kb ferris/sweep -km chadhs --strict
make clean
make boardsource/microdox/v1:chadhs -j4
make CONVERT_TO=blok ferris/sweep:chadhs -j4
```

Input suites used for this reconciliation:

```sh
make test:combo test:combo/combo_repress \
  test:caps_word test:caps_word/caps_word_combo \
  test:tap_dance test:tap_dance/tap_dance_layers \
  test:tap_hold_configurations/default_mod_tap \
  test:tap_hold_configurations/quick_tap \
  test:tap_hold_configurations/permissive_hold \
  test:tap_hold_configurations/hold_on_other_key_press -j4
```

These are QMK's upstream suites, not a substitute for testing the exact personal
combos and timings on the keyboards. The reconciliation also compares expanded
custom code, generated keyboard configuration, and compiled keymap/lighting
data with the baseline. Reports are in the local archive.

The 0.34.8 software checks passed: both clean firmware builds, both strict lint
checks, and 237 tests across the 10 executables above, with no compiler warnings
in the test run. Generated keyboard settings and expanded custom keymap, combo,
and lighting code matched the baseline. Compiled keymap and lighting segment
data also matched byte for byte. The initial Microdox build with the inherited
Caterina setting used 25,168 bytes versus 25,186 in the baseline, out of 28,672;
the final Bit-C DFU build uses 25,262 bytes, leaving 3,410 bytes free, and is
recorded separately in `updated-builds/microdox-dfu/`. Its expanded custom code
and compiled keymap, combo, and lighting data still match the baseline. Sweep
ELF text size changed from 49,880 to 49,912 bytes.
Separate Sweep left/right build-only variants passed with the expected
handedness defines. These results do not establish hardware acceptance.

## Sweep handedness without flashing

The usual `:uf2-split-left` and `:uf2-split-right` targets flash hardware. To
prepare equivalent handedness settings without deploying anything, use the
normal build target with the same initialization define through `EXTRAFLAGS`:

```sh
make CONVERT_TO=blok ferris/sweep:chadhs EXTRAFLAGS=-DINIT_EE_HANDS_LEFT -j4
cp ferris_sweep_chadhs_blok.uf2 /path/to/archive/ferris_sweep_chadhs_blok_left.uf2
make CONVERT_TO=blok ferris/sweep:chadhs EXTRAFLAGS=-DINIT_EE_HANDS_RIGHT -j4
cp ferris_sweep_chadhs_blok.uf2 /path/to/archive/ferris_sweep_chadhs_blok_right.uf2
```

Choose an existing archive directory in place of `/path/to/archive`. The build
output name is reused, so copy each variant before building the next. Never put
a left-hand image on the right controller or the reverse. A generic build has
neither initialization define and relies on the stored handedness.

For routine Sweep updates, double-tap the reset button within 500 ms to enter
the Blok bootloader. Avoid the hold-a-key Bootmagic route when preserving saved
settings: Bootmagic invalidates EEPROM configuration. Do not use an EEPROM
clear or RP2040 flash-nuke image as part of the normal update. Firmware archives
do not contain the live EEPROM settings; record the current lighting state
before hardware work.

## Hardware acceptance

For the confirmed Bit-C Microdox with working handedness, use
`make boardsource/microdox/v1:chadhs:dfu` separately on each half. The ordinary
DFU target flashes application firmware without writing an EEPROM image.
Reserve `dfu-split-left/right` for initial setup or handedness recovery: their
EEPROM images also zero the configuration magic and saved settings, including
lighting. They are not settings-preserving routine update commands.

Flash one half at a time with the TRRS cable disconnected. Disconnect power
before reconnecting the split cable. Use matching firmware versions on both
halves before testing the assembled keyboard. Keep the other keyboard available.

For each future update, complete these checks separately for Microdox and Sweep:

- [ ] Every physical key and all five layers match the existing layout. Both
  halves work, with the expected handedness and USB connection behavior.
- [ ] Boot the Sweep with only the left half. Check WASD, Ctrl, Space and
  simultaneous Q+W and Z+C after the startup delay. Power off, reconnect
  TRRS and verify Colemak and the usual gaming toggle on a cold start.
- [ ] Home-row rolls, held shortcuts, thumb layer taps, quick-tap repeats, all
  18 combos, Caps Word continuation/timeout, gaming toggles, and Vim macros
  behave as before. Check quick repeated combos and simultaneous modifiers.
- [ ] All four KVM ports switch correctly; single taps, media keys, ordinary
  USB reconnects, and at least three sleep/wake cycles work without stuck keys.
- [ ] Both halves display the expected base, gaming, caps, and anti-idle colors.
  Check overlapping lighting states, the RGB toggle, brightness, restart
  persistence, and the Microdox controller LED. Test anti-idle in an empty editor
  for over 30 seconds, confirm Z or X as appropriate, and switch it off afterward.
- [ ] A normal typing session and power cycle reveal no regressions. Record the
  date, firmware checksum, and result before tagging the release validated.

Current result: the owner accepted both keyboards on November 15, 2026, after
successfully flashing them with these commands and testing their behavior:

```sh
make CONVERT_TO=blok ferris/sweep:chadhs:uf2-split-right
make CONVERT_TO=blok ferris/sweep:chadhs:uf2-split-left
make boardsource/microdox/v1:chadhs:dfu-split-right
make boardsource/microdox/v1:chadhs:dfu-split-left
```

The Microdox split targets reset saved EEPROM configuration during this update;
both keyboards were nevertheless reported working as expected afterward. Use
the ordinary Microdox `:dfu` target for future updates when handedness is intact.
This acceptance records the owner's overall report; individual checklist items
above remain a reusable test template rather than a separately observed test log.

## Recovery

Stop using a candidate that changes typing, lighting, KVM behavior, or split
operation. Restore both halves to the matching baseline version. Preserve
EEPROM unless there is a diagnosed reason to reset it; a reset can lose saved
lighting settings and handedness.

Fresh baseline builds are in `baseline-builds/`, and untouched preexisting files
are in `existing-firmware/`. The fresh baseline Sweep UF2 is generic and relies
on stored handedness. If handedness is missing or incorrect, rebuild the backup
ref with its recorded submodule revisions and generate separate left/right UF2s
using the build-only commands above. Microdox uses the confirmed Atmel DFU
bootloader. Use ordinary `:dfu` when handedness is intact; its DFU split targets
set handedness but also reset saved configuration, including lighting. For new recovery
builds, pass `BOOTLOADER=atmel-dfu` when building the original backup ref, whose
inherited setting was Caterina.

For source recovery, use the backup branch in a separate checkout or restore it
only after saving current work. Restore its exact submodule revisions before
building. Do not force-reset the reconciliation branch or discard the archive.

Restoring old firmware does not restore EEPROM values changed during testing.
Reapply the recorded lighting state and verify handedness after recovery.
