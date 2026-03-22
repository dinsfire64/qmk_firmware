// Copyright 2024 yangzheng20003 (@yangzheng20003)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "timer.h"

enum layers {
    _BL = 0,
    _FL,
    _MBL,
    _MFL,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BL] = LAYOUT( /* win Base */
        KC_ESC,   KC_1,     KC_2,     KC_3,   KC_4,   KC_5,   KC_6,    KC_7,   KC_8,   KC_9,     KC_0,     KC_MINS,    KC_EQL,  KC_BSPC,
        KC_TAB,   KC_Q,     KC_W,     KC_E,   KC_R,   KC_T,   KC_Y,    KC_U,   KC_I,   KC_O,     KC_P,     KC_LBRC,    KC_RBRC, KC_BSLS,
        KC_CAPS,  KC_A,     KC_S,     KC_D,   KC_F,   KC_G,   KC_H,    KC_J,   KC_K,   KC_L,     KC_SCLN,  KC_QUOT,    KC_BSLS, KC_ENT ,
        KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,   KC_C,   KC_V,   KC_B,    KC_N,   KC_M,   KC_COMM,  KC_DOT,   KC_SLSH,    KC_INT1, KC_RSFT,
        KC_LCTL,  KC_LGUI,  KC_LALT,                          KC_SPC,                            KC_RALT,  MO(_FL),    MO(_MBL),  KC_RCTL
    ),

    [_FL] = LAYOUT( /* win FN */
        KC_GRV,   KC_F1,    KC_F2,      KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,    KC_F8,  KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,
        KC_TEST,  _______,  KC_UP,  _______, _______, _______,  _______, _______, KC_UP, _______,  KC_PSCR,  KC_HOME,  KC_END,   _______,
        EE_CLR,   KC_LEFT,  KC_DOWN,   KC_RIGHT, _______, _______,  _______, KC_LEFT, KC_DOWN , KC_RIGHT,  KC_PGUP,  KC_PGDN, _______,   _______,
        _______,  _______,  _______,   _______, _______, _______,  _______, _______, _______, KC_SCRL,  KC_INS,   KC_DEL,  _______,   MO(_MFL),
        QK_BOOT,  _______,  _______,                               _______,                            _______,  _______,  KC_APP,    MO(_MBL)
    ),

    [_MBL] = LAYOUT(
        _______,   KC_BT1,   KC_BT2,   KC_BT3,  KC_2G4, _______,  _______, _______, RGB_HUI,  RGB_MOD, RGB_TOG,  RGB_VAD,  RGB_VAI,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,                              _______,                             _______,  _______,  _______,  _______
    ),

    [_MFL] = LAYOUT(
        QK_BOOT,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______, _______, _______,  _______, _______, _______, _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,                              _______,                             _______,  _______,  _______,  _______
    ),
};

// clang-format on

static uint32_t last_activity_timer  = 0;
static bool     rgb_lighting_enabled = true;

#define MINUTES_TO_MS(ms) ((ms) * 60UL * 1000UL)
#define RGB_SLEEP_TIMER (MINUTES_TO_MS(60))

// note: qmk compile -kb redragon/k717 -km din
// note: qmk flash -kb redragon/k717 -km din

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        last_activity_timer = timer_read32();

        // Wake up lighting if it was off
        if (!rgb_lighting_enabled) {
            rgb_lighting_enabled = true;
            rgblight_enable_noeeprom();
        }
    }
    return true;
}

void housekeeping_task_user(void) {
    if (rgb_lighting_enabled && timer_elapsed32(last_activity_timer) > RGB_SLEEP_TIMER) {
        rgb_lighting_enabled = false;
        rgblight_disable_noeeprom(); // Turns off lighting
    }
}

#define STATIC_MODS_COLOR 0x00, 0x78, 0xff

bool rgb_matrix_indicators_user(void) {
    if (host_keyboard_led_state().caps_lock) {
        rgb_matrix_set_color(28, 255, 0, 0); // Caps Lock red
    } else {
        rgb_matrix_set_color(28, STATIC_MODS_COLOR); // caps
    }

    if (host_keyboard_led_state().scroll_lock) {
        rgb_matrix_set_color(51, 255, 0, 0); // scroll lock red
    }

    rgb_matrix_set_color(0, STATIC_MODS_COLOR); // esc

    rgb_matrix_set_color(13, STATIC_MODS_COLOR); // BSPC
    rgb_matrix_set_color(14, STATIC_MODS_COLOR); // TAB

    rgb_matrix_set_color(27, STATIC_MODS_COLOR); // BSL

    rgb_matrix_set_color(41, STATIC_MODS_COLOR); // ENT
    rgb_matrix_set_color(42, STATIC_MODS_COLOR); // LEFT_SFT

    rgb_matrix_set_color(55, STATIC_MODS_COLOR); // RIGHT_SFT
    rgb_matrix_set_color(56, STATIC_MODS_COLOR); // LEFT_CTL
    rgb_matrix_set_color(57, STATIC_MODS_COLOR); // LEFT_GUI
    rgb_matrix_set_color(58, STATIC_MODS_COLOR); // LEFT_ALT
    rgb_matrix_set_color(59, STATIC_MODS_COLOR); // Space
    rgb_matrix_set_color(60, STATIC_MODS_COLOR); // RIGHT_ALT
    rgb_matrix_set_color(61, STATIC_MODS_COLOR); // FN
    rgb_matrix_set_color(62, STATIC_MODS_COLOR); // App
    rgb_matrix_set_color(63, STATIC_MODS_COLOR); // RIGHT_CTL

    // Add others if needed
    return false;
}
