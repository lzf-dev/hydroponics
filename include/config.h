/**
 * config.h - Hardware configuration
 * Hydroponics Controller - ATmega16
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>

/*===========================================================================
 * CLOCK
 *===========================================================================*/
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

/*===========================================================================
 * I2C ADDRESSES
 *===========================================================================*/
#define AHT20_ADDR      0x38
#define DS1307_ADDR     0x68
#define EEPROM_ADDR     0x50    // 24C64 (A0-A2 = GND)
#define LCD_ADDR        0x27    // PCF8574 (change to 0x3F if needed)

/*===========================================================================
 * I2C PINS (ATmega16 TWI)
 *===========================================================================*/
#define I2C_PORT        PORTC
#define I2C_DDR         DDRC
#define I2C_SDA         PC1
#define I2C_SCL         PC0

/*===========================================================================
 * LCD ACCENT ACCENT CONFIG (20x4)
 *===========================================================================*/
#define LCD_ROWS        4
#define LCD_COLS        20

/*===========================================================================
 * BUTTONS (directly on PORT, directly active-low with internal pull-up)
 *===========================================================================*/
#define BTN_PORT        PORTB
#define BTN_DDR         DDRB
#define BTN_PIN         PINB

#define BTN_UP          PB0
#define BTN_DOWN        PB1
#define BTN_LEFT        PB2
#define BTN_RIGHT       PB3
#define BTN_OK          PB4

#define BTN_DEBOUNCE_MS 50

/*===========================================================================
 * RELAYS (active-high or active-low, adjust logic in control.c)
 *===========================================================================*/
#define RELAY_PORT      PORTD
#define RELAY_DDR       DDRD

#define RELAY_LIGHT     PD4     // Grow lights
#define RELAY_HEATER    PD5     // Heater
#define RELAY_FAN       PD6     // Fan / exhaust
#define RELAY_PUMP      PD7     // Water pump

#define RELAY_ACTIVE_LOW 0      // Set to 1 if relays are active-low

/*===========================================================================
 * CONTROL PARAMETERS
 *===========================================================================*/
// Temperature thresholds (°C x 10 for 0.1° resolution)
#define TEMP_SETPOINT       250     // 25.0°C
#define TEMP_HYSTERESIS     10      // 1.0°C

// Humidity thresholds (% x 10)
#define HUMIDITY_SETPOINT   600     // 60.0%
#define HUMIDITY_HYSTERESIS 50      // 5.0%

// Light schedule (24h format)
#define LIGHT_ON_HOUR       6
#define LIGHT_ON_MIN        0
#define LIGHT_OFF_HOUR      22
#define LIGHT_OFF_MIN       0

/*===========================================================================
 * DATA LOGGING
 *===========================================================================*/
#define LOG_INTERVAL_MIN    15      // Log every 15 minutes
#define EEPROM_LOG_START    0x0000  // Start address for logs
#define EEPROM_LOG_SIZE     8192    // 24C64 = 8KB

#endif // CONFIG_H
