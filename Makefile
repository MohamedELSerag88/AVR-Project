MCU      = atmega32
F_CPU    = 8000000UL
CC       = avr-gcc
OBJCOPY  = avr-objcopy
CFLAGS   = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu99 -Wall -ffunction-sections -fdata-sections
LDFLAGS  = -mmcu=$(MCU) -Wl,--gc-sections

SRCS = \
	APP/main.c \
	APP/HOME_Program.c \
	MCAL/1_DIO/DIO_Program.c \
	MCAL/2_PORT/PORT_Program.c \
	MCAL/ADC/ADC_Program.c \
	MCAL/USART/USART_Program.c \
	MCAL/TWI/TWI_Program.c \
	MCAL/GIE/GIE_Program.c \
	MCAL/TIMER/TIMER_Program.c \
	HAL/CLCD/CLCD_Program.c \
	HAL/Keypad/KPD_Program.c \
	HAL/EEPROM/EEPROM_Program.c \
	HAL/UART/UART_Program.c \
	HAL/SERVO/SERVO_Program.c \
	HAL/LM35/LM35_Program.c

BUILD = Build
TARGET = $(BUILD)/smart_home

.PHONY: all clean

all: $(TARGET).hex

$(TARGET).elf: $(SRCS)
	-mkdir $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS)

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

clean:
	-rm -rf $(BUILD)
