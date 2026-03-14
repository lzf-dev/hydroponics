/**
 * i2c.c - TWI (I2C) Master Driver
 * ATmega16 bare-metal
 */

#include "i2c.h"
#include "config.h"
#include <avr/io.h>
#include <util/twi.h>

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

void i2c_init(void)
{
    // Set SCL frequency
    // SCL freq = F_CPU / (16 + 2*TWBR * prescaler)
    // For 100kHz @ 16MHz: TWBR = 72, prescaler = 1
    TWSR = 0;                           // Prescaler = 1
    TWBR = ((F_CPU / I2C_FREQ) - 16) / 2;
    
    // Enable TWI
    TWCR = (1 << TWEN);
}

/*===========================================================================
 * LOW-LEVEL FUNCTIONS
 *===========================================================================*/

uint8_t i2c_start(void)
{
    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    
    // Wait for TWINT flag
    while (!(TWCR & (1 << TWINT)));
    
    // Check status
    uint8_t status = TW_STATUS;
    if (status != TW_START && status != TW_REP_START) {
        return I2C_ERROR_START;
    }
    
    return I2C_OK;
}

uint8_t i2c_restart(void)
{
    return i2c_start();
}

void i2c_stop(void)
{
    // Send STOP condition
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    
    // Wait for STOP to complete
    while (TWCR & (1 << TWSTO));
}

uint8_t i2c_address(uint8_t addr, bool read)
{
    // Load address + R/W bit
    TWDR = (addr << 1) | (read ? 1 : 0);
    
    // Start transmission
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for completion
    while (!(TWCR & (1 << TWINT)));
    
    // Check for ACK
    uint8_t status = TW_STATUS;
    if (read) {
        if (status != TW_MR_SLA_ACK) return I2C_ERROR_ADDR;
    } else {
        if (status != TW_MT_SLA_ACK) return I2C_ERROR_ADDR;
    }
    
    return I2C_OK;
}

uint8_t i2c_write(uint8_t data)
{
    // Load data
    TWDR = data;
    
    // Start transmission
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for completion
    while (!(TWCR & (1 << TWINT)));
    
    // Check for ACK
    if (TW_STATUS != TW_MT_DATA_ACK) {
        return I2C_ERROR_NACK;
    }
    
    return I2C_OK;
}

uint8_t i2c_read_ack(void)
{
    // Start reception with ACK
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    
    // Wait for completion
    while (!(TWCR & (1 << TWINT)));
    
    return TWDR;
}

uint8_t i2c_read_nack(void)
{
    // Start reception with NACK
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for completion
    while (!(TWCR & (1 << TWINT)));
    
    return TWDR;
}

/*===========================================================================
 * HIGH-LEVEL FUNCTIONS
 *===========================================================================*/

uint8_t i2c_write_bytes(uint8_t addr, const uint8_t *data, uint8_t len)
{
    uint8_t ret;
    
    ret = i2c_start();
    if (ret != I2C_OK) return ret;
    
    ret = i2c_address(addr, false);
    if (ret != I2C_OK) {
        i2c_stop();
        return ret;
    }
    
    for (uint8_t i = 0; i < len; i++) {
        ret = i2c_write(data[i]);
        if (ret != I2C_OK) {
            i2c_stop();
            return ret;
        }
    }
    
    i2c_stop();
    return I2C_OK;
}

uint8_t i2c_read_bytes(uint8_t addr, uint8_t *data, uint8_t len)
{
    uint8_t ret;
    
    ret = i2c_start();
    if (ret != I2C_OK) return ret;
    
    ret = i2c_address(addr, true);
    if (ret != I2C_OK) {
        i2c_stop();
        return ret;
    }
    
    for (uint8_t i = 0; i < len; i++) {
        if (i < len - 1) {
            data[i] = i2c_read_ack();
        } else {
            data[i] = i2c_read_nack();
        }
    }
    
    i2c_stop();
    return I2C_OK;
}

uint8_t i2c_write_read(uint8_t addr, uint8_t reg, uint8_t *data, uint8_t len)
{
    uint8_t ret;
    
    // Write register address
    ret = i2c_start();
    if (ret != I2C_OK) return ret;
    
    ret = i2c_address(addr, false);
    if (ret != I2C_OK) {
        i2c_stop();
        return ret;
    }
    
    ret = i2c_write(reg);
    if (ret != I2C_OK) {
        i2c_stop();
        return ret;
    }
    
    // Repeated start and read
    ret = i2c_restart();
    if (ret != I2C_OK) return ret;
    
    ret = i2c_address(addr, true);
    if (ret != I2C_OK) {
        i2c_stop();
        return ret;
    }
    
    for (uint8_t i = 0; i < len; i++) {
        if (i < len - 1) {
            data[i] = i2c_read_ack();
        } else {
            data[i] = i2c_read_nack();
        }
    }
    
    i2c_stop();
    return I2C_OK;
}
