#ifndef CLCD_CONFIG_H
#define CLCD_CONFIG_H

/* Kit LCD: RS = PB1, E = PB2. R/W is tied low on the board and is not a GPIO.
   PB3 is the dimmer LED, so Enable must not be PB3. */

#define CLCD_OP_MODE        FOUR_BIT_MODE

#define CLCD_CTRL_PORT      DIO_PORTB
#define CLCD_RS_PIN         DIO_PIN1
#define CLCD_EN_PIN         DIO_PIN2

#define CLCD_DATA_PORT     DIO_PORTA

#if CLCD_OP_MODE == FOUR_BIT_MODE
#define CLCD_D4_PIN         DIO_PIN4
#define CLCD_D5_PIN         DIO_PIN5
#define CLCD_D6_PIN         DIO_PIN6
#define CLCD_D7_PIN         DIO_PIN7
#endif


#endif
