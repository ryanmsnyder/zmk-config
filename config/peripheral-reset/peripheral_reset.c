#include <zephyr/sys/reboot.h>
#include <zmk/events/position_state_changed.h>

// Six-column Corne, third row, outermost right key (RB5), before the thumbs.
#define RESET_POSITION 35
#define TAP_TERM_MS 200

static int peripheral_reset_listener(const zmk_event_t *event) {
    static int64_t last_release;
    static unsigned int taps;
    static bool pressed;
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(event);

    if (!key || key->source != ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (key->position != RESET_POSITION) {
        if (key->state) {
            taps = 0;
        }
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (key->state == pressed) {
        return ZMK_EV_EVENT_BUBBLE;
    }
    pressed = key->state;
    if (!pressed) {
        last_release = key->timestamp;
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (key->timestamp - last_release > TAP_TERM_MS) {
        taps = 0;
    }
    if (++taps == 3) {
        sys_reboot(SYS_REBOOT_WARM);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(peripheral_reset, peripheral_reset_listener);
ZMK_SUBSCRIPTION(peripheral_reset, zmk_position_state_changed);
