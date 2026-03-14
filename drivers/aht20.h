/**
 * aht20.h - AHT20 Temperature & Humidity Sensor Driver
 * ATmega16 bare-metal
 */

#ifndef AHT20_H
#define AHT20_H

#include <stdint.h>
#include <stdbool.h>
#include "types.h"

// AHT20 Commands
#define AHT20_CMD_INIT          0xBE
#define AHT20_CMD_TRIGGER       0xAC
#define AHT20_CMD_SOFTRESET     0xBA

// Status bits
#define AHT20_STATUS_BUSY       0x80
#define AHT20_STATUS_CAL        0x08

/**
 * Initialize AHT20 sensor
 * @return true on success
 */
bool aht20_init(void);

/**
 * Check if sensor is busy
 * @return true if busy
 */
bool aht20_is_busy(void);

/**
 * Trigger measurement (non-blocking)
 * Call aht20_read() after ~80ms
 * @return true on success
 */
bool aht20_trigger(void);

/**
 * Read measurement data
 * Call after aht20_trigger() + 80ms delay
 * @param data pointer to sensor_data_t struct
 * @return true on success
 */
bool aht20_read(sensor_data_t *data);

/**
 * Read temperature and humidity (blocking)
 * Triggers measurement and waits for completion
 * @param data pointer to sensor_data_t struct
 * @return true on success
 */
bool aht20_read_blocking(sensor_data_t *data);

/**
 * Soft reset sensor
 */
void aht20_reset(void);

#endif // AHT20_H
