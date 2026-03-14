/**
 * aht20.c - AHT20 Temperature & Humidity Sensor Driver
 * ATmega16 bare-metal
 */

#include "aht20.h"
#include "i2c.h"
#include "config.h"
#include <util/delay.h>

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

bool aht20_init(void)
{
    // Wait for sensor startup (max 40ms after power on)
    _delay_ms(40);
    
    // Check if calibration is needed
    uint8_t status;
    if (i2c_read_bytes(AHT20_ADDR, &status, 1) != I2C_OK) {
        return false;
    }
    
    // If not calibrated, send init command
    if (!(status & AHT20_STATUS_CAL)) {
        uint8_t init_cmd[] = {AHT20_CMD_INIT, 0x08, 0x00};
        if (i2c_write_bytes(AHT20_ADDR, init_cmd, 3) != I2C_OK) {
            return false;
        }
        _delay_ms(10);
    }
    
    return true;
}

/*===========================================================================
 * STATUS
 *===========================================================================*/

bool aht20_is_busy(void)
{
    uint8_t status;
    if (i2c_read_bytes(AHT20_ADDR, &status, 1) != I2C_OK) {
        return true;  // Assume busy on error
    }
    return (status & AHT20_STATUS_BUSY);
}

/*===========================================================================
 * MEASUREMENT
 *===========================================================================*/

bool aht20_trigger(void)
{
    uint8_t cmd[] = {AHT20_CMD_TRIGGER, 0x33, 0x00};
    return (i2c_write_bytes(AHT20_ADDR, cmd, 3) == I2C_OK);
}

bool aht20_read(sensor_data_t *data)
{
    uint8_t buf[7];
    
    // Read 7 bytes: status + 5 data bytes + CRC
    if (i2c_read_bytes(AHT20_ADDR, buf, 7) != I2C_OK) {
        return false;
    }
    
    // Check if still busy
    if (buf[0] & AHT20_STATUS_BUSY) {
        return false;
    }
    
    // Parse humidity (20-bit, bits 19:0)
    // buf[1] = H[19:12], buf[2] = H[11:4], buf[3] upper 4 bits = H[3:0]
    uint32_t humidity_raw = ((uint32_t)buf[1] << 12) |
                            ((uint32_t)buf[2] << 4) |
                            ((uint32_t)buf[3] >> 4);
    
    // Parse temperature (20-bit, bits 19:0)
    // buf[3] lower 4 bits = T[19:16], buf[4] = T[15:8], buf[5] = T[7:0]
    uint32_t temp_raw = (((uint32_t)buf[3] & 0x0F) << 16) |
                        ((uint32_t)buf[4] << 8) |
                        ((uint32_t)buf[5]);
    
    // Convert to real values (x10 for 0.1 resolution)
    // Humidity: (raw / 2^20) * 100 * 10
    // Temperature: ((raw / 2^20) * 200 - 50) * 10
    data->humidity = (int16_t)((humidity_raw * 1000UL) >> 20);
    data->temperature = (int16_t)(((temp_raw * 2000UL) >> 20) - 500);
    
    return true;
}

bool aht20_read_blocking(sensor_data_t *data)
{
    // Trigger measurement
    if (!aht20_trigger()) {
        return false;
    }
    
    // Wait for measurement (typical 80ms)
    _delay_ms(80);
    
    // Poll until not busy (max 100ms more)
    for (uint8_t i = 0; i < 10; i++) {
        if (!aht20_is_busy()) {
            break;
        }
        _delay_ms(10);
    }
    
    // Read data
    return aht20_read(data);
}

/*===========================================================================
 * RESET
 *===========================================================================*/

void aht20_reset(void)
{
    uint8_t cmd = AHT20_CMD_SOFTRESET;
    i2c_write_bytes(AHT20_ADDR, &cmd, 1);
    _delay_ms(20);
}
