BOOTLOADER = atmel-dfu # Bit-C controllers
OLED_DRIVER_ENABLE = no
TAP_DANCE_ENABLE = yes
RGBLIGHT_ENABLE = yes
COMMAND_ENABLE = no # https://beta.docs.qmk.fm/using-qmk/advanced-keycodes/feature_command
NKRO_ENABLE = no # usb nkey rollover
CAPS_WORD_ENABLE = yes
COMBO_ENABLE = yes
VPATH += keyboards/gboards/ # enables combos.def support

OPT_DEFS += -DMICRODOX_AUTO_GAMEPAD
LDFLAGS += -Wl,--wrap=transport_master
# LTO resolves split_util -> transport_master before ld --wrap runs; keep these units non-LTO.
%/quantum/split_common/split_util.o %/quantum/split_common/transport.o %/keyboards/boardsource/microdox/keymaps/chadhs/keymap.o: NOLTO_CFLAGS += -fno-lto
