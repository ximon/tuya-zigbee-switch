#ifndef _NETWORK_INDICATOR_H_
#define _NETWORK_INDICATOR_H_

#include "led.h"
#include <stdbool.h>

// Number of blink pairs when not-connected in battery mode.
// Keeps the MCU asleep between join attempts instead of waking every 500 ms.
#define NETWORK_INDICATOR_BATTERY_NOT_CONNECTED_BLINKS    5

typedef struct {
    led_t *leds[4];
    bool   has_dedicated_led;
    bool   manual_state_when_connected;
    bool   battery_mode; // if true, limit not-connected blinks instead of blinking forever
} network_indicator_t;

void network_indicator_connected(network_indicator_t *indicator);

void network_indicator_from_manual_state(network_indicator_t *indicator);

void network_indicator_commission_success(network_indicator_t *indicator);

void network_indicator_not_connected(network_indicator_t *indicator);

#endif
