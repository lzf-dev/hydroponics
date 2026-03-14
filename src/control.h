/**
 * control.h - Relay Control & Scheduling
 * Hydroponics Controller
 */

#ifndef CONTROL_H
#define CONTROL_H

#include "types.h"
#include <stdbool.h>

/**
 * Initialize relay pins as outputs
 */
void control_init(void);

/**
 * Update control logic based on current state
 * Call this in main loop after reading sensors
 * @param state pointer to system state
 */
void control_update(system_state_t *state);

/**
 * Set relay state directly
 * @param relay RELAY_LIGHT, RELAY_HEATER, RELAY_FAN, or RELAY_PUMP
 * @param on true to activate relay
 */
void relay_set(uint8_t relay, bool on);

/**
 * Get relay state
 * @param relay relay pin
 * @return true if relay is on
 */
bool relay_get(uint8_t relay);

/**
 * Check if current time is within light schedule
 * @param state pointer to system state
 * @return true if lights should be on
 */
bool is_light_time(const system_state_t *state);

/**
 * Temperature control (hysteresis-based)
 * @param state pointer to system state
 */
void control_temperature(system_state_t *state);

/**
 * Humidity control (hysteresis-based)
 * @param state pointer to system state
 */
void control_humidity(system_state_t *state);

/**
 * Light schedule control
 * @param state pointer to system state
 */
void control_lights(system_state_t *state);

#endif // CONTROL_H
