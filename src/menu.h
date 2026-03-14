/**
 * menu.h - LCD Menu System
 * Hydroponics Controller
 */

#ifndef MENU_H
#define MENU_H

#include "types.h"

/**
 * Initialize menu system
 */
void menu_init(void);

/**
 * Update menu display and handle input
 * @param state pointer to system state
 * @param event button event (or BTN_NONE)
 */
void menu_update(system_state_t *state, button_event_t event);

/**
 * Force refresh of current menu display
 * @param state pointer to system state
 */
void menu_refresh(system_state_t *state);

/**
 * Get current menu state
 * @return current menu_state_t
 */
menu_state_t menu_get_state(void);

#endif // MENU_H
