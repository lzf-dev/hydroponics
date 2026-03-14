# Hydroponics Control System

ATmega16 bare-metal hydroponics controller with I2C sensors.

## Hardware

| Component | Description | I2C Address |
|-----------|-------------|-------------|
| ATmega16 | MCU @ 16MHz | - |
| AHT20 | Temp/Humidity sensor | 0x38 |
| DS1307 | RTC | 0x68 |
| 24C64 | EEPROM (8KB) | 0x50 |
| HD44780 20x4 | LCD via PCF8574 | 0x27 |

## Features

- Temperature & humidity monitoring
- Scheduled light control (grow lights)
- Temperature control (heater/fan)
- Humidity control
- Data logging to EEPROM
- 5-button menu navigation
- 4 relay outputs

## Build

```bash
make clean
make
make flash
```

## Pinout

See `docs/pinout.md`

---

Author: Lipo
MCU: ATmega16 @ 16MHz
Toolchain: avr-gcc + make + avrdude
