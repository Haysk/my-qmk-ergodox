// ErgoDox EZ Glow — disposition "Graphite" alignée sur le Corne ZMK
// (github.com/Haysk/my-zmk-new_corne, branche ai_layout), OS en AZERTY.
// Les couches GAME et STREAM sont reprises telles quelles de l'Oryx DR0oK.
#include QMK_KEYBOARD_H
#include "keymap_french.h"

enum layers {
    BASE,    // Graphite
    NUM,     // NUMBER  (maintien Espace)
    SYM,     // SYMBOL  (maintien Entrée)
    FN,      // Fn
    GAME,    // repris d'Oryx
    STREAM,  // repris d'Oryx
    ACC,     // ACCENTS + souris (maintien Tab)
    NAVW,    // NAVWORD (tap du Shift gauche)
    NUMW,    // NUMWORD (tap du Shift droit)
};

enum custom_keycodes {
    SYM_CARET = SAFE_RANGE, // ^ littéral (touche morte + espace)
    LYR_COL,                // active / coupe les couleurs de couche
};

// ---- Pouces -----------------------------------------------------------------
#define TAB_ACC LT(ACC, KC_TAB)
#define SPC_NUM LT(NUM, KC_SPC)
#define ENT_SYM LT(SYM, KC_ENT)   // hold-preferred (voir get_hold_on_other_key_press)
#define SFT_NAV LSFT_T(KC_F23)    // maintien Shift, tap = Nav Word
#define SFT_NUM LSFT_T(KC_F24)    // maintien Shift, tap = Num Word

// ---- Home row mods ----------------------------------------------------------
#define HM_R LGUI_T(FR_R)
#define HM_T LALT_T(FR_T)
#define HM_S LCTL_T(FR_S)
#define HM_H LCTL_T(FR_H)
#define HM_A LALT_T(FR_A)
#define HM_E LGUI_T(FR_E)
// Couche NUMBER : en AZERTY les chiffres demandent Shift, ce ne sont pas des
// keycodes "basiques" -> tap remplacé dans process_record_user (custom_tap).
#define HN_4 LGUI_T(KC_F13)
#define HN_5 LALT_T(KC_F14)
#define HN_6 LCTL_T(KC_F15)
// Couche SYMBOL
#define HS_LPRN LGUI_T(FR_LPRN)
#define HS_RPRN LALT_T(FR_RPRN)
#define HS_RCBR LCTL_T(KC_F16)    // } = AltGr+= -> tap remplacé
#define HS_MINS LCTL_T(FR_MINS)
#define HS_UNDS LALT_T(FR_UNDS)
#define HS_EQL  LGUI_T(FR_EQL)

// ---- Touches double fonction de la couche STREAM (ex-DUAL_FUNC Oryx) --------
#define ST_PAST LSFT_T(KC_F17)    // tap Hyper+KP*, maintien Shift
#define ST_PPLS LT(0, KC_F18)     // tap +, maintien Hyper+KP+

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BASE] = LAYOUT_ergodox_pretty(
    XXXXXXX, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   XXXXXXX,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TT(STREAM),
    KC_BSPC, FR_B,    FR_L,    FR_D,    FR_W,    FR_Z,    XXXXXXX,      XXXXXXX, FR_QUOT, FR_F,    FR_O,    FR_U,    FR_J,    KC_DEL,
    KC_ESC,  FR_N,    HM_R,    HM_T,    HM_S,    FR_G,                           FR_Y,    HM_H,    HM_A,    HM_E,    FR_I,    FR_COLN,
    KC_APP,  FR_Q,    FR_X,    FR_M,    FR_C,    FR_V,    XXXXXXX,      XXXXXXX, FR_K,    FR_P,    FR_DOT,  FR_COMM, FR_SLSH, FR_SCLN,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TAB_ACC,                                          MO(FN),  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                                 XXXXXXX, XXXXXXX,      TT(GAME), XXXXXXX,
                                                          XXXXXXX,      XXXXXXX,
                                        SPC_NUM, SFT_NAV, KC_F13,       XXXXXXX, SFT_NUM, ENT_SYM
  ),

  [NUM] = LAYOUT_ergodox_pretty(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, FR_ASTR, FR_7,    FR_8,    FR_9,    FR_MINS, _______,      _______,   _______, KC_LCTL, KC_LALT, KC_LGUI, _______, _______,
    _______, FR_0,    HN_4,    HN_5,    HN_6,    FR_PLUS,                        _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
    _______, FR_DOT,  FR_1,    FR_2,    FR_3,    FR_COMM, _______,      _______, _______, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  [SYM] = LAYOUT_ergodox_pretty(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, FR_LBRC, FR_RBRC, SYM_CARET, _______,  _______, FR_DQUO, FR_ASTR, FR_QUES, FR_DLR,  FR_GRV,  _______,
    _______, FR_LCBR, HS_LPRN, HS_RPRN, HS_RCBR, FR_PLUS,                        FR_AMPR, HS_MINS, HS_UNDS, HS_EQL,  FR_EXLM, _______,
    _______, _______, _______, FR_LABK, FR_RABK, FR_AT,   _______,      _______, FR_PERC, FR_PIPE, FR_HASH, FR_TILD, FR_BSLS, _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  [FN] = LAYOUT_ergodox_pretty(
    KC_PWR,  _______, _______, _______, _______, _______, QK_BOOT,      _______, _______, _______, _______, _______, _______, _______,
    _______, KC_F12,  KC_F7,   KC_F8,   KC_F9,   _______, _______,      _______,   RM_SATU, RM_SATD, RM_VALU, RM_VALD, RM_TOGG, _______,
    _______, KC_F11,  KC_F4,   KC_F5,   KC_F6,   LYR_COL,                        RM_PREV, KC_LCTL, KC_LALT, KC_LGUI, _______, RM_NEXT,
    _______, KC_F10,  KC_F1,   KC_F2,   KC_F3,   _______, _______,      _______,  RM_SPDU, RM_SPDD, RM_HUEU, RM_HUED, _______, _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  // ---- Repris à l'identique d'Oryx (mêmes keycodes) ----
  [GAME] = LAYOUT_ergodox_pretty(
    KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_T,         _______, _______, _______, _______, _______, _______, _______,
    KC_P,    KC_M,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_G,         _______, _______, _______, _______, _______, _______, _______,
    KC_F5,   KC_LALT, KC_A,    KC_S,    KC_D,    KC_F,                           _______, _______, _______, _______, _______, _______,
    KC_TAB,  KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,         KC_LGUI, _______, _______, _______, _______, _______, _______,
    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,                                             _______, _______, _______, _______, _______,
                                                 KC_F4,   KC_F3,        _______, _______,
                                                          KC_F2,        _______,
                                        KC_LSFT, KC_SPC,  KC_F1,        _______, _______, _______
  ),

  [STREAM] = LAYOUT_ergodox_pretty(
    HYPR(KC_F1), HYPR(KC_F2), HYPR(KC_F3), HYPR(KC_F4), HYPR(KC_F5), HYPR(KC_F6), _______,              _______, _______, _______, _______, _______, _______, _______,
    HYPR(KC_F7), ST_PAST,     HYPR(KC_7),  HYPR(KC_8),  HYPR(KC_9),  HYPR(KC_MINS), HYPR(KC_F8),       _______, _______, _______, _______, _______, _______, _______,
    _______,     HYPR(KC_0),  HYPR(KC_4),  HYPR(KC_5),  HYPR(KC_6),  ST_PPLS,                                   _______, _______, _______, _______, _______, _______,
    HYPR(KC_F9), HYPR(KC_DOT), HYPR(KC_1), HYPR(KC_2),  HYPR(KC_3),  HYPR(KC_COMM), HYPR(KC_F10),      KC_LGUI, _______, _______, _______, _______, _______, _______,
    HYPR(KC_F12), HYPR(KC_F13), HYPR(KC_F14), HYPR(KC_F15), HYPR(KC_F16),                                              _______, _______, _______, _______, _______,
                                                 HYPR(KC_F11), _______, _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  // ---- Couches du Corne ajoutées ----
  [ACC] = LAYOUT_ergodox_pretty(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, FR_DIAE, _______, FR_UGRV, FR_EGRV, _______,
    _______, _______, MS_BTN3, MS_BTN2, MS_BTN1, _______,                        _______, MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, _______,
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, FR_CIRC, FR_AGRV, FR_EACU, FR_CCED, _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  [NAVW] = LAYOUT_ergodox_pretty(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                        _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),

  [NUMW] = LAYOUT_ergodox_pretty(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, FR_ASTR, FR_7,    FR_8,    FR_9,    FR_MINS, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, FR_0,    HN_4,    HN_5,    HN_6,    FR_PLUS,                        _______, _______, _______, _______, _______, _______,
    _______, FR_DOT,  FR_1,    FR_2,    FR_3,    FR_COMM, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______,                                          _______, _______, _______, _______, _______,
                                                 _______, _______,      _______, _______,
                                                          _______,      _______,
                                        _______, _______, _______,      _______, _______, _______
  ),
};

// Main de chaque touche pour Chordal Hold. Pouces rattachés à leur côté, comme
// dans les hold-trigger-key-positions ZMK (pouces opposés seulement).
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_ergodox_pretty(
    'L', 'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',                          'R', 'R', 'R', 'R', 'R',
                             'L', 'L',      'R', 'R',
                                  'L',      'R',
                        'L', 'L', 'L',      'R', 'R', 'R'
);
// clang-format on

// ---- Combo : les deux Shift pouces ensemble -> Caps Word ---------------------
const uint16_t PROGMEM caps_combo[] = {SFT_NAV, SFT_NUM, COMBO_END};
combo_t key_combos[] = {
    COMBO(caps_combo, CW_TOGG),
};

// ---- Réglages tap-hold par touche ---------------------------------------------
static bool is_home_row_mod(uint16_t keycode) {
    switch (keycode) {
        case HM_R: case HM_T: case HM_S: case HM_H: case HM_A: case HM_E:
        case HN_4: case HN_5: case HN_6:
        case HS_LPRN: case HS_RPRN: case HS_RCBR: case HS_MINS: case HS_UNDS: case HS_EQL:
            return true;
    }
    return false;
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    if (!is_home_row_mod(tap_hold_keycode)) {
        return true; // pouces & co : pas de règle de main (comme &lt / smart shifts ZMK)
    }
    // Raccourcis à une main gauche :
    // Ctrl sur S accepte C, V, W, Z et Tab (Ctrl+C / Ctrl+V / Ctrl+W / Ctrl+Z / Ctrl+Tab),
    // Alt sur T accepte Tab (Alt+Tab).
    switch (tap_hold_keycode) {
        case HM_S:
            if (other_keycode == FR_C || other_keycode == FR_V || other_keycode == FR_W || other_keycode == FR_Z || other_keycode == TAB_ACC) {
                return true;
            }
            break;
        case HM_T:
            if (other_keycode == TAB_ACC) {
                return true;
            }
            break;
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    // require-prior-idle-ms uniquement sur les home row mods, et seulement après
    // une touche de frappe (lettres, espace, . , ; /) comme le défaut QMK :
    // après Suppr, une flèche, Entrée... un Ctrl/Alt/Gui enchaîné reste un maintien.
    return is_home_row_mod(keycode) && is_flow_tap_key(prev_keycode) ? FLOW_TAP_TERM : 0;
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case TAB_ACC:
        case SPC_NUM:
            return 0; // &lt ZMK : pas de quick-tap, le maintien donne toujours la couche
    }
    return QUICK_TAP_TERM;
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    // Pouce Entrée : toute touche pressée pendant le maintien passe sur SYMBOL.
    return keycode == ENT_SYM;
}

// ---- Taps "non basiques" des mod-taps --------------------------------------------
static uint16_t custom_tap(uint16_t tap) {
    switch (tap) {
        case KC_F13: return FR_4;
        case KC_F14: return FR_5;
        case KC_F15: return FR_6;
        case KC_F16: return FR_RCBR;
        case KC_F17: return HYPR(KC_PAST);
    }
    return KC_NO;
}

static bool send_tap(keyrecord_t *record, uint16_t kc) {
    if (record->event.pressed) {
        register_code16(kc);
    } else {
        unregister_code16(kc);
    }
    return false;
}

// ---- Word layers (équivalent du module zmk-auto-layer) ---------------------------
// La couche reste active tant qu'on tape des touches de sa liste, puis se coupe
// d'elle-même : la touche qui la coupe tape quand même son caractère de base.
static uint8_t word_layer = 0;
static bool    layer_colors = true;

static void word_off(void) {
    if (word_layer) {
        layer_off(word_layer);
        word_layer = 0;
    }
}

static void word_toggle(uint8_t layer) {
    if (word_layer == layer) {
        word_off(); // re-tap : coupe manuellement
        return;
    }
    word_off();
    word_layer = layer;
    layer_on(layer);
}

// Keycode "tapé" par la touche, ou KC_NO si elle doit être ignorée
// (modificateurs, maintiens de couche : ignore-modifiers ZMK).
static uint16_t word_keycode(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_MOD_TAP(keycode)) {
        if (!record->tap.count) return KC_NO;
        uint16_t tap    = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
        uint16_t custom = custom_tap(tap);
        return custom ? custom : tap;
    }
    if (IS_QK_LAYER_TAP(keycode)) {
        return record->tap.count ? QK_LAYER_TAP_GET_TAP_KEYCODE(keycode) : KC_NO;
    }
    if (IS_QK_MOMENTARY(keycode) || IS_QK_LAYER_TAP_TOGGLE(keycode) || IS_QK_TOGGLE_LAYER(keycode) || IS_MODIFIER_KEYCODE(keycode) || keycode == CW_TOGG) {
        return KC_NO;
    }
    return keycode;
}

static bool word_continues(uint16_t keycode) {
    uint16_t basic = IS_QK_MODS(keycode) ? QK_MODS_GET_BASIC_KEYCODE(keycode) : keycode;
    if (word_layer == NAVW) {
        switch (basic) {
            case KC_LEFT: case KC_DOWN: case KC_UP: case KC_RGHT:
            case KC_HOME: case KC_END: case KC_PGUP: case KC_PGDN:
                return true;
        }
        return false;
    }
    switch (basic) {
        case KC_1 ... KC_0: // chiffres AZERTY (+ FR_MINS)
        case KC_COMM:       // FR_DOT
        case KC_M:          // FR_COMM
        case KC_EQL:        // FR_PLUS
        case KC_NUHS:       // FR_ASTR
        case KC_BSPC:
        case KC_DEL:
            return true;
    }
    return false;
}

// ---- Caps Word adapté à l'AZERTY (M = KC_SCLN, et KC_M est la virgule) -------------
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_L:
        case KC_N ... KC_Z:
        case KC_SCLN: // m
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_1 ... KC_0: // chiffres, _ et - (FR_UNDS = KC_8, FR_MINS = KC_6)
        case KC_BSPC:
        case KC_DEL:
            return true;
    }
    return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (word_layer && record->event.pressed && keycode != SFT_NAV && keycode != SFT_NUM) {
        uint16_t kc = word_keycode(keycode, record);
        if (kc != KC_NO && !word_continues(kc)) {
            word_off();
        }
    }

    switch (keycode) {
        case SFT_NAV:
        case SFT_NUM:
            if (record->tap.count) {
                if (record->event.pressed) {
                    word_toggle(keycode == SFT_NAV ? NAVW : NUMW);
                }
                return false;
            }
            return true; // maintien : Shift

        case HN_4:
        case HN_5:
        case HN_6:
        case HS_RCBR:
        case ST_PAST:
            if (record->tap.count) {
                return send_tap(record, custom_tap(QK_MOD_TAP_GET_TAP_KEYCODE(keycode)));
            }
            return true;

        case ST_PPLS:
            return send_tap(record, record->tap.count ? KC_PLUS : HYPR(KC_PPLS));

        case SYM_CARET:
            if (record->event.pressed) {
                tap_code16(FR_CIRC);
                tap_code(KC_SPC);
            }
            return false;

        case LYR_COL:
            if (record->event.pressed) {
                layer_colors = !layer_colors;
            }
            return false;
    }
    return true;
}

// ---- LEDs ----------------------------------------------------------------------
void keyboard_post_init_user(void) {
    rgb_matrix_enable_noeeprom();
}

bool rgb_matrix_indicators_user(void) {
    if (!layer_colors) {
        return true;
    }
    hsv_t hsv = {131, 255, 255}; // cyan (couleur Oryx des couches de frappe)
    if (is_caps_word_on()) {
        hsv = (hsv_t){0, 255, 255}; // rouge
    } else {
        switch (get_highest_layer(layer_state)) {
            case GAME:   hsv = (hsv_t){0, 0, 255};    break; // blanc (Oryx)
            case STREAM: hsv = (hsv_t){188, 255, 255}; break; // violet (Oryx)
            case NAVW:   hsv = (hsv_t){85, 255, 255};  break; // vert
            case NUMW:   hsv = (hsv_t){21, 255, 255};  break; // orange
        }
    }
    hsv.v   = rgb_matrix_get_val();
    rgb_t c = hsv_to_rgb(hsv);
    rgb_matrix_set_color_all(c.r, c.g, c.b);
    return false;
}

// Les 3 petites LEDs au-dessus de la main droite, comme dans Oryx.
layer_state_t layer_state_set_user(layer_state_t state) {
    ergodox_board_led_off();
    ergodox_right_led_1_off();
    ergodox_right_led_2_off();
    ergodox_right_led_3_off();
    uint8_t layer = get_highest_layer(state);
    if (layer == NUM || layer == GAME || layer == STREAM || layer >= NAVW) ergodox_right_led_1_on();
    if (layer == SYM || layer == GAME || layer == ACC || layer >= NAVW) ergodox_right_led_2_on();
    if (layer == FN || layer == STREAM || layer == ACC || layer >= NAVW) ergodox_right_led_3_on();
    return state;
}
