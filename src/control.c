/**
 * control.c - Relay Control & Scheduling
 * Hydroponics Controller
 */

#include "control.h"
#include "config.h"
#include <avr/io.h>

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

void control_init(void)
{
    // Set relay pins as outputs
    RELAY_DDR |= (1 << RELAY_LIGHT) | (1 << RELAY_HEATER) | 
                 (1 << RELAY_FAN) | (1 << RELAY_PUMP);
    
    // All relays off initially
    #if RELAY_ACTIVE_LOW
        RELAY_PORT |= (1 << RELAY_LIGHT) | (1 << RELAY_HEATER) | 
                      (1 << RELAY_FAN) | (1 << RELAY_PUMP);
    #else
        RELAY_PORT &= ~((1 << RELAY_LIGHT) | (1 << RELAY_HEATER) | 
                        (1 << RELAY_FAN) | (1 << RELAY_PUMP));
    #endif
}

/*===========================================================================
 * RELAY CONTROL
 *===========================================================================*/

void relay_set(uint8_t relay, bool on)
{
    #if RELAY_ACTIVE_LOW
        if (on) {
            RELAY_PORT &= ~(1 << relay);
        } else {
            RELAY_PORT |= (1 << relay);
        }
    #else
        if (on) {
            RELAY_PORT |= (1 << relay);
        } else {
            RELAY_PORT &= ~(1 << relay);
        }
    #endif
}

bool relay_get(uint8_t relay)
{
    #if RELAY_ACTIVE_LOW
        return !(RELAY_PORT & (1 << relay));
    #else
        return (RELAY_PORT & (1 << relay));
    #endif
}

/*===========================================================================
 * LIGHT SCHEDULE
 *===========================================================================*/

bool is_light_time(const system_state_t *state)
{
    uint16_t current_min = state->time.hours * 60 + state->time.minutes;
    uint16_t on_min = state->light_on_hour * 60 + state->light_on_min;
    uint16_t off_min = state->light_off_hour * 60 + state->light_off_min;
    
    if (on_min <= off_min) {
        // Normal schedule (e.g., 6:00 to 22:00)
        return (current_min >= on_min && current_min < off_min);
    } else {
        // Overnight schedule (e.g., 22:00 to 6:00)
        return (current_min >= on_min || current_min < off_min);
    }
}

void control_lights(system_state_t *state)
{
    bool should_be_on = is_light_time(state);
    
    if (should_be_on != state->light_on) {
        relay_set(RELAY_LIGHT, should_be_on);
        state->light_on = should_be_on;
    }
}

/*===========================================================================
 * TEMPERATURE CONTROL (Hysteresis)
 *===========================================================================*/

void control_temperature(system_state_t *state)
{
    int16_t temp = state->sensors.temperature;
    int16_t setpoint = state->temp_setpoint;
    int16_t hysteresis = TEMP_HYSTERESIS;
    
    // Heater control: turn on if below (setpoint - hysteresis)
    //                 turn off if above setpoint
    if (temp < (setpoint - hysteresis)) {
        if (!state->heater_on) {
            relay_set(RELAY_HEATER, true);
            state->heater_on = true;
        }
    } else if (temp > setpoint) {
        if (state->heater_on) {
            relay_set(RELAY_HEATER, false);
            state->heater_on = false;
        }
    }
    
    // Fan control: turn on if above (setpoint + hysteresis)
    //              turn off if below setpoint
    if (temp > (setpoint + hysteresis)) {
        if (!state->fan_on) {
            relay_set(RELAY_FAN, true);
            state->fan_on = true;
        }
    } else if (temp < setpoint) {
        if (state->fan_on) {
            relay_set(RELAY_FAN, false);
            state->fan_on = false;
        }
    }
}

/*===========================================================================
 * HUMIDITY CONTROL (Hysteresis)
 *===========================================================================*/

void control_humidity(system_state_t *state)
{
    int16_t humidity = state->sensors.humidity;
    int16_t setpoint = state->humidity_setpoint;
    int16_t hysteresis = HUMIDITY_HYSTERESIS;
    
    // For humidity, we use the fan to reduce and assume
    // the growing environment naturally increases humidity
    // Adjust logic based on your setup
    
    // Fan on if humidity too high
    if (humidity > (setpoint + hysteresis)) {
        if (!state->fan_on) {
            relay_set(RELAY_FAN, true);
            state->fan_on = true;
        }
    } else if (humidity < setpoint) {
        // Don't turn off fan here if temperature control needs it
        // This is simplified - you may want more sophisticated logic
    }
}

/*===========================================================================
 * MAIN CONTROL UPDATE
 *===========================================================================*/

void control_update(system_state_t *state)
{
    // Light schedule
    control_lights(state);
    
    // Temperature control (heater + fan)
    control_temperature(state);
    
    // Humidity control (fan)
    // Note: may conflict with temperature control
    // Implement priority logic as needed
    // control_humidity(state);
}
