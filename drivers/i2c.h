/**
 * i2c.h - TWI (I2C) Master Driver
 * ATmega16 bare-metal
 */

#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stdbool.h>

// I2C clock frequency (100kHz standard, 400kHz fast mode)
#define I2C_FREQ    100000UL

// Status codes
#define I2C_OK              0
#define I2C_ERROR_START     1
#define I2C_ERROR_ADDR      2
#define I2C_ERROR_DATA      3
#define I2C_ERROR_NACK      4

/**
 * Initialize TWI peripheral
 */
void i2c_init(void);

/**
 * Send START condition
 * @return I2C_OK on success
 */
uint8_t i2c_start(void);

/**
 * Send repeated START condition
 * @return I2C_OK on success
 */
uint8_t i2c_restart(void);

/**
 * Send STOP condition
 */
void i2c_stop(void);

/**
 * Send slave address + R/W bit
 * @param addr 7-bit address
 * @param read true for read, false for write
 * @return I2C_OK on ACK received
 */
uint8_t i2c_address(uint8_t addr, bool read);

/**
 * Write single byte
 * @param data byte to send
 * @return I2C_OK on ACK received
 */
uint8_t i2c_write(uint8_t data);

/**
 * Read single byte with ACK (more bytes follow)
 * @return received byte
 */
uint8_t i2c_read_ack(void);

/**
 * Read single byte with NACK (last byte)
 * @return received byte
 */
uint8_t i2c_read_nack(void);

/*===========================================================================
 * HIGH-LEVEL FUNCTIONS
 *===========================================================================*/

/**
 * Write multiple bytes to device
 * @param addr 7-bit device address
 * @param data pointer to data buffer
 * @param len number of bytes
 * @return I2C_OK on success
 */
uint8_t i2c_write_bytes(uint8_t addr, const uint8_t *data, uint8_t len);

/**
 * Read multiple bytes from device
 * @param addr 7-bit device address
 * @param data pointer to receive buffer
 * @param len number of bytes to read
 * @return I2C_OK on success
 */
uint8_t i2c_read_bytes(uint8_t addr, uint8_t *data, uint8_t len);

/**
 * Write to register then read (common pattern)
 * @param addr 7-bit device address
 * @param reg register address
 * @param data pointer to receive buffer
 * @param len number of bytes to read
 * @return I2C_OK on success
 */
uint8_t i2c_write_read(uint8_t addr, uint8_t reg, uint8_t *data, uint8_t len);

#endif // I2C_H
