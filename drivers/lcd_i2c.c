/**
 * lcd_i2c.c - HD44780 LCD via PCF8574 I2C Expander
 * ATmega16 bare-metal
 */

#include "lcd_i2c.h"
#include "i2c.h"
#include "config.h"
#include <util/delay.h>
#include <avr/pgmspace.h>
#include <stdlib.h>

/*===========================================================================
 * INTERNAL STATE
 *===========================================================================*/

static uint8_t lcd_backlight_state = LCD_BL;
static uint8_t lcd_display_ctrl = LCD_DISPLAY_ON | LCD_CURSOR_OFF | LCD_BLINK_OFF;

// Row offsets for 20x4 LCD
static const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};

/*===========================================================================
 * LOW-LEVEL I2C
 *===========================================================================*/

static void lcd_write_byte(uint8_t data)
{
    i2c_write_bytes(LCD_ADDR, &data, 1);
}

static void lcd_pulse_enable(uint8_t data)
{
    lcd_write_byte(data | LCD_EN);
    _delay_us(1);
    lcd_write_byte(data & ~LCD_EN);
    _delay_us(50);
}

static void lcd_write_4bits(uint8_t data)
{
    lcd_write_byte(data | lcd_backlight_state);
    lcd_pulse_enable(data | lcd_backlight_state);
}

static void lcd_send(uint8_t data, uint8_t mode)
{
    uint8_t high = (data & 0xF0) | mode;
    uint8_t low = ((data << 4) & 0xF0) | mode;
    
    lcd_write_4bits(high);
    lcd_write_4bits(low);
}

static void lcd_command(uint8_t cmd)
{
    lcd_send(cmd, 0);
}

static void lcd_data(uint8_t data)
{
    lcd_send(data, LCD_RS);
}

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

void lcd_init(void)
{
    // Wait for LCD power-up (>40ms after Vcc rises to 2.7V)
    _delay_ms(50);
    
    // Set backlight on
    lcd_write_byte(lcd_backlight_state);
    _delay_ms(10);
    
    // Initialize in 4-bit mode (magic sequence from datasheet)
    lcd_write_4bits(0x30);
    _delay_ms(5);
    lcd_write_4bits(0x30);
    _delay_us(150);
    lcd_write_4bits(0x30);
    _delay_us(150);
    
    // Set 4-bit interface
    lcd_write_4bits(0x20);
    _delay_us(150);
    
    // Function set: 4-bit, 2 lines, 5x8 dots
    lcd_command(LCD_CMD_FUNCTION_SET | LCD_4BIT_MODE | LCD_2LINE | LCD_5x8_DOTS);
    
    // Display control: display on, cursor off, blink off
    lcd_command(LCD_CMD_DISPLAY_CTRL | lcd_display_ctrl);
    
    // Clear display
    lcd_clear();
    
    // Entry mode: increment cursor, no shift
    lcd_command(LCD_CMD_ENTRY_MODE | LCD_ENTRY_LEFT);
    
    _delay_ms(2);
}

/*===========================================================================
 * BASIC FUNCTIONS
 *===========================================================================*/

void lcd_clear(void)
{
    lcd_command(LCD_CMD_CLEAR);
    _delay_ms(2);
}

void lcd_home(void)
{
    lcd_command(LCD_CMD_HOME);
    _delay_ms(2);
}

void lcd_set_cursor(uint8_t col, uint8_t row)
{
    if (row >= LCD_ROWS) row = LCD_ROWS - 1;
    if (col >= LCD_COLS) col = LCD_COLS - 1;
    
    lcd_command(LCD_CMD_SET_DDRAM | (col + row_offsets[row]));
}

/*===========================================================================
 * PRINT FUNCTIONS
 *===========================================================================*/

void lcd_putc(char c)
{
    lcd_data((uint8_t)c);
}

void lcd_print(const char *str)
{
    while (*str) {
        lcd_putc(*str++);
    }
}

void lcd_print_P(const char *str)
{
    char c;
    while ((c = pgm_read_byte(str++))) {
        lcd_putc(c);
    }
}

void lcd_print_int(int16_t num)
{
    char buf[7];
    itoa(num, buf, 10);
    lcd_print(buf);
}

void lcd_print_fixed(int16_t num)
{
    // Print fixed-point: num/10 with 1 decimal place
    char buf[8];
    uint8_t negative = 0;
    
    if (num < 0) {
        negative = 1;
        num = -num;
    }
    
    int16_t whole = num / 10;
    int16_t frac = num % 10;
    
    if (negative) lcd_putc('-');
    itoa(whole, buf, 10);
    lcd_print(buf);
    lcd_putc('.');
    lcd_putc('0' + frac);
}

/*===========================================================================
 * DISPLAY CONTROL
 *===========================================================================*/

void lcd_backlight(uint8_t on)
{
    lcd_backlight_state = on ? LCD_BL : 0;
    lcd_write_byte(lcd_backlight_state);
}

void lcd_display(uint8_t on)
{
    if (on) {
        lcd_display_ctrl |= LCD_DISPLAY_ON;
    } else {
        lcd_display_ctrl &= ~LCD_DISPLAY_ON;
    }
    lcd_command(LCD_CMD_DISPLAY_CTRL | lcd_display_ctrl);
}

void lcd_cursor(uint8_t on)
{
    if (on) {
        lcd_display_ctrl |= LCD_CURSOR_ON;
    } else {
        lcd_display_ctrl &= ~LCD_CURSOR_ON;
    }
    lcd_command(LCD_CMD_DISPLAY_CTRL | lcd_display_ctrl);
}

void lcd_blink(uint8_t on)
{
    if (on) {
        lcd_display_ctrl |= LCD_BLINK_ON;
    } else {
        lcd_display_ctrl &= ~LCD_BLINK_ON;
    }
    lcd_command(LCD_CMD_DISPLAY_CTRL | lcd_display_ctrl);
}

/*===========================================================================
 * CUSTOM CHARACTERS
 *===========================================================================*/

void lcd_create_char(uint8_t location, const uint8_t *charmap)
{
    location &= 0x07;  // Max 8 custom chars (0-7)
    lcd_command(LCD_CMD_SET_CGRAM | (location << 3));
    
    for (uint8_t i = 0; i < 8; i++) {
        lcd_data(charmap[i]);
    }
    
    lcd_set_cursor(0, 0);  // Reset to DDRAM
}
