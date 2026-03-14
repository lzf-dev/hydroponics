/**
 * ds1307.h - DS1307 RTC Driver
 * ATmega16 bare-metal
 */

#ifndef DS1307_H
#define DS1307_H

#include <stdint.h>
#include <stdbool.h>
#include "types.h"

// DS1307 Registers
#define DS1307_REG_SECONDS  0x00
#define DS1307_REG_MINUTES  0x01
#define DS1307_REG_HOURS    0x02
#define DS1307_REG_DAY      0x03
#define DS1307_REG_DATE     0x04
#define DS1307_REG_MONTH    0x05
#define DS1307_REG_YEAR     0x06
#define DS1307_REG_CONTROL  0x07
#define DS1307_REG_RAM      0x08    // 56 bytes RAM (0x08-0x3F)

/**
 * Initialize DS1307
 * Enables oscillator if stopped
 * @return true on success
 */
bool ds1307_init(void);

/**
 * Read current time
 * @param time pointer to time_t struct
 * @return true on success
 */
bool ds1307_read(time_t *time);

/**
 * Set time
 * @param time pointer to time_t struct
 * @return true on success
 */
bool ds1307_write(const time_t *time);

/**
 * Check if oscillator is running
 * @return true if running
 */
bool ds1307_is_running(void);

/**
 * Start oscillator
 */
void ds1307_start(void);

/**
 * Stop oscillator (battery backup continues)
 */
void ds1307_stop(void);

/**
 * Read byte from RAM
 * @param addr RAM address (0-55)
 * @return byte value
 */
uint8_t ds1307_ram_read(uint8_t addr);

/**
 * Write byte to RAM
 * @param addr RAM address (0-55)
 * @param data byte to write
 */
void ds1307_ram_write(uint8_t addr, uint8_t data);

#endif // DS1307_H
