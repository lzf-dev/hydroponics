# Hydroponics Controller - ATmega16
# Author: Lipo

MCU = atmega16
F_CPU = 16000000UL
PROGRAMMER = usbasp
PORT = usb

CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude
SIZE = avr-size

# Directories
SRCDIR = src
DRVDIR = drivers
INCDIR = include
LIBDIR = lib
BUILDDIR = build

# Source files
SRC = $(wildcard $(SRCDIR)/*.c)
SRC += $(wildcard $(DRVDIR)/*.c)
SRC += $(wildcard $(LIBDIR)/*.c)

# Object files
OBJ = $(SRC:%.c=$(BUILDDIR)/%.o)

# Output
TARGET = hydroponics

# Flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU)
CFLAGS += -Os -Wall -Wextra -std=c99
CFLAGS += -I$(INCDIR) -I$(DRVDIR) -I$(LIBDIR)
CFLAGS += -ffunction-sections -fdata-sections

LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections

# Rules
all: $(BUILDDIR)/$(TARGET).hex size

$(BUILDDIR)/$(TARGET).hex: $(BUILDDIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(BUILDDIR)/$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILDDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

size: $(BUILDDIR)/$(TARGET).elf
	$(SIZE) --mcu=$(MCU) -C $<

flash: $(BUILDDIR)/$(TARGET).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -U flash:w:$<:i

fuses:
	# 16MHz external crystal, no clock div
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) \
		-U lfuse:w:0xFF:m -U hfuse:w:0xD9:m

clean:
	rm -rf $(BUILDDIR)

.PHONY: all size flash fuses clean
