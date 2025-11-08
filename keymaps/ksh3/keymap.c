/*
Copyright 2012 Jun Wako <wakojun@gmail.com>
Copyright 2015 Jack Humbert
This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.
This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.

enum layer_number {
    _QWERTY = 0,
    _RAISE,
};

enum custom_keycodes {
    OPSYM = SAFE_RANGE,
};

#define KC_ KC_TRNS
#define RAISE_TAB LT(_RAISE, KC_TAB)
#define LSFT_SPC LSFT_T(KC_SPC)
#define RSFT_ENT RSFT_T(KC_ENT)
#define CMD_JA RGUI_T(KC_LNG1)
#define CMD_EN RGUI_T(KC_LNG2)
#define CMD_DEL LGUI_T(KC_DEL)
#define ALT_BS ALT_T(KC_BSPC)
#define ALT_EN ALT_T(KC_LNG2)
#define CTRL_ESC LCTL_T(KC_ESC)
#define LA_SEL MEH(KC_LEFT)
#define LA_SEL_AL SGUI(KC_LEFT)
#define RA_SEL MEH(KC_RIGHT)
#define RA_SEL_AL SGUI(KC_RIGHT)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  //   &^ Q W E R T Y U I O P =+
  //   [{ A S D F G H J K L ;: '"
  //   ]} Z X C V B N M ,< .> /? -_
  [_QWERTY] = LAYOUT( \
  //,--------+--------+---------+--------+---------+--------.   ,--------+---------+--------+---------+--------+--------.
     OPSYM, KC_Q   , KC_W    , KC_E   , KC_R    , KC_T   ,     KC_Y   , KC_U    , KC_I   , KC_O    , KC_P   , KC_EQL,
  //|--------+--------+---------+--------+---------+--------|   |--------+---------+--------+---------+--------+--------|
     KC_LBRC , KC_A   , KC_S    , KC_D   , KC_F    , KC_G   ,     KC_H   , KC_J    , KC_K   , KC_L    , KC_SCLN, KC_QUOT,
  //|--------+--------+---------+--------+---------+--------|   |--------+---------+--------+---------+--------+--------|
     KC_RBRC, KC_Z   , KC_X    , KC_C   , KC_V    , KC_B   ,     KC_N   , KC_M    , KC_COMM, KC_DOT  , KC_SLSH, KC_MINS,
  //`--------+--------+---------+--------+---------+--------/   \--------+---------+--------+---------+--------+--------'
                       ALT_BS  , CMD_DEL, LSFT_SPC, CTRL_ESC,    RAISE_TAB, RSFT_ENT, CMD_JA, ALT_EN
  //                 `----------+--------+---------+--------'   `--------+---------+--------+---------'
  ),
  //   `~ 1! 2@ 3# 4$ 5% 6^ 7& 8* 9( 0) \|
  //   BD BU VU VD LSA LS RS RSA ← ↓ ↑ → VU VD
  //   F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 F12

  [_RAISE] = LAYOUT( \
  //,--------+--------+--------+--------+--------+--------.   ,--------+--------+--------+--------+--------+--------.
     KC_GRV, KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,     KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , KC_BSLS,
  //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
     KC_SCRL, KC_PAUSE, LA_SEL_AL, LA_SEL, RA_SEL, RA_SEL_AL,   KC_LEFT, KC_DOWN,  KC_UP , KC_RGHT, KC_KB_VOLUME_DOWN, KC_KB_VOLUME_UP ,
  //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
     KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  , KC_F6  ,     KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 ,
  //`--------+--------+--------+--------+--------+--------/   \--------+--------+--------+--------+--------+--------'
                       _______, _______, _______, _______,     _______, _______, _______, _______
  //                  `--------+--------+--------+--------'   `--------+--------+--------+--------'
  ),
};

void matrix_init_user(void) {
  #ifdef SSD1306OLED
    iota_gfx_init(!has_usb());
  #endif
}

#ifdef SSD1306OLED

const char *read_layer_state(void);
const char *read_logo(void);
void set_keylog(uint16_t keycode, keyrecord_t *record);
const char *read_keylog(void);
const char *read_keylogs(void);

void matrix_scan_user(void) {
  iota_gfx_task();
}

void matrix_render_user(struct CharacterMatrix *matrix) {
  if (is_master) {
    matrix_write_ln(matrix, read_layer_state());
    matrix_write_ln(matrix, read_keylog());
    matrix_write_ln(matrix, read_keylogs());
  } else {
    matrix_write(matrix, read_logo());
  }
}

void matrix_update(struct CharacterMatrix *dest, const struct CharacterMatrix *source) {
  if (memcmp(dest->display, source->display, sizeof(dest->display))) {
    memcpy(dest->display, source->display, sizeof(dest->display));
    dest->dirty = true;
  }
}

void iota_gfx_task_user(void) {
  struct CharacterMatrix matrix;
  matrix_clear(&matrix);
  matrix_render_user(&matrix);
  matrix_update(&display, &matrix);
}
#endif

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case LSFT_SPC:
    case RSFT_ENT:
    case CTRL_ESC:
    case RAISE_TAB:
    case CMD_JA:
    case ALT_EN:
      return TAPPING_TERM + 30;
    default:
      return TAPPING_TERM;
  }
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case LSFT_SPC:
    case RSFT_ENT:
    case RAISE_TAB:
      return true;
  }
  return false;
}

bool get_ignore_mod_tap_interrupt(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case CTRL_ESC:
    case CMD_DEL:
      return true;
  }
  return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  static bool lshift_pressed= false;
  static bool rshift_pressed = false;
  static bool ctrl_pressed = false;

  if (record->event.pressed) {
    #ifdef SSD1306OLED
        set_keylog(keycode, record);
    #endif
  }

  switch (keycode) {
    case _QWERTY:
      if (record->event.pressed) {
        set_single_persistent_default_layer(_QWERTY);
      }
      return false;
    case _RAISE:
      if (record->event.pressed) {
        layer_on(_RAISE);
      } else {
        layer_off(_RAISE);
      }
      return false;
    case CTRL_ESC:
      ctrl_pressed = keyboard_report->mods && MOD_BIT(KC_LCTL);
      if (record->event.pressed && !ctrl_pressed) {
        tap_code(KC_LNG2);
        return true;
      }
      break;
    case OPSYM:
    lshift_pressed = keyboard_report->mods && MOD_BIT(KC_LSFT);
    rshift_pressed = keyboard_report->mods && MOD_BIT(KC_RSFT);

    if (record->event.pressed) {
        if (rshift_pressed || lshift_pressed) {
        tap_code(KC_6);
        } else {
        register_code(KC_LSFT);
        tap_code(KC_7);
        unregister_code(KC_LSFT);
        }
    }
    return false;
  }
  return true;
}
