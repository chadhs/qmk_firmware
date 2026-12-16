BOOTMAGIC_ENABLE = yes # enable Bootmagic Lite
TAP_DANCE_ENABLE = yes
RGBLIGHT_ENABLE = yes
NKRO_ENABLE = no # usb nkey rollover
CAPS_WORD_ENABLE = yes
COMBO_ENABLE = yes
VPATH += keyboards/gboards/ # enables combos.def support

ifeq ($(KEYBOARD):$(CONVERT_TO),ferris/sweep:blok)
    OPT_DEFS += -DSWEEP_AUTO_GAMEPAD
    LDFLAGS += -Wl,--wrap=transport_master
endif
