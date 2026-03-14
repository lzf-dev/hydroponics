# Pinout Documentation - Hydroponics Controller

## ATmega16 Pinout Overview

```
                    +----U----+
     (XCK/T0) PB0  1|        |40  PA0 (ADC0)
         (T1) PB1  2|        |39  PA1 (ADC1)
   (INT2/AIN0) PB2  3|        |38  PA2 (ADC2)
    (OC0/AIN1) PB3  4|        |37  PA3 (ADC3)
         (SS) PB4  5|        |36  PA4 (ADC4)
       (MOSI) PB5  6|        |35  PA5 (ADC5)
       (MISO) PB6  7|        |34  PA6 (ADC6)
        (SCK) PB7  8|        |33  PA7 (ADC7)
            RESET  9|        |32  AREF
              VCC 10|        |31  GND
              GND 11|        |30  AVCC
            XTAL2 12|        |29  PC7 (TOSC2)
            XTAL1 13|        |28  PC6 (TOSC1)
        (RXD) PD0 14|        |27  PC5 (TDI)
        (TXD) PD1 15|        |26  PC4 (TDO)
       (INT0) PD2 16|        |25  PC3 (TMS)
       (INT1) PD3 17|        |24  PC2 (TCK)
       (OC1B) PD4 18|        |23  PC1 (SDA) ◄── I2C
       (OC1A) PD5 19|        |22  PC0 (SCL) ◄── I2C
        (ICP) PD6 20|        |21  PD7 (OC2)
                    +---------+
```

---

## Pin Assignments

### I2C Bus (PORTC)

| Pin | Function | Device |
|-----|----------|--------|
| PC0 | SCL | I2C Clock (AHT20, DS1307, 24C64, LCD) |
| PC1 | SDA | I2C Data (AHT20, DS1307, 24C64, LCD) |

### Buttons (PORTB) - Active Low with Internal Pull-ups

| Pin | Function | Description |
|-----|----------|-------------|
| PB0 | BTN_UP | Navigate up / Increase value |
| PB1 | BTN_DOWN | Navigate down / Decrease value |
| PB2 | BTN_LEFT | Back / Decrease by 10 |
| PB3 | BTN_RIGHT | Forward / Increase by 10 |
| PB4 | BTN_OK | Select / Confirm |

### Relays (PORTD) - Active High

| Pin | Function | Description |
|-----|----------|-------------|
| PD4 | RELAY_LIGHT | Grow lights |
| PD5 | RELAY_HEATER | Heater element |
| PD6 | RELAY_FAN | Exhaust fan |
| PD7 | RELAY_PUMP | Water pump |

### Programming (ISP)

| Pin | Function |
|-----|----------|
| PB5 | MOSI |
| PB6 | MISO |
| PB7 | SCK |
| RESET | Reset |

### Crystal

| Pin | Function |
|-----|----------|
| XTAL1 | 16MHz Crystal |
| XTAL2 | 16MHz Crystal |

---

## I2C Device Addresses

| Device | Address | Description |
|--------|---------|-------------|
| AHT20 | 0x38 | Temperature & Humidity sensor |
| DS1307 | 0x68 | Real-Time Clock |
| 24C64 | 0x50 | 8KB EEPROM (A0=A1=A2=GND) |
| PCF8574 (LCD) | 0x27 | I2C LCD backpack (or 0x3F) |

---

## Wiring Diagram (ASCII)

```
                                    +5V
                                     │
    ┌────────────────────────────────┼────────────────────────┐
    │                                │                        │
    │  ┌─────────┐    ┌─────────┐   │   ┌─────────┐         │
    │  │  AHT20  │    │ DS1307  │   │   │  24C64  │         │
    │  │         │    │         │   │   │         │         │
    │  │ VCC─────┼────┼───VCC───┼───┼───┼──VCC    │         │
    │  │ GND─────┼────┼───GND───┼───┼───┼──GND    │         │
    │  │ SDA─────┼────┼───SDA───┼───┼───┼──SDA────┼─────┐   │
    │  │ SCL─────┼────┼───SCL───┼───┼───┼──SCL────┼───┐ │   │
    │  └─────────┘    │  VBAT───┼───┘   │  A0─GND │   │ │   │
    │                 │    │    │       │  A1─GND │   │ │   │
    │                 └────┼────┘       │  A2─GND │   │ │   │
    │                      │            └─────────┘   │ │   │
    │                    CR2032                       │ │   │
    │                    Battery                      │ │   │
    │                                                 │ │   │
    │  ┌──────────────────────────────────────────────┼─┼───┤
    │  │                 ATmega16                     │ │   │
    │  │                                              │ │   │
    │  │  PC0 (SCL) ──────────────────────────────────┘ │   │
    │  │  PC1 (SDA) ────────────────────────────────────┘   │
    │  │                                                    │
    │  │  PB0 ──────┬──[BTN_UP]────┬── GND                 │
    │  │  PB1 ──────┬──[BTN_DOWN]──┤                       │
    │  │  PB2 ──────┬──[BTN_LEFT]──┤                       │
    │  │  PB3 ──────┬──[BTN_RIGHT]─┤                       │
    │  │  PB4 ──────┬──[BTN_OK]────┘                       │
    │  │            │                                       │
    │  │            └── (Internal pull-ups enabled)        │
    │  │                                                    │
    │  │  PD4 ──────[R 1K]────┬──[RELAY 1]── Grow Lights   │
    │  │  PD5 ──────[R 1K]────┬──[RELAY 2]── Heater        │
    │  │  PD6 ──────[R 1K]────┬──[RELAY 3]── Fan           │
    │  │  PD7 ──────[R 1K]────┬──[RELAY 4]── Pump          │
    │  │                                                    │
    │  │  XTAL1 ────┬──[16MHz]──┬── XTAL2                  │
    │  │            │    ├──────┤                          │
    │  │          [22pF]      [22pF]                       │
    │  │            │           │                          │
    │  │           GND         GND                         │
    │  │                                                    │
    │  │  VCC ──────┬──[100nF]── GND  (Decoupling)        │
    │  │  AVCC ─────┬──[100nF]── GND                      │
    │  │  AREF ─────┬──[100nF]── GND                      │
    │  │                                                    │
    │  └────────────────────────────────────────────────────┘
    │
    │  ┌─────────────────────────────────────────────┐
    │  │           LCD 20x4 (I2C Backpack)           │
    │  │  ┌───────────────────────────────────────┐  │
    │  │  │                                       │  │
    │  │  │   == HYDROPONICS ==      12:30       │  │
    │  │  │   Temp: 25.3C   Hum: 62.5%          │  │
    │  │  │   Light:ON  H:OFF  F:OFF            │  │
    │  │  │   Set: 25.0C 60.0%                  │  │
    │  │  │                                       │  │
    │  │  └───────────────────────────────────────┘  │
    │  │                                             │
    │  │  VCC ───────────────────────────────────────┼── +5V
    │  │  GND ───────────────────────────────────────┼── GND
    │  │  SDA ───────────────────────────────────────┼── PC1
    │  │  SCL ───────────────────────────────────────┼── PC0
    │  └─────────────────────────────────────────────┘
    │
    └── GND
```

---

## Relay Module Wiring

```
         ATmega16                    4-Channel Relay Module
        ┌────────┐                  ┌─────────────────────┐
        │        │                  │  IN1  IN2  IN3  IN4 │
        │   PD4 ─┼──────────────────┼── ●                 │
        │   PD5 ─┼──────────────────┼────── ●             │
        │   PD6 ─┼──────────────────┼────────── ●         │
        │   PD7 ─┼──────────────────┼────────────── ●     │
        │        │                  │                     │
        │   VCC ─┼──────────────────┼── VCC               │
        │   GND ─┼──────────────────┼── GND               │
        └────────┘                  │                     │
                                    │  [K1] [K2] [K3] [K4]│
                                    │   │    │    │    │  │
                                    └───┼────┼────┼────┼──┘
                                        │    │    │    │
                                        │    │    │    └── Pump (NO/COM)
                                        │    │    └─────── Fan (NO/COM)
                                        │    └──────────── Heater (NO/COM)
                                        └───────────────── Light (NO/COM)
```

**Note:** If using active-low relay module, set `RELAY_ACTIVE_LOW 1` in `config.h`

---

## Button Wiring Detail

```
    +5V (internal pull-up)
     │
     ├──[Internal ~50K]── PB0 ──┬──[Button]── GND
     │                          │
     ├──[Internal ~50K]── PB1 ──┬──[Button]── GND
     │                          │
     ├──[Internal ~50K]── PB2 ──┬──[Button]── GND
     │                          │
     ├──[Internal ~50K]── PB3 ──┬──[Button]── GND
     │                          │
     └──[Internal ~50K]── PB4 ──┬──[Button]── GND


    Physical Layout (suggested):

         [UP]
    [LEFT] [OK] [RIGHT]
        [DOWN]
```

---

## I2C Bus Pull-ups

```
    +5V
     │
     ├──[4.7K]── SDA (PC1) ──────┬── AHT20
     │                           ├── DS1307
     ├──[4.7K]── SCL (PC0) ──────┼── 24C64
     │                           └── LCD
    GND
```

**Note:** Some I2C modules have built-in pull-ups. If using multiple modules with pull-ups, you may need to remove some to avoid too strong pull-up (< 1K total).

---

## ISP Programming Header

```
    ┌───────────────┐
    │ 1 MISO   VCC 2│
    │ 3 SCK  MOSI 4│
    │ 5 RST    GND 6│
    └───────────────┘

    Pin 1: PB6 (MISO)
    Pin 2: VCC (+5V)
    Pin 3: PB7 (SCK)
    Pin 4: PB5 (MOSI)
    Pin 5: RESET
    Pin 6: GND
```

---

## Power Supply

| Rail | Voltage | Notes |
|------|---------|-------|
| VCC | +5V | Main supply |
| AVCC | +5V | Connect to VCC via inductor or direct |
| AREF | +5V | External reference (or internal) |

**Recommended:** Use a 7805 regulator or USB power with 100µF capacitor on input and 10µF on output.

---

## Bill of Materials (BOM)

| Qty | Component | Value/Type | Notes |
|-----|-----------|------------|-------|
| 1 | ATmega16 | DIP-40 | Or ATmega16A |
| 1 | Crystal | 16MHz | HC49 |
| 2 | Capacitor | 22pF | Ceramic, for crystal |
| 3 | Capacitor | 100nF | Ceramic, decoupling |
| 1 | Capacitor | 10µF | Electrolytic |
| 2 | Resistor | 4.7K | I2C pull-ups |
| 1 | AHT20 | Module | Temp/humidity sensor |
| 1 | DS1307 | Module | RTC with battery |
| 1 | 24C64 | DIP-8 or Module | 8KB EEPROM |
| 1 | LCD 20x4 | HD44780 + I2C backpack | PCF8574 |
| 5 | Tactile Switch | 6mm | Buttons |
| 1 | Relay Module | 4-channel, 5V | With optocouplers |
| 1 | 40-pin DIP Socket | | For ATmega16 |
| 1 | 6-pin Header | 2x3 | ISP programming |
| 1 | CR2032 Holder | | For RTC backup |
| 1 | CR2032 Battery | | RTC backup |

---

## Fuse Settings

| Fuse | Value | Description |
|------|-------|-------------|
| LFUSE | 0xFF | External crystal, no clock div |
| HFUSE | 0xD9 | JTAG disabled, boot size 1024 |

**Program with:**
```bash
make fuses
```

---

_Last updated: 2026-03-03_
