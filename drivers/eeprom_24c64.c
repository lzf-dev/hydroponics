/**
 * eeprom_24c64.c - 24C64 EEPROM Driver (8KB)
 * ATmega16 bare-metal
 */

#include "eeprom_24c64.h"
#include "i2c.h"
#include "config.h"
#include <util/delay.h>

/*===========================================================================
 * WRITE CYCLE POLLING
 *===========================================================================*/

bool eeprom_wait_ready(void)
{
    // Poll with ACK polling (EEPROM NACKs during write cycle)
    for (uint8_t i = 0; i < 100; i++) {
        if (i2c_start() == I2C_OK) {
            if (i2c_address(EEPROM_ADDR, false) == I2C_OK) {
                i2c_stop();
                return true;
            }
        }
        i2c_stop();
        _delay_ms(1);
    }
    return false;
}

/*===========================================================================
 * SINGLE BYTE OPERATIONS
 *===========================================================================*/

uint8_t eeprom_read_byte(uint16_t addr)
{
    uint8_t data = 0;
    
    // Send address (16-bit)
    if (i2c_start() != I2C_OK) return 0;
    if (i2c_address(EEPROM_ADDR, false) != I2C_OK) {
        i2c_stop();
        return 0;
    }
    i2c_write((uint8_t)(addr >> 8));    // High byte
    i2c_write((uint8_t)(addr & 0xFF));  // Low byte
    
    // Read data
    i2c_restart();
    if (i2c_address(EEPROM_ADDR, true) != I2C_OK) {
        i2c_stop();
        return 0;
    }
    data = i2c_read_nack();
    i2c_stop();
    
    return data;
}

bool eeprom_write_byte(uint16_t addr, uint8_t data)
{
    // Wait for any previous write to complete
    if (!eeprom_wait_ready()) return false;
    
    // Write address and data
    if (i2c_start() != I2C_OK) return false;
    if (i2c_address(EEPROM_ADDR, false) != I2C_OK) {
        i2c_stop();
        return false;
    }
    i2c_write((uint8_t)(addr >> 8));
    i2c_write((uint8_t)(addr & 0xFF));
    i2c_write(data);
    i2c_stop();
    
    // Wait for write cycle (5ms typical, 10ms max)
    return eeprom_wait_ready();
}

/*===========================================================================
 * MULTI-BYTE OPERATIONS
 *===========================================================================*/

bool eeprom_read_bytes(uint16_t addr, uint8_t *data, uint16_t len)
{
    if (addr + len > EEPROM_SIZE) return false;
    
    // Send start address
    if (i2c_start() != I2C_OK) return false;
    if (i2c_address(EEPROM_ADDR, false) != I2C_OK) {
        i2c_stop();
        return false;
    }
    i2c_write((uint8_t)(addr >> 8));
    i2c_write((uint8_t)(addr & 0xFF));
    
    // Sequential read
    i2c_restart();
    if (i2c_address(EEPROM_ADDR, true) != I2C_OK) {
        i2c_stop();
        return false;
    }
    
    for (uint16_t i = 0; i < len; i++) {
        if (i < len - 1) {
            data[i] = i2c_read_ack();
        } else {
            data[i] = i2c_read_nack();
        }
    }
    i2c_stop();
    
    return true;
}

bool eeprom_write_page(uint16_t addr, const uint8_t *data, uint8_t len)
{
    if (len > EEPROM_PAGE_SIZE) return false;
    
    // Check page boundary
    uint8_t page_offset = addr % EEPROM_PAGE_SIZE;
    if (page_offset + len > EEPROM_PAGE_SIZE) return false;
    
    // Wait for ready
    if (!eeprom_wait_ready()) return false;
    
    // Write address and data
    if (i2c_start() != I2C_OK) return false;
    if (i2c_address(EEPROM_ADDR, false) != I2C_OK) {
        i2c_stop();
        return false;
    }
    i2c_write((uint8_t)(addr >> 8));
    i2c_write((uint8_t)(addr & 0xFF));
    
    for (uint8_t i = 0; i < len; i++) {
        if (i2c_write(data[i]) != I2C_OK) {
            i2c_stop();
            return false;
        }
    }
    i2c_stop();
    
    // Wait for write cycle
    return eeprom_wait_ready();
}

bool eeprom_write_bytes(uint16_t addr, const uint8_t *data, uint16_t len)
{
    if (addr + len > EEPROM_SIZE) return false;
    
    uint16_t written = 0;
    
    while (written < len) {
        // Calculate bytes to end of current page
        uint8_t page_offset = (addr + written) % EEPROM_PAGE_SIZE;
        uint8_t page_remaining = EEPROM_PAGE_SIZE - page_offset;
        uint8_t to_write = (len - written) < page_remaining ? 
                           (len - written) : page_remaining;
        
        if (!eeprom_write_page(addr + written, data + written, to_write)) {
            return false;
        }
        
        written += to_write;
    }
    
    return true;
}
