/* Copyright 2021 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

enum custom_keycodes {
    GRV_ESC = SAFE_RANGE,
    PGUP_HOME,
    PGDN_END,
    KC5_F5,
    KC6_F6,
    KC7_F7,
    KC8_F8,
    MAC_SLEEP
};

// clang-format off
enum layers{
  MAC_BASE,
  WIN_BASE,
  MAC_FN1,
  WIN_FN1,
  FN2,
  SPACE_FN
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t grv_esc_timer;
    static uint16_t pgup_home_timer;
    static uint16_t pgdn_end_timer;
    static uint16_t kc5_f5_timer;
    static uint16_t kc6_f6_timer;
    static uint16_t kc7_f7_timer;
    static uint16_t kc8_f8_timer;

    switch (keycode) {
        case GRV_ESC:
            if (record->event.pressed) {
                grv_esc_timer = timer_read();
            } else {
                if (timer_elapsed(grv_esc_timer) < TAPPING_TERM) {
                    tap_code(KC_GRV);
                } else {
                    tap_code(KC_ESC);
                }
            }
            return false;
        case PGUP_HOME:
            if (record->event.pressed) {
                pgup_home_timer = timer_read();
            } else {
                if (timer_elapsed(pgup_home_timer) < TAPPING_TERM) {
                    tap_code(KC_PGUP);
                } else {
                    tap_code(KC_HOME);
                }
            }
            return false;
        case PGDN_END:
            if (record->event.pressed) {
                pgdn_end_timer = timer_read();
            } else {
                if (timer_elapsed(pgdn_end_timer) < TAPPING_TERM) {
                    tap_code(KC_PGDN);
                } else {
                    tap_code(KC_END);
                }
            }
            return false;
        case KC5_F5:
            if (record->event.pressed) {
                kc5_f5_timer = timer_read();
            } else {
                if (timer_elapsed(kc5_f5_timer) < TAPPING_TERM) {
                    tap_code(KC_5);
                } else {
                    tap_code(KC_F5);
                }
            }
            return false;
        case KC6_F6:
            if (record->event.pressed) {
                kc6_f6_timer = timer_read();
            } else {
                if (timer_elapsed(kc6_f6_timer) < TAPPING_TERM) {
                    tap_code(KC_6);
                } else {
                    tap_code(KC_F6);
                }
            }
            return false;
        case KC7_F7:
            if (record->event.pressed) {
                kc7_f7_timer = timer_read();
            } else {
                if (timer_elapsed(kc7_f7_timer) < TAPPING_TERM) {
                    tap_code(KC_7);
                } else {
                    tap_code(KC_F7);
                }
            }
            return false;
        case KC8_F8:
            if (record->event.pressed) {
                kc8_f8_timer = timer_read();
            } else {
                if (timer_elapsed(kc8_f8_timer) < TAPPING_TERM) {
                    tap_code(KC_8);
                } else {
                    tap_code(KC_F8);
                }
            }
            return false;
        case MAC_SLEEP:
            if (record->event.pressed) {
                register_code(KC_LOPT);
                register_code(KC_LCMD);
                tap_code(KC_EJCT);
                unregister_code(KC_LCMD);
                unregister_code(KC_LOPT);
            }
            return false;
    }

    return true;
}

/*  LED index mapping (LAYOUT_ansi_68 order):
 *  Row 0:  0(ESC)  1(1)  2(2)  3(3)  4(4)  5(5)  6(6)  7(7)  8(8)  9(9)  10(0)  11(-)  12(=)  13(BS)  14(DEL)
 *  Row 1: 15(TAB) 16(Q) 17(W) 18(E) 19(R) 20(T) 21(Y) 22(U) 23(I) 24(O)  25(P) 26([)  27(])  28(\)   29(HOME)
 *  Row 2: 30(CAP) 31(A) 32(S) 33(D) 34(F) 35(G) 36(H) 37(J) 38(K) 39(L)  40(;) 41(')         42(ENT) 43(PGU)
 *  Row 3: 44(LSF) 45(Z) 46(X) 47(C) 48(V) 49(B) 50(N) 51(M) 52(,) 53(.)  54(/) 55(RSF) 56(UP) 57(PGD)
 *  Row 4: 58(CTL) 59(OPT) 60(CMD)          61(SPC)           62(CMD) 63(FN1) 64(FN2) 65(LT) 66(DN) 67(RT)
 */

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    if (layer <= WIN_BASE) {
        return false;  // no indicators on base layers
    }

    // dim all keys first on active layers
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, 0, 0, 0);
    }

    switch (layer) {
        case SPACE_FN:
            // F1-F9 on number row (cyan)
            for (uint8_t i = 1; i <= 9; i++) {
                rgb_matrix_set_color(i, 0, 255, 255);
            }
            // HJKL arrows (cyan)
            rgb_matrix_set_color(36, 0, 255, 255);  // H → Left
            rgb_matrix_set_color(37, 0, 255, 255);  // J → Down
            rgb_matrix_set_color(38, 0, 255, 255);  // K → Up
            rgb_matrix_set_color(39, 0, 255, 255);  // L → Right
            break;

        case MAC_FN1:
        case WIN_FN1:
            // Row 0: media & system keys (amber)
            for (uint8_t i = 0; i <= 12; i++) {
                rgb_matrix_set_color(i, 255, 176, 0);
            }
            rgb_matrix_set_color(14, 255, 50, 0);   // Sleep (red-amber)
            // Row 1: BT host keys
            rgb_matrix_set_color(16, 0, 100, 255);   // BT1 (blue)
            rgb_matrix_set_color(17, 0, 100, 255);   // BT2
            rgb_matrix_set_color(18, 0, 100, 255);   // BT3
            rgb_matrix_set_color(29, 0, 255, 100);   // RGB Toggle (green)
            // Row 2: RGB controls (green)
            rgb_matrix_set_color(30, 0, 255, 100);   // RGB Toggle
            rgb_matrix_set_color(31, 0, 255, 100);   // RGB Mode
            rgb_matrix_set_color(32, 0, 255, 100);   // RGB VAI
            rgb_matrix_set_color(33, 0, 255, 100);   // RGB HUI
            rgb_matrix_set_color(34, 0, 255, 100);   // RGB SAI
            rgb_matrix_set_color(35, 0, 255, 100);   // RGB SPI
            rgb_matrix_set_color(43, 0, 255, 100);   // PgUp → RGB VAI
            // Row 3: RGB controls (green)
            rgb_matrix_set_color(45, 0, 255, 100);   // RGB RMode
            rgb_matrix_set_color(46, 0, 255, 100);   // RGB VAD
            rgb_matrix_set_color(47, 0, 255, 100);   // RGB HUD
            rgb_matrix_set_color(48, 0, 255, 100);   // RGB SAD
            rgb_matrix_set_color(49, 0, 255, 100);   // RGB SPD
            rgb_matrix_set_color(50, 150, 0, 255);   // NK Toggle (purple)
            rgb_matrix_set_color(57, 0, 255, 100);   // PgDn → RGB VAD
            break;

        case FN2:
            // Row 0: tilde + F1-F12 (green)
            for (uint8_t i = 0; i <= 12; i++) {
                rgb_matrix_set_color(i, 0, 255, 0);
            }
            // Volume (magenta)
            rgb_matrix_set_color(43, 255, 0, 200);   // PgUp → Vol Up
            rgb_matrix_set_color(57, 255, 0, 200);   // PgDn → Vol Down
            // Battery level (orange)
            rgb_matrix_set_color(49, 255, 100, 0);   // B → BAT_LVL
            break;

    }

    return false;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[MAC_BASE] = LAYOUT_ansi_68(
     GRV_ESC,  KC_1,     KC_2,     KC_3,     KC_4,     KC5_F5,   KC6_F6,   KC7_F7,   KC8_F8,   KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, KC_DEL,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS, RGB_MOD,
     KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,  PGUP_HOME,
     KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    PGDN_END,
     KC_LCTL,  KC_LOPTN, KC_LCMMD,                     LT(SPACE_FN,KC_SPC),                       KC_RCMMD,MO(MAC_FN1),MO(FN2), KC_LEFT,  KC_DOWN, KC_RGHT),

[WIN_BASE] = LAYOUT_ansi_68(
     KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC5_F5,   KC6_F6,   KC7_F7,   KC8_F8,   KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, KC_DEL,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS, RGB_MOD,
     KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,  PGUP_HOME,
     KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    PGDN_END,
     KC_LCTL,  KC_LGUI,  KC_LALT,                      LT(SPACE_FN,KC_SPC),                       KC_RALT, MO(WIN_FN1),MO(FN2), KC_LEFT,  KC_DOWN, KC_RGHT),

[MAC_FN1] = LAYOUT_ansi_68(
     KC_GRV,   KC_BRID,  KC_BRIU,  KC_MCTL,  KC_LPAD,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_TRNS,  MAC_SLEEP,
     KC_TRNS,  BT_HST1,  BT_HST2,  BT_HST3,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  RGB_TOG,
     RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,            KC_TRNS,  RGB_VAI,
     KC_TRNS,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  NK_TOGG,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  RGB_VAD,
     KC_TRNS,  KC_TRNS,  KC_TRNS,                                KC_TRNS,                      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS),

[WIN_FN1] = LAYOUT_ansi_68(
     KC_GRV,   KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_TRNS,  MAC_SLEEP,
     KC_TRNS,  BT_HST1,  BT_HST2,  BT_HST3,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  RGB_TOG,
     RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,            RGB_VAI,
     KC_TRNS,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  NK_TOGG,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  RGB_VAD,
     KC_TRNS,  KC_TRNS,  KC_TRNS,                                KC_TRNS,                      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS),

[FN2] = LAYOUT_ansi_68(
     KC_TILD,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,            KC_TRNS,  KC_VOLU,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  BAT_LVL,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_VOLD,
     KC_TRNS,  KC_TRNS,  KC_TRNS,                                KC_TRNS,                      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS),

[SPACE_FN] = LAYOUT_ansi_68(
     KC_TRNS,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT,  KC_TRNS,  KC_TRNS,            KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
     KC_TRNS,  KC_TRNS,  KC_TRNS,                                KC_TRNS,                      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS),
};
