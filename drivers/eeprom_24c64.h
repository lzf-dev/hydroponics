/**
 * eeprom_24c64.h - 24C64 EEPROM Driver (8KB)
 * ATmega16 bare-metal
 */

#ifndef EEPROM_24C64_H
#define EEPROM_24C64_H

#include <stdint.h>
#include <stdbool.h>

// 24C64 specs
#define EEPROM_SIZE         8192    // 8KB
#define EEPROM_PAGE_SIZE    32      // 32 bytes per page

/**
 * Read single byte from EEPROM
 * @param addr 16-bit address (0-8191)
 * @return byte value
 */
uint8_t eeprom_read_byte(uint16_t addr);

/**
 * Write single byte to EEPROM
 * Includes write cycle delay
 * @param addr 16-bit address
 * @param data byte to write
 * @return true on success
 */
bool eeprom_write_byte(uint16_t addr, uint8_t data);

/**
 * Read multiple bytes from EEPROM
 * @param addr start address
 * @param data buffer to read into
 * @param len number of bytes
 * @return true on success
 */
bool eeprom_read_bytes(uint16_t addr, uint8_t *data, uint16_t len);

/**
 * Write multiple bytes to EEPROM (page-aware)
 * Handles page boundaries automatically
 * @param addr start address
 * @param data buffer to write
 * @param len number of bytes
 * @return true on success
 */
bool eeprom_write_bytes(uint16_t addr, const uint8_t *data, uint16_t len);

/**
 * Write page (up to 32 bytes, must not cross page boundary)
 * @param addr page-aligned address
 * @param data buffer to write
 * @param len number of bytes (max 32)
 * @return true on success
 */
bool eeprom_write_page(uint16_t addr, const uint8_t *data, uint8_t len);

/**
 * Poll for write completion
 * EEPROM doesn't ACK during write cycle
 * @return true when ready
 */
bool eeprom_wait_ready(void);

#endif // EEPROM_24C64_H
