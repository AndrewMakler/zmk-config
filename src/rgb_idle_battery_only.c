/*
 * Underglow idle auto-off, but only on battery.
 *
 * - USB plugged in: underglow stays on, even when the keyboard is idle.
 * - On battery: underglow turns off when the keyboard goes idle
 *   (CONFIG_ZMK_IDLE_TIMEOUT, 30 seconds by default) and comes back on
 *   with the next key press.
 *
 * Only lights that this code turned off are turned back on, so turning the
 * underglow off yourself (Fn + Space) is always respected.
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>

#include <zmk/activity.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/rgb_underglow.h>
#include <zmk/usb.h>

static bool turned_off_by_idle = false;

static bool usb_powered(void) {
#if IS_ENABLED(CONFIG_ZMK_USB)
    return zmk_usb_is_powered();
#else
    return false;
#endif
}

static int rgb_idle_battery_only_listener(const zmk_event_t *eh) {
    bool active = zmk_activity_get_state() == ZMK_ACTIVITY_ACTIVE;

    if (active || usb_powered()) {
        // Typing again, or plugged in: restore the lights if we turned them off.
        if (turned_off_by_idle) {
            turned_off_by_idle = false;
            zmk_rgb_underglow_on();
        }
    } else {
        // Idle on battery: turn the lights off if they are on.
        bool on = false;
        if (zmk_rgb_underglow_get_state(&on) == 0 && on) {
            turned_off_by_idle = true;
            zmk_rgb_underglow_off();
        }
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(rgb_idle_battery_only, rgb_idle_battery_only_listener);
ZMK_SUBSCRIPTION(rgb_idle_battery_only, zmk_activity_state_changed);
#if IS_ENABLED(CONFIG_ZMK_USB)
ZMK_SUBSCRIPTION(rgb_idle_battery_only, zmk_usb_conn_state_changed);
#endif
