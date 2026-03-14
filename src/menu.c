/**
 * menu.c - LCD Menu System
 * Hydroponics Controller
 */

#include "menu.h"
#include "lcd_i2c.h"
#include "config.h"
#include <avr/pgmspace.h>
#include <stdio.h>

/*===========================================================================
 * INTERNAL STATE
 *===========================================================================*/

static menu_state_t current_menu = MENU_MAIN;
static uint8_t menu_selection = 0;
static uint8_t edit_position = 0;
static uint8_t refresh_needed = 1;

// Menu strings in PROGMEM to save RAM
const char str_title[] PROGMEM = "== HYDROPONICS ==";
const char str_temp[] PROGMEM = "Temp:";
const char str_humidity[] PROGMEM = "Hum:";
const char str_light[] PROGMEM = "Light:";
const char str_on[] PROGMEM = "ON ";
const char str_off[] PROGMEM = "OFF";
const char str_settings[] PROGMEM = "> Settings";
const char str_set_temp[] PROGMEM = "Set Temperature";
const char str_set_hum[] PROGMEM = "Set Humidity";
const char str_set_light[] PROGMEM = "Set Light Sched";
const char str_set_time[] PROGMEM = "Set Time";
const char str_back[] PROGMEM = "< Back";

/*===========================================================================
 * DISPLAY HELPERS
 *===========================================================================*/

static void print_time(const time_t *t)
{
    char buf[6];
    sprintf(buf, "%02d:%02d", t->hours, t->minutes);
    lcd_print(buf);
}

static void print_relay_status(const char *label, uint8_t on)
{
    lcd_print_P(label);
    lcd_print_P(on ? str_on : str_off);
}

/*===========================================================================
 * MAIN SCREEN
 *===========================================================================*/

static void display_main(system_state_t *state)
{
    lcd_clear();
    
    // Row 0: Title + Time
    lcd_set_cursor(0, 0);
    print_time(&state->time);
    lcd_set_cursor(7, 0);
    lcd_print_P(str_title);
    
    // Row 1: Temperature
    lcd_set_cursor(0, 1);
    lcd_print_P(str_temp);
    lcd_print_fixed(state->sensors.temperature);
    lcd_print("C ");
    
    // Humidity on same line
    lcd_print_P(str_humidity);
    lcd_print_fixed(state->sensors.humidity);
    lcd_putc('%');
    
    // Row 2: Relay status
    lcd_set_cursor(0, 2);
    print_relay_status(str_light, state->light_on);
    lcd_print(" H:");
    lcd_print(state->heater_on ? "ON " : "OFF");
    lcd_print(" F:");
    lcd_print(state->fan_on ? "ON" : "OFF");
    
    // Row 3: Setpoints
    lcd_set_cursor(0, 3);
    lcd_print("Set:");
    lcd_print_fixed(state->temp_setpoint);
    lcd_print("C ");
    lcd_print_fixed(state->humidity_setpoint);
    lcd_putc('%');
}

/*===========================================================================
 * SETTINGS MENU
 *===========================================================================*/

static void display_settings(void)
{
    lcd_clear();
    
    lcd_set_cursor(0, 0);
    lcd_print("=== SETTINGS ===");
    
    lcd_set_cursor(0, 1);
    lcd_print(menu_selection == 0 ? ">" : " ");
    lcd_print_P(str_set_temp);
    
    lcd_set_cursor(0, 2);
    lcd_print(menu_selection == 1 ? ">" : " ");
    lcd_print_P(str_set_hum);
    
    lcd_set_cursor(0, 3);
    lcd_print(menu_selection == 2 ? ">" : " ");
    lcd_print_P(str_back);
}

/*===========================================================================
 * VALUE EDIT SCREENS
 *===========================================================================*/

static void display_set_temp(system_state_t *state)
{
    lcd_clear();
    
    lcd_set_cursor(0, 0);
    lcd_print_P(str_set_temp);
    
    lcd_set_cursor(0, 2);
    lcd_print("  ");
    lcd_print_fixed(state->temp_setpoint);
    lcd_print(" C");
    
    lcd_set_cursor(0, 3);
    lcd_print("UP/DN:+-1 L/R:+-10");
}

static void display_set_humidity(system_state_t *state)
{
    lcd_clear();
    
    lcd_set_cursor(0, 0);
    lcd_print_P(str_set_hum);
    
    lcd_set_cursor(0, 2);
    lcd_print("  ");
    lcd_print_fixed(state->humidity_setpoint);
    lcd_print(" %");
    
    lcd_set_cursor(0, 3);
    lcd_print("UP/DN:+-1 L/R:+-10");
}

/*===========================================================================
 * INPUT HANDLING
 *===========================================================================*/

static void handle_main_input(system_state_t *state, button_event_t event)
{
    (void)state;
    
    if (event == BTN_PRESS_OK) {
        current_menu = MENU_SETTINGS;
        menu_selection = 0;
        refresh_needed = 1;
    }
}

static void handle_settings_input(button_event_t event)
{
    switch (event) {
        case BTN_PRESS_UP:
            if (menu_selection > 0) menu_selection--;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_DOWN:
            if (menu_selection < 2) menu_selection++;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_OK:
            if (menu_selection == 0) {
                current_menu = MENU_SET_TEMP;
            } else if (menu_selection == 1) {
                current_menu = MENU_SET_HUMIDITY;
            } else {
                current_menu = MENU_MAIN;
            }
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_LEFT:
            current_menu = MENU_MAIN;
            refresh_needed = 1;
            break;
            
        default:
            break;
    }
}

static void handle_set_temp_input(system_state_t *state, button_event_t event)
{
    switch (event) {
        case BTN_PRESS_UP:
            state->temp_setpoint += 10;  // +1.0°C
            if (state->temp_setpoint > 400) state->temp_setpoint = 400;  // Max 40°C
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_DOWN:
            state->temp_setpoint -= 10;  // -1.0°C
            if (state->temp_setpoint < 100) state->temp_setpoint = 100;  // Min 10°C
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_RIGHT:
            state->temp_setpoint += 100;  // +10°C
            if (state->temp_setpoint > 400) state->temp_setpoint = 400;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_LEFT:
            state->temp_setpoint -= 100;  // -10°C
            if (state->temp_setpoint < 100) state->temp_setpoint = 100;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_OK:
            current_menu = MENU_SETTINGS;
            refresh_needed = 1;
            break;
            
        default:
            break;
    }
}

static void handle_set_humidity_input(system_state_t *state, button_event_t event)
{
    switch (event) {
        case BTN_PRESS_UP:
            state->humidity_setpoint += 10;  // +1%
            if (state->humidity_setpoint > 900) state->humidity_setpoint = 900;  // Max 90%
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_DOWN:
            state->humidity_setpoint -= 10;  // -1%
            if (state->humidity_setpoint < 200) state->humidity_setpoint = 200;  // Min 20%
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_RIGHT:
            state->humidity_setpoint += 100;  // +10%
            if (state->humidity_setpoint > 900) state->humidity_setpoint = 900;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_LEFT:
            state->humidity_setpoint -= 100;  // -10%
            if (state->humidity_setpoint < 200) state->humidity_setpoint = 200;
            refresh_needed = 1;
            break;
            
        case BTN_PRESS_OK:
            current_menu = MENU_SETTINGS;
            refresh_needed = 1;
            break;
            
        default:
            break;
    }
}

/*===========================================================================
 * PUBLIC FUNCTIONS
 *===========================================================================*/

void menu_init(void)
{
    current_menu = MENU_MAIN;
    menu_selection = 0;
    refresh_needed = 1;
}

void menu_update(system_state_t *state, button_event_t event)
{
    // Handle input based on current menu
    switch (current_menu) {
        case MENU_MAIN:
            handle_main_input(state, event);
            break;
        case MENU_SETTINGS:
            handle_settings_input(event);
            break;
        case MENU_SET_TEMP:
            handle_set_temp_input(state, event);
            break;
        case MENU_SET_HUMIDITY:
            handle_set_humidity_input(state, event);
            break;
        default:
            break;
    }
    
    // Refresh display if needed
    if (refresh_needed) {
        switch (current_menu) {
            case MENU_MAIN:
                display_main(state);
                break;
            case MENU_SETTINGS:
                display_settings();
                break;
            case MENU_SET_TEMP:
                display_set_temp(state);
                break;
            case MENU_SET_HUMIDITY:
                display_set_humidity(state);
                break;
            default:
                break;
        }
        refresh_needed = 0;
    }
}

void menu_refresh(system_state_t *state)
{
    refresh_needed = 1;
    menu_update(state, BTN_NONE);
}

menu_state_t menu_get_state(void)
{
    return current_menu;
}
