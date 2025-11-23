#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT( DRAG_SCROLL )
};

static bool num_lock_now = false;
static bool num_lock_last = false;

void housekeeping_task_user(void) {
    led_t led_usb_state = host_keyboard_led_state();
    
    num_lock_now = led_usb_state.num_lock;

    if (num_lock_now != num_lock_last) {
        toggle_drag_scroll();
    }

    num_lock_last = num_lock_now;
}

#define MOTION_DEBOUNCE 200

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    static bool was_moving = false;
    static uint16_t last_motion = 0;

    bool is_moving = (mouse_report.x || mouse_report.y);
    led_t led_usb_state = host_keyboard_led_state();

    if (is_moving) {
        last_motion = timer_read();
        if (!was_moving) {
            if (!led_usb_state.scroll_lock) {
                tap_code(KC_SCRL);
            }
            was_moving = true;
        }
    } else {
        if (was_moving && timer_elapsed(last_motion) > MOTION_DEBOUNCE) {
            if (led_usb_state.scroll_lock) {
                tap_code(KC_SCRL);
            }
            was_moving = false;
        }
    }

    return mouse_report;
}