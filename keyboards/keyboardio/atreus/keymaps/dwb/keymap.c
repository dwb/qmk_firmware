#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif

enum custom_keycodes {
    DUAL_ALT = SAFE_RANGE,
};

#define DUAL_ALT_SWAP_MS 1000

static bool     dual_alt_held    = false;
static bool     dual_alt_swapped = false;
static uint16_t dual_alt_timer   = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == DUAL_ALT) {
        if (record->event.pressed) {
            register_code(KC_LALT);
            dual_alt_held    = true;
            dual_alt_swapped = false;
            dual_alt_timer   = timer_read();
        } else {
            unregister_code(dual_alt_swapped ? KC_RALT : KC_LALT);
            dual_alt_held    = false;
            dual_alt_swapped = false;
        }
        return false;
    }
    return true;
}

void matrix_scan_user(void) {
    if (dual_alt_held && !dual_alt_swapped
        && timer_elapsed(dual_alt_timer) > DUAL_ALT_SWAP_MS) {
        unregister_code(KC_LALT);
        register_code(KC_RALT);
        dual_alt_swapped = true;
    }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_ESC, KC_TAB, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, MO(1), MO(2), KC_LCTL, KC_BSPC, KC_LGUI, KC_LSFT, DUAL_ALT, KC_RSFT, KC_SPC, KC_RCTL, KC_QUOT, KC_ENT),
    [1] = LAYOUT(KC_VOLU, KC_NO, KC_NO, KC_ENT, KC_NO, KC_GRV, KC_7, KC_8, KC_9, KC_MINS, KC_VOLD, KC_NO, KC_NO, KC_SPC, KC_NO, KC_NO, KC_4, KC_5, KC_6, KC_EQL, KC_MPLY, MO(4), KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, LALT(KC_3), KC_1, KC_2, KC_3, KC_BSLS, KC_NO, MO(3), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_0, KC_DOT, KC_TRNS),
    [2] = LAYOUT(KC_NO, KC_PGUP, KC_NO, KC_ENT, KC_NO, KC_NO, KC_LBRC, KC_RBRC, KC_NO, KC_NO, KC_HOME, KC_PGDN, KC_END, KC_SPC, KC_NO, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_NO, KC_NO, KC_NO, SGUI(KC_LBRC), SGUI(KC_RBRC), KC_NO, KC_NO, KC_NO, KC_NO, KC_LPRN, KC_RPRN, KC_NO, KC_NO, MO(3), KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO),
    [3] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_VOLU, KC_F7, KC_F8, KC_F9, KC_F12, KC_F13, KC_F14, KC_F15, KC_NO, KC_NO, KC_VOLD, KC_F4, KC_F5, KC_F6, KC_F11, KC_F19, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, HYPR(KC_S), HYPR(KC_L), KC_F1, KC_F2, KC_F3, KC_F10, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, HYPR(KC_SPC), KC_RCTL, KC_NO, KC_MPLY),
    [4] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_PAST, KC_P7, KC_P8, KC_P9, KC_PPLS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_PSLS, KC_P4, KC_P5, KC_P6, KC_PCMM, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_P1, KC_P2, KC_P3, KC_PEQL, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_P0, KC_P0, KC_PDOT, KC_PENT)
};




#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif // OTHER_KEYMAP_C
