/**
 * buttons.h - Debounced Button Input Driver
 * ATmega16 bare-metal
 */

#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include "types.h"

/**
 * Initialize button pins (input with pull-ups)
 */
void buttons_init(void);

/**
 * Read button state with debouncing
 * Call this regularly (e.g., every 10ms from main loop or timer ISR)
 */
void buttons_update(void);

/**
 * Get button event (press detected)
 * Returns BTN_NONE if no new press
 * Each press is returned only once
 * @return button_event_t
 */
button_event_t buttons_get_event(void);

/**
 * Check if specific button is currently pressed
 * @param btn button bit (BTN_UP, BTN_DOWN, etc.)
 * @return 1 if pressed, 0 if not
 */
uint8_t button_is_pressed(uint8_t btn);

/**
 * Clear all pending button events
 */
void buttons_clear(void);

#endif // BUTTONS_H
