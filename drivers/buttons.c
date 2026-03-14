/**
 * buttons.c - Debounced Button Input Driver
 * ATmega16 bare-metal
 * 
 * Buttons are active-low with internal pull-ups
 */

#include "buttons.h"
#include "config.h"
#include <avr/io.h>

/*===========================================================================
 * INTERNAL STATE
 *===========================================================================*/

static uint8_t btn_state = 0xFF;        // Current debounced state (inverted)
static uint8_t btn_previous = 0xFF;     // Previous state for edge detection
static uint8_t btn_counter[5] = {0};    // Debounce counters
static button_event_t pending_event = BTN_NONE;

#define DEBOUNCE_COUNT  (BTN_DEBOUNCE_MS / 10)  // Assuming 10ms update rate

// Button bit positions
static const uint8_t btn_bits[5] = {
    BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_OK
};

// Corresponding events
static const button_event_t btn_events[5] = {
    BTN_PRESS_UP, BTN_PRESS_DOWN, BTN_PRESS_LEFT, BTN_PRESS_RIGHT, BTN_PRESS_OK
};

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

void buttons_init(void)
{
    // Set button pins as inputs
    BTN_DDR &= ~((1 << BTN_UP) | (1 << BTN_DOWN) | (1 << BTN_LEFT) | 
                 (1 << BTN_RIGHT) | (1 << BTN_OK));
    
    // Enable internal pull-ups
    BTN_PORT |= (1 << BTN_UP) | (1 << BTN_DOWN) | (1 << BTN_LEFT) | 
                (1 << BTN_RIGHT) | (1 << BTN_OK);
}

/*===========================================================================
 * UPDATE (call every ~10ms)
 *===========================================================================*/

void buttons_update(void)
{
    uint8_t current = BTN_PIN;
    
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t bit = btn_bits[i];
        uint8_t pressed = !(current & (1 << bit));  // Active low
        uint8_t was_pressed = !(btn_state & (1 << bit));
        
        if (pressed != was_pressed) {
            // State changed, increment counter
            btn_counter[i]++;
            
            if (btn_counter[i] >= DEBOUNCE_COUNT) {
                // Debounced - update state
                if (pressed) {
                    btn_state &= ~(1 << bit);
                } else {
                    btn_state |= (1 << bit);
                }
                btn_counter[i] = 0;
            }
        } else {
            // State stable, reset counter
            btn_counter[i] = 0;
        }
    }
    
    // Detect press events (falling edge on active-low = button just pressed)
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t bit = btn_bits[i];
        uint8_t is_pressed = !(btn_state & (1 << bit));
        uint8_t was_pressed = !(btn_previous & (1 << bit));
        
        if (is_pressed && !was_pressed) {
            // New press detected
            pending_event = btn_events[i];
            break;  // Only one event per update
        }
    }
    
    btn_previous = btn_state;
}

/*===========================================================================
 * EVENT HANDLING
 *===========================================================================*/

button_event_t buttons_get_event(void)
{
    button_event_t event = pending_event;
    pending_event = BTN_NONE;
    return event;
}

uint8_t button_is_pressed(uint8_t btn)
{
    return !(btn_state & (1 << btn));
}

void buttons_clear(void)
{
    pending_event = BTN_NONE;
}
