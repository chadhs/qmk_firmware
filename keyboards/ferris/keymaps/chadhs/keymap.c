/*
Custom keymap created by: Chad Stovern <hello@chadstovern.com>
*/

#include QMK_KEYBOARD_H

enum ferris_layers {
    _COLEMAK_DH,
    _NUM_SYM,
    _FUN_NAV,
    _GAME,
    _GAME_FUN,
};

#ifdef SWEEP_AUTO_GAMEPAD
#    include "split_util.h"

// Allow 2 s for the right Blok to detect USB and another 1.5 s for retries.
#    define GAMEPAD_STARTUP_MS 3500

// Wrap the actual exchange: QMK initially reports "connected" even when
// every request has failed. Leave its normal retry and recovery logic intact.
bool __real_transport_master(matrix_row_t master[], matrix_row_t slave[]);

bool __wrap_transport_master(matrix_row_t master[], matrix_row_t slave[]) {
    static enum { DETECTING, NORMAL_SPLIT, LEFT_GAMEPAD } mode = DETECTING;

    if (mode == LEFT_GAMEPAD) {
        return false; // Skip the serial timeout on all subsequent probes.
    }

    const bool connected = __real_transport_master(master, slave);
    if (mode == DETECTING) {
        if (connected || !is_keyboard_left()) {
            mode = NORMAL_SPLIT;
        } else if (!is_transport_connected() && timer_read32() >= GAMEPAD_STARTUP_MS) {
            mode = LEFT_GAMEPAD;
            combo_disable();
            layer_move(_GAME);
        }
    }
    return connected;
}
#endif

enum custom_keycodes {
    VIM_CTLU = SAFE_RANGE,
    VIM_CTLD,
    NO_IDLE,
};

/* tap dance keys */
enum {
    TD_KVM_1 = 0,
    TD_KVM_2,
    TD_KVM_3,
    TD_KVM_4,
    TD_CHAT_PASTE,
};

#define TD_KVM1 TD(TD_KVM_1)
#define TD_KVM2 TD(TD_KVM_2)
#define TD_KVM3 TD(TD_KVM_3)
#define TD_KVM4 TD(TD_KVM_4)
#define TD_CHAT TD(TD_CHAT_PASTE)

/* thumb mods */
#define NUM_BSPC LT(_NUM_SYM,KC_BSPC)
#define FUN_SPC LT(_FUN_NAV,KC_SPC)
#define CMD_TAB CMD_T(KC_TAB)
#define CMD_ENT CMD_T(KC_ENT)
#define GFUN_SPC LT(_GAME_FUN,KC_SPC)
#define GOPT_ENT OPT_T(KC_ENT)

/* home row mods */
#define HOME_A SFT_T(KC_A)
#define HOME_R CTL_T(KC_R)
#define HOME_S OPT_T(KC_S)
#define HOME_T CMD_T(KC_T)
#define HOME_BT SFT_T(KC_GRV)
#define HOME_N RCMD_T(KC_N)
#define HOME_E OPT_T(KC_E)
#define HOME_I CTL_T(KC_I)
#define HOME_O SFT_T(KC_O)
#define HOME_QT SFT_T(KC_QUOT)

/* misc mods */
#define GAME_TOG TG(_GAME)
#define SFT_Z SFT_T(KC_Z)
#define SFT_SLSH SFT_T(KC_SLSH)
#define SFT_BSLS SFT_T(KC_BSLS)

/* enables combos.def support: imported after defines so they can be referenced */
#include "g/keymap_combo.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_COLEMAK_DH] = LAYOUT(
/*
    .------.------.------.------.------.            .------.------.------.------.------.
    | Q    | W    | F    | P    | B    |            | J    | L    | U    | Y    | ; :  |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | A    | R    | S    | T    | G    |            | M    | N    | E    | I    | O    |
    | SFT  | CTL  | OPT  | CMD  |      |            |      | RCMD | OPT  | CTL  | SFT  |
    |------+------+------+------+------|            |------+------+------+------+------|
    | Z    | X    | C    | D    | V    |            | K    | H    | , <  | . >  | / ?  |
    | SFT  |      |      |      |      |            |      |      |      |      | SFT  |
    '------'------'------'------'------'            '------'------'------'------'------'
                            .------.------.      .------.------.
                            | TAB  | BSPC |      | SPC  | ENT  |
                            | CMD  | LNUM |      | LFUN | CMD  |
                            '------'------'      '------'------'
*/
    KC_Q,   KC_W,   KC_F,   KC_P,    KC_B,         KC_J,    KC_L,   KC_U,    KC_Y,   KC_SCLN,
    HOME_A, HOME_R, HOME_S, HOME_T,  KC_G,         KC_M,    HOME_N, HOME_E,  HOME_I, HOME_O,
    SFT_Z,  KC_X,   KC_C,   KC_D,    KC_V,         KC_K,    KC_H,   KC_COMM, KC_DOT, SFT_SLSH,
                            CMD_TAB, NUM_BSPC,     FUN_SPC, CMD_ENT
  ),

    [_NUM_SYM] = LAYOUT(
/*
    commonly used symbols:
    - javascript: ( ) { } ; = > / [ ] + _ |
    - clojure:    ( ) [ ] : ; / { } - > = _ +
    - misc/nav:   $ % ~ | ^

    .------.------.------.------.------.            .------.------.------.------.------.
    | 1 !  | 2 @  | 3 #  | 4 $  | 5 %  |            | 6 ^  | 7 &  | 8 *  | 9 (  | 0 )  |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | `    | {    | }    | $    | %    |            | +    | -    | (    | )    | ' "  |
    | SFT  |      |      |      |      |            |      |      |      |      | SFT  |
    |------+------+------+------+------|            |------+------+------+------+------|
    |      | <    | >    | ~    | |    |            | &    | =    | [    | ]    | \ |  |
    | SFT  |      |      |      |      |            |      |      |      |      | SFT  |
    '------'------'------'------'------'            '------'------'------'------'------'
                            .------.------.      .------.------.
                            | ↓↓↓  | ↓↓↓  |      | ↓↓↓  | ↓↓↓  |
                            |      |      |      |      |      |
                            '------'------'      '------'------'
*/
    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
    HOME_BT, KC_LCBR, KC_RCBR, KC_DLR,  KC_PERC,      KC_PLUS, KC_MINS, KC_LPRN, KC_RPRN, HOME_QT,
    KC_LSFT, KC_LABK, KC_RABK, KC_TILD, KC_PIPE,      KC_AMPR, KC_EQL,  KC_LBRC, KC_RBRC, SFT_BSLS,
                               _______, _______,      _______, _______
  ),

    [_FUN_NAV] = LAYOUT(
/*
    .------.------.------.------.------.            .------.------.------.------.------.
    | F1   | F2   | F3   | F4   | F5   |            | Prev | Next | Play | VolD | VolU |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | KVM4 | KVM3 | KVM2 | KVM1 | F6   |            | ←    | ↓    | ↑    | →    | RCTL |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | F7   | F8   | F9   | F10  | F11  |            | ^    | VIDN | VIUP | RBG  | GAME |
    |      |      |      |      |      |            |      |      |      | TOG  | TOG  |
    '------'------'------'------'------'            '------'------'------'------'------'
                            .------.------.      .------.------.
                            | ↓↓↓  | ESC  |      | ↓↓↓  | ↓↓↓  |
                            |      |      |      |      |      |
                            '------'------'      '------'------'
*/
    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_MPRV, KC_MNXT,  KC_MPLY,  KC_VOLD,  KC_VOLU,
    TD_KVM4, TD_KVM3, TD_KVM2, TD_KVM1, KC_F6,      KC_LEFT, KC_DOWN,  KC_UP,    KC_RIGHT, KC_RCTL,
    KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,     KC_CIRC, VIM_CTLD, VIM_CTLU, UG_TOGG,  GAME_TOG,
                               _______, KC_ESC,     _______, _______
  ),

    [_GAME] = LAYOUT(
/*
    .------.------.------.------.------.            .------.------.------.------.------.
    | TAB  | Q    | W    | E    | R    |            | Y    | U    | I    | O    | P    |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | ESC  | A    | S    | D    | F    |            | H    | J    | K    | L    | ; :  |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    |      | Z    | X    | C    | V    |            | N    | M    | , <  | . >  | GAME |
    | SFT  |      |      |      |      |            |      |      |      |      | TOG  |
    '------'------'------'------'------'            '------'------'------'------'------'
                            .------.------.      .------.------.
                            |      | SPC  |      | SPC  | ENT  |
                            | CTL  |      |      | GFUN | OPT  |
                            '------'------'      '------'------'
*/
    KC_TAB,  KC_Q, KC_W,    KC_E,    KC_R,        KC_Y,     KC_U,     KC_I,    KC_O,    KC_P,
    KC_ESC,  KC_A, KC_S,    KC_D,    KC_F,        KC_H,     KC_J,     KC_K,    KC_L,    KC_SCLN,
    KC_LSFT, KC_Z, KC_X,    KC_C,    KC_V,        KC_N,     KC_M,     KC_COMM, KC_DOT,  GAME_TOG,
                            KC_LCTL, KC_SPC,      GFUN_SPC, GOPT_ENT
),

    [_GAME_FUN] = LAYOUT(
/*
    .------.------.------.------.------.            .------.------.------.------.------.
    | F1   | F2   | F3   | F4   | F5   |            | Prev | Next | Play | VolD | VolU |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | ↓↓↓  |      |      |      | F6   |            |      | \ |  | [ {  | ] }  | ↓↓↓  |
    |      |      |      |      |      |            |      |      |      |      |      |
    |------+------+------+------+------|            |------+------+------+------+------|
    | F7   | F8   | F9   | F10  | F11  |            |      |      |      |      | ↓↓↓  |
    |      |      |      |      |      |            |      |      |      |      |      |
    '------'------'------'------'------'            '------'------'------'------'------'
                            .------.------.      .------.------.
                            | ↓↓↓  | ↓↓↓  |      | ↓↓↓  | ↓↓↓  |
                            |      |      |      |      |      |
                            '------'------'      '------'------'
*/
    KC_F1,   KC_F2,    KC_F3,   KC_F4,   KC_F5,        KC_MPRV, KC_MNXT, KC_MPLY, KC_VOLD, KC_VOLU,
    _______, XXXXXXX,  XXXXXXX, XXXXXXX, KC_F6,        XXXXXXX, KC_BSLS, KC_LBRC, KC_RBRC, _______,
    KC_F7,   KC_F8,    KC_F9,   KC_F10,  KC_F11,       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                                _______, _______,      _______, _______
)

};


/* anti-idle config */
/* https://www.reddit.com/r/olkb/comments/fo6lo8/timed_key_press_using_qmk/ */
static uint32_t idle_key_timer = 0;
static bool idle_key_trigger = false;

/* macro configuration */
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case VIM_CTLU:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("u"));
            }
            break;
        case VIM_CTLD:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("d"));
            }
            break;
        /* anti-idle key */
        case NO_IDLE:
            if (record->event.pressed) {
                idle_key_trigger ^= true;
                if (idle_key_trigger) {
                    rgblight_set_layer_state(5, true); // toggle rgb_anti_idle_layer on
                } else {
                    rgblight_set_layer_state(5, false); // toggle rgb_anti_idle_layer off
                }
            }
            break;
    }
    return true;
};

void matrix_scan_user(void) {
    /* anti-idle key execution */
    if (timer_elapsed32(idle_key_timer) > 30000) { // 30000 = 30 seconds
        idle_key_timer = timer_read32();  // resets timer
        if (idle_key_trigger) {
            tap_code(KC_X);
        }
    }
}

/* tap dance configuration */
void dance_kvm_1 (tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        SEND_STRING(SS_TAP(X_A));
        reset_tap_dance (state);
    } else if (state->count >= 2) {
        SEND_STRING(SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_1) SS_DELAY(100) SS_TAP(X_ENT));
        reset_tap_dance (state);
    }
}
void dance_kvm_2 (tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        SEND_STRING(SS_TAP(X_R));
        reset_tap_dance (state);
    } else if (state->count >= 2) {
        SEND_STRING(SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_2) SS_DELAY(100) SS_TAP(X_ENT));
        reset_tap_dance (state);
    }
}
void dance_kvm_3 (tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        SEND_STRING(SS_TAP(X_S));
        reset_tap_dance (state);
    } else if (state->count >= 2) {
        SEND_STRING(SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_3) SS_DELAY(100) SS_TAP(X_ENT));
        reset_tap_dance (state);
    }
}
void dance_kvm_4 (tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        SEND_STRING(SS_TAP(X_T));
        reset_tap_dance (state);
    } else if (state->count >= 2) {
        SEND_STRING(SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_RCTL) SS_DELAY(100) SS_TAP(X_4) SS_DELAY(100) SS_TAP(X_ENT));
        reset_tap_dance (state);
    }
}

static void send_chat_paste(void) {
    const uint8_t saved_mods = get_mods();
    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    send_keyboard_report();

    tap_code(KC_ENT);
    wait_ms(50);
    tap_code16(C(KC_V));
    wait_ms(50);
    tap_code(KC_ENT);

    set_mods(saved_mods);
    send_keyboard_report();
}

void dance_chat_paste(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        tap_code(KC_T);
    } else if (state->count >= 2) {
        send_chat_paste();
    }
    reset_tap_dance(state);
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_KVM_1]      = ACTION_TAP_DANCE_FN(dance_kvm_1),
    [TD_KVM_2]      = ACTION_TAP_DANCE_FN(dance_kvm_2),
    [TD_KVM_3]      = ACTION_TAP_DANCE_FN(dance_kvm_3),
    [TD_KVM_4]      = ACTION_TAP_DANCE_FN(dance_kvm_4),
    [TD_CHAT_PASTE] = ACTION_TAP_DANCE_FN(dance_chat_paste),
};

/* per key configuration */

// https://precondition.github.io/home-row-mods#finding-the-sweet-spot
// https://docs.qmk.fm/#/tap_hold?id=hold-on-other-key-press
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CMD_TAB:  // make CMD SPC faster
        case SFT_Z:    // make bottom row SFT faster
        case SFT_SLSH: // make bottom row SFT faster
        case SFT_BSLS: // make bottom row SFT faster
            // Immediately select the hold action when another key is pressed.
            return true;
        default:
            // Do not select the hold action when another key is pressed.
            return false;
    }
}

// https://precondition.github.io/home-row-mods#finding-the-sweet-spot
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        /* adjust home row key timing to prevent letter rolls triggering modifiers */
        case HOME_A:
        case HOME_R:
        case HOME_S:
        case HOME_T:
        case HOME_N:
        case HOME_E:
        case HOME_I:
        case HOME_O:
            return TAPPING_TERM + 75;
        default:
            return TAPPING_TERM;
    }
}

// double tap to repeat keys that also have a hold function is now default behavior
// timing can be tweaked per hey as needed
// https://docs.qmk.fm/#/tap_hold?id=quick-tap-term
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case NUM_BSPC:
        case FUN_SPC:
        case CMD_ENT:
            return QUICK_TAP_TERM - 50;
        default:
            return QUICK_TAP_TERM;
    }
}

// https://docs.qmk.fm/#/tap_hold?id=permissive-hold
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case NUM_BSPC:
        case FUN_SPC:
            // Immediately select the hold action when another key is tapped.
            return true;
        default:
            // Do not select the hold action when another key is tapped.
            return false;
    }
}


/* caps word */
// https://docs.qmk.fm/#/feature_caps_word?id=configure-which-keys-are-word-breaking

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // keycodes that continue Caps Word, with shift applied
        case KC_A ... KC_Z:
            add_weak_mods(MOD_BIT(KC_LSFT));  // apply shift to next key
            return true;

        // keycodes that continue Caps Word, without shifting
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_MINS:
        case KC_UNDS:
        case KC_LSFT: // ensure manual shift does not break caps word
        case KC_RSFT: // ensure manual shift does not break caps word
            return true;

        default:
            return false;  // deactivate Caps Word
    }
}


/* custom lighting configuration */

// blok controller leds
const rgblight_segment_t PROGMEM rgb_capslock_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_GREEN} // light 2 LEDs, starting with LED 1
);

const rgblight_segment_t PROGMEM rgb_colemakdh_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_WHITE}
);

const rgblight_segment_t PROGMEM rgb_gaming_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_BLUE}
);

const rgblight_segment_t PROGMEM rgb_gaming2_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_BLUE}
);

const rgblight_segment_t PROGMEM rgb_anti_idle_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_ORANGE}
);

// array of layers
const rgblight_segment_t* const PROGMEM rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    rgb_capslock_layer,  // not used, see comment on duplicated layer below
    rgb_colemakdh_layer, // default layer
    rgb_gaming_layer,    // overrides other layers
    rgb_gaming2_layer,   // overrides other layers
    // there seems to be a bug activating layer 0, so adding caps as layer 4 as well
    rgb_capslock_layer,
    rgb_anti_idle_layer
);

void keyboard_post_init_user(void) {
    // enable the LED layers
    rgblight_layers = rgb_layers;
}

// activate rgb_capslock_layer when Caps Lock is on
bool led_update_user(led_t led_state) {
    rgblight_set_layer_state(4, led_state.caps_lock);
    return true;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(1, layer_state_cmp(state, _COLEMAK_DH));
    return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(2, layer_state_cmp(state, _GAME));
    rgblight_set_layer_state(3, layer_state_cmp(state, _GAME_FUN));
    return state;
}

// activate rgb_capslock_layer when Caps Word activates
void caps_word_set_user(bool active) {
    if (active) {
        rgblight_set_layer_state(4, true);
    } else {
        rgblight_set_layer_state(4, false);
    }
}
