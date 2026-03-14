/**
 * main.c - Hydroponics Control System
 * ATmega16 @ 16MHz
 * 
 * Author: Lipo
 * 
 * Features:
 * - AHT20 temperature/humidity sensor
 * - DS1307 RTC for scheduling
 * - 24C64 EEPROM for data logging
 * - HD44780 20x4 LCD (I2C)
 * - 5-button menu navigation
 * - 4 relay outputs (light, heater, fan, pump)
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdbool.h>

#include "config.h"
#include "types.h"

// Drivers
#include "i2c.h"
#include "aht20.h"
#include "ds1307.h"
#include "eeprom_24c64.h"
#include "lcd_i2c.h"
#include "buttons.h"

// Application
#include "control.h"
#include "menu.h"

/*===========================================================================
 * GLOBAL STATE
 *===========================================================================*/

static system_state_t system_state;

// Timing counters (incremented by Timer ISR)
static volatile uint16_t tick_ms = 0;
static volatile uint8_t flag_10ms = 0;
static volatile uint8_t flag_100ms = 0;
static volatile uint8_t flag_1s = 0;

/*===========================================================================
 * TIMER SETUP (1ms tick)
 *===========================================================================*/

static void timer_init(void)
{
    // Timer0 - CTC mode, 1ms interrupt
    // 16MHz / 64 / 250 = 1000Hz = 1ms
    TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00);  // CTC, prescaler 64
    OCR0 = 249;  // 16MHz / 64 / 250 = 1kHz
    TIMSK |= (1 << OCIE0);  // Enable compare match interrupt
}

ISR(TIMER0_COMP_vect)
{
    static uint8_t cnt_10ms = 0;
    static uint8_t cnt_100ms = 0;
    static uint16_t cnt_1s = 0;
    
    tick_ms++;
    
    if (++cnt_10ms >= 10) {
        cnt_10ms = 0;
        flag_10ms = 1;
    }
    
    if (++cnt_100ms >= 100) {
        cnt_100ms = 0;
        flag_100ms = 1;
    }
    
    if (++cnt_1s >= 1000) {
        cnt_1s = 0;
        flag_1s = 1;
    }
}

/*===========================================================================
 * STATE INITIALIZATION
 *===========================================================================*/

static void state_init(void)
{
    // Default setpoints
    system_state.temp_setpoint = TEMP_SETPOINT;
    system_state.humidity_setpoint = HUMIDITY_SETPOINT;
    system_state.light_on_hour = LIGHT_ON_HOUR;
    system_state.light_on_min = LIGHT_ON_MIN;
    system_state.light_off_hour = LIGHT_OFF_HOUR;
    system_state.light_off_min = LIGHT_OFF_MIN;
    
    // Relay states
    system_state.light_on = false;
    system_state.heater_on = false;
    system_state.fan_on = false;
    system_state.pump_on = false;
}

/*===========================================================================
 * MAIN
 *===========================================================================*/

int main(void)
{
    // Initialize state
    state_init();
    
    // Initialize hardware
    i2c_init();
    lcd_init();
    buttons_init();
    control_init();
    timer_init();
    
    // Show startup message
    lcd_clear();
    lcd_set_cursor(2, 1);
    lcd_print("HYDROPONICS v1.0");
    lcd_set_cursor(5, 2);
    lcd_print("Starting...");
    
    _delay_ms(500);
    
    // Initialize sensors
    if (!aht20_init()) {
        lcd_set_cursor(0, 3);
        lcd_print("AHT20 ERROR!");
        _delay_ms(2000);
    }
    
    if (!ds1307_init()) {
        lcd_set_cursor(0, 3);
        lcd_print("RTC ERROR!");
        _delay_ms(2000);
    }
    
    // Initialize menu
    menu_init();
    
    // Enable global interrupts
    sei();
    
    // Main loop timing:
    // - 10ms: button update
    // - 100ms: sensor read, control update
    // - 1s: display refresh, time update
    
    uint8_t display_update_counter = 0;
    
    while (1) {
        // 10ms tasks: Button handling
        if (flag_10ms) {
            flag_10ms = 0;
            buttons_update();
            
            // Check for button events
            button_event_t event = buttons_get_event();
            if (event != BTN_NONE) {
                menu_update(&system_state, event);
            }
        }
        
        // 100ms tasks: Sensor reading
        if (flag_100ms) {
            flag_100ms = 0;
            
            // Read temperature and humidity (non-blocking approach)
            // For simplicity, using blocking read every 100ms
            // In production, use trigger/read pattern
            aht20_read_blocking(&system_state.sensors);
            
            // Update control logic
            control_update(&system_state);
        }
        
        // 1s tasks: Display and time
        if (flag_1s) {
            flag_1s = 0;
            
            // Read RTC
            ds1307_read(&system_state.time);
            
            // Refresh main display every second (if on main screen)
            if (menu_get_state() == MENU_MAIN) {
                display_update_counter++;
                if (display_update_counter >= 2) {  // Every 2 seconds
                    display_update_counter = 0;
                    menu_refresh(&system_state);
                }
            }
        }
    }
    
    return 0;
}
