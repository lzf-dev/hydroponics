/**
 * ds1307.c - DS1307 RTC Driver
 * ATmega16 bare-metal
 */

#include "ds1307.h"
#include "i2c.h"
#include "config.h"

/*===========================================================================
 * HELPERS
 *===========================================================================*/

static uint8_t bcd_to_dec(uint8_t bcd)
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

static uint8_t dec_to_bcd(uint8_t dec)
{
    return ((dec / 10) << 4) | (dec % 10);
}

/*===========================================================================
 * INITIALIZATION
 *===========================================================================*/

bool ds1307_init(void)
{
    // Check if oscillator is running
    if (!ds1307_is_running()) {
        ds1307_start();
    }
    return true;
}

/*===========================================================================
 * TIME READ/WRITE
 *===========================================================================*/

bool ds1307_read(time_t *time)
{
    uint8_t buf[7];
    
    if (i2c_write_read(DS1307_ADDR, DS1307_REG_SECONDS, buf, 7) != I2C_OK) {
        return false;
    }
    
    time->seconds = bcd_to_dec(buf[0] & 0x7F);  // Mask CH bit
    time->minutes = bcd_to_dec(buf[1]);
    time->hours   = bcd_to_dec(buf[2] & 0x3F);  // 24-hour mode
    time->day     = bcd_to_dec(buf[3]);
    time->date    = bcd_to_dec(buf[4]);
    time->month   = bcd_to_dec(buf[5]);
    time->year    = bcd_to_dec(buf[6]);
    
    return true;
}

bool ds1307_write(const time_t *time)
{
    uint8_t buf[8];
    
    buf[0] = DS1307_REG_SECONDS;
    buf[1] = dec_to_bcd(time->seconds) & 0x7F;  // Clear CH bit (start osc)
    buf[2] = dec_to_bcd(time->minutes);
    buf[3] = dec_to_bcd(time->hours) & 0x3F;    // 24-hour mode
    buf[4] = dec_to_bcd(time->day);
    buf[5] = dec_to_bcd(time->date);
    buf[6] = dec_to_bcd(time->month);
    buf[7] = dec_to_bcd(time->year);
    
    return (i2c_write_bytes(DS1307_ADDR, buf, 8) == I2C_OK);
}

/*===========================================================================
 * OSCILLATOR CONTROL
 *===========================================================================*/

bool ds1307_is_running(void)
{
    uint8_t seconds;
    if (i2c_write_read(DS1307_ADDR, DS1307_REG_SECONDS, &seconds, 1) != I2C_OK) {
        return false;
    }
    // CH bit (bit 7) = 1 means oscillator stopped
    return !(seconds & 0x80);
}

void ds1307_start(void)
{
    uint8_t seconds;
    if (i2c_write_read(DS1307_ADDR, DS1307_REG_SECONDS, &seconds, 1) != I2C_OK) {
        return;
    }
    
    // Clear CH bit to start oscillator
    seconds &= 0x7F;
    
    uint8_t buf[2] = {DS1307_REG_SECONDS, seconds};
    i2c_write_bytes(DS1307_ADDR, buf, 2);
}

void ds1307_stop(void)
{
    uint8_t seconds;
    if (i2c_write_read(DS1307_ADDR, DS1307_REG_SECONDS, &seconds, 1) != I2C_OK) {
        return;
    }
    
    // Set CH bit to stop oscillator
    seconds |= 0x80;
    
    uint8_t buf[2] = {DS1307_REG_SECONDS, seconds};
    i2c_write_bytes(DS1307_ADDR, buf, 2);
}

/*===========================================================================
 * RAM ACCESS
 *===========================================================================*/

uint8_t ds1307_ram_read(uint8_t addr)
{
    if (addr > 55) return 0;
    
    uint8_t data;
    if (i2c_write_read(DS1307_ADDR, DS1307_REG_RAM + addr, &data, 1) != I2C_OK) {
        return 0;
    }
    return data;
}

void ds1307_ram_write(uint8_t addr, uint8_t data)
{
    if (addr > 55) return;
    
    uint8_t buf[2] = {DS1307_REG_RAM + addr, data};
    i2c_write_bytes(DS1307_ADDR, buf, 2);
}
