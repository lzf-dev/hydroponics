/**
 * lcd_i2c.h - HD44780 LCD via PCF8574 I2C Expander
 * ATmega16 bare-metal
 */

#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>

// PCF8574 pin mapping (directly on HD44780 LCD backpack)
// P0 = RS
// P1 = RW
// P2 = EN
// P3 = Backlight
// P4 = D4
// P5 = D5
// P6 = D6
// P7 = D7

#define LCD_RS      (1 << 0)
#define LCD_RW      (1 << 1)
#define LCD_EN      (1 << 2)
#define LCD_BL      (1 << 3)    // Backlight

// HD44780 Commands
#define LCD_CMD_CLEAR           0x01
#define LCD_CMD_HOME            0x02
#define LCD_CMD_ENTRY_MODE      0x04
#define LCD_CMD_DISPLAY_CTRL    0x08
#define LCD_CMD_SHIFT           0x10
#define LCD_CMD_FUNCTION_SET    0x20
#define LCD_CMD_SET_CGRAM       0x40
#define LCD_CMD_SET_DDRAM       0x80

// Entry mode flags
#define LCD_ENTRY_RIGHT         0x00
#define LCD_ENTRY_LEFT          0x02
#define LCD_ENTRY_SHIFT         0x01

// Display control flags
#define LCD_DISPLAY_ON          0x04
#define LCD_DISPLAY_OFF         0x00
#define LCD_CURSOR_ON           0x02
#define LCD_CURSOR_OFF          0x00
#define LCD_BLINK_ON            0x01
#define LCD_BLINK_OFF           0x00

// Function set flags
#define LCD_8BIT_MODE           0x10
#define LCD_4BIT_MODE           0x00
#define LCD_2LINE               0x08
#define LCD_1LINE               0x00
#define LCD_5x10_DOTS           0x04
#define LCD_5x8_DOTS            0x00

/**
 * Initialize LCD in 4-bit mode
 */
void lcd_init(void);

/**
 * Clear display
 */
void lcd_clear(void);

/**
 * Return cursor to home position
 */
void lcd_home(void);

/**
 * Set cursor position
 * @param col column (0-19 for 20x4)
 * @param row row (0-3 for 20x4)
 */
void lcd_set_cursor(uint8_t col, uint8_t row);

/**
 * Print string at current position
 * @param str null-terminated string
 */
void lcd_print(const char *str);

/**
 * Print string from PROGMEM
 * @param str PROGMEM string pointer
 */
void lcd_print_P(const char *str);

/**
 * Print single character
 * @param c character to print
 */
void lcd_putc(char c);

/**
 * Print integer
 * @param num integer value
 */
void lcd_print_int(int16_t num);

/**
 * Print fixed-point number (value / 10)
 * e.g., 235 prints as "23.5"
 * @param num value * 10
 */
void lcd_print_fixed(int16_t num);

/**
 * Control backlight
 * @param on true to turn on
 */
void lcd_backlight(uint8_t on);

/**
 * Control display on/off
 * @param on true to turn on
 */
void lcd_display(uint8_t on);

/**
 * Control cursor visibility
 * @param on true to show cursor
 */
void lcd_cursor(uint8_t on);

/**
 * Control cursor blink
 * @param on true to enable blink
 */
void lcd_blink(uint8_t on);

/**
 * Create custom character
 * @param location CGRAM location (0-7)
 * @param charmap 8-byte pattern
 */
void lcd_create_char(uint8_t location, const uint8_t *charmap);

#endif // LCD_I2C_H
