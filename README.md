# 01 Smart Home

Step-by-step implementation and the Wokwi test are in [IMPLEMENTATION.md](IMPLEMENTATION.md).

LCD on, seven-segment off, keypad in matrix mode. Login, lamps, dimmer, AC, door servo, and alarm.

Pins, EEPROM layout, and the order of slices are in [AVR_Graduation_Guide.md](../../AVR_Graduation_Guide.md) under **Project 1 — Smart home**.

Put the state machine in `APP`. `LIB`, `MCAL`, and `HAL` are the COTS drivers. Fix `CLCD` Enable (PB2) and the keypad column scan before using them on the AMIT kit.
