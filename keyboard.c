static bool trackball_enable = true;

static void reset_trackball_state(void) {
    led_t led_usb_state = host_keyboard_led_state();
    if (led_usb_state.scroll_lock) {
        tap_code(KC_SCRL);
    }
    if (led_usb_state.num_lock) {
        tap_code(KC_NUM);
    }
}

static bool process_trackball_keys(uint16_t keycode, keyrecord_t* record) {
    led_t led_usb_state = host_keyboard_led_state();
    switch (keycode) {
        case TB_TOGG:
            if (record->event.pressed) {
                trackball_enable = !trackball_enable;

                reset_trackball_state();
            }
            return false;

        case TB_LOFF:
            if (record->event.pressed) {
                layer_off(_TRACKBALL);
                reset_trackball_state();
            }
            return false;

        case SCROLL:
            if (!trackball_enable) {
                return false;
            }
            const uint8_t mods = get_mods();
            del_mods(MOD_MASK_CSAG);
            if (record->event.pressed) {
                if (!led_usb_state.num_lock) {
                    tap_code(KC_NUM);
                }
            } else {
                if (led_usb_state.num_lock) {
                    tap_code(KC_NUM);
                }
            }
            set_mods(mods);
            return false;

        case KB_M:
            if (!trackball_enable) {
                if (record->event.pressed) {
                    register_code(KC_M);
                } else {
                    unregister_code(KC_M);
                }
                return false;
            }

            if (record->tap.count) {
                if (record->event.pressed) {
                    register_code(KC_M);
                } else {
                    unregister_code(KC_M);
                }
            } else {
                const uint8_t mods = get_mods();
                del_mods(MOD_MASK_CSAG);
                if (record->event.pressed) {
                    if (!led_usb_state.num_lock) {
                        tap_code(KC_NUM);
                    }
                } else {
                    if (led_usb_state.num_lock) {
                        tap_code(KC_NUM);
                    }
                }
                set_mods(mods);
            }
            return false;


        case MS_BTN1:
        case MS_BTN2:
        case MS_BTN3:
            return true;
            
        default:
            if (!led_usb_state.scroll_lock) {
                layer_off(_TRACKBALL);
            }
            return true;
    }

    if (chordal_hold_handedness(record->event.key) == 'R') {
        layer_off(_TRACKBALL);
        return true;
    }
    return true;
}

static uint32_t trackball_callback(uint32_t trigger_time, void *cb_arg) {
    layer_off(_TRACKBALL);
    return 0;
}

static deferred_token trackball_layer_token = INVALID_DEFERRED_TOKEN;

#define TRACKBALL_LAYER_TIMEOUT 500

static void process_trackball(void) {

    led_t led_usb_state = host_keyboard_led_state();

    if (!trackball_enable || IS_LAYER_ON(_NUMPAD)) {
        return;
    }

    if (led_usb_state.scroll_lock) {
        cancel_deferred_exec(trackball_layer_token);
        layer_on(_TRACKBALL);
    } else {
        trackball_layer_token = defer_exec(TRACKBALL_LAYER_TIMEOUT, trackball_callback, NULL);
    }
}