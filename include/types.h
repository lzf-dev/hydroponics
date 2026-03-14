/**
 * types.h - Data structures and enums
 * Hydroponics Controller - ATmega16
 */

#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

/*===========================================================================
 * TIME STRUCTURE (DS1307)
 *===========================================================================*/
typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;        // Day of week (1-7)
    uint8_t date;       // Day of month (1-31)
    uint8_t month;
    uint8_t year;       // 0-99 (2000-2099)
} time_t;

/*===========================================================================
 * SENSOR DATA
 *===========================================================================*/
typedef struct {
    int16_t temperature;    // °C x 10 (e.g., 235 = 23.5°C)
    int16_t humidity;       // % x 10 (e.g., 655 = 65.5%)
} sensor_data_t;

/*===========================================================================
 * SYSTEM STATE
 *===========================================================================*/
typedef struct {
    sensor_data_t sensors;
    time_t time;
    
    // Relay states
    bool light_on;
    bool heater_on;
    bool fan_on;
    bool pump_on;
    
    // Settings
    int16_t temp_setpoint;
    int16_t humidity_setpoint;
    uint8_t light_on_hour;
    uint8_t light_on_min;
    uint8_t light_off_hour;
    uint8_t light_off_min;
} system_state_t;

/*===========================================================================
 * LOG ENTRY (for EEPROM storage)
 *===========================================================================*/
typedef struct {
    uint8_t hour;
    uint8_t minute;
    uint8_t day;
    uint8_t month;
    int16_t temperature;
    int16_t humidity;
    uint8_t relay_state;    // Bit flags for relay states
} __attribute__((packed)) log_entry_t;  // 9 bytes per entry

/*===========================================================================
 * MENU SYSTEM
 *===========================================================================*/
typedef enum {
    MENU_MAIN,
    MENU_SETTINGS,
    MENU_SET_TEMP,
    MENU_SET_HUMIDITY,
    MENU_SET_LIGHT_ON,
    MENU_SET_LIGHT_OFF,
    MENU_SET_TIME,
    MENU_VIEW_LOGS,
    MENU_MANUAL_CONTROL
} menu_state_t;

/*===========================================================================
 * BUTTON EVENTS
 *===========================================================================*/
typedef enum {
    BTN_NONE = 0,
    BTN_PRESS_UP,
    BTN_PRESS_DOWN,
    BTN_PRESS_LEFT,
    BTN_PRESS_RIGHT,
    BTN_PRESS_OK
} button_event_t;

#endif // TYPES_H
