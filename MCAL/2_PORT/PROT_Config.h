#ifndef PORT_CONFIG_H
#define PORT_CONFIG_H

/*Configure pins direction Options 1- INPUT
                                   2- OUTPUT*/

/* PA0 LM35. PA1-PA3 keypad rows (inputs). PA4-PA7 LCD data. */
#define PORTA_PIN0_DIR        INPUT
#define PORTA_PIN1_DIR        INPUT
#define PORTA_PIN2_DIR        INPUT
#define PORTA_PIN3_DIR        INPUT
#define PORTA_PIN4_DIR        OUTPUT
#define PORTA_PIN5_DIR        OUTPUT
#define PORTA_PIN6_DIR        OUTPUT
#define PORTA_PIN7_DIR        OUTPUT



/* PB0 buzzer, PB1 LCD RS, PB2 LCD E, PB3 dimmer OC0. */
#define PORTB_PIN0_DIR       OUTPUT
#define PORTB_PIN1_DIR       OUTPUT
#define PORTB_PIN2_DIR       OUTPUT
#define PORTB_PIN3_DIR       OUTPUT
#define PORTB_PIN4_DIR       INPUT
#define PORTB_PIN5_DIR       INPUT
#define PORTB_PIN6_DIR       INPUT
#define PORTB_PIN7_DIR       INPUT



/* PC0/PC1 TWI. PC2 lamp1, PC7 lamp2, PC3 lamp4, PC4 lamp5.
   PC5/PC6 AC motor direction. */
#define PORTC_PIN0_DIR       INPUT
#define PORTC_PIN1_DIR       INPUT
#define PORTC_PIN2_DIR       OUTPUT
#define PORTC_PIN3_DIR       OUTPUT
#define PORTC_PIN4_DIR       OUTPUT
#define PORTC_PIN5_DIR       OUTPUT
#define PORTC_PIN6_DIR       OUTPUT
#define PORTC_PIN7_DIR       OUTPUT



/* PD0 RX, PD1 TX. PD2/PD3/PD7 keypad columns.
   PD4 AC enable, PD5 servo, PD6 lamp3. */
#define PORTD_PIN0_DIR       INPUT
#define PORTD_PIN1_DIR       OUTPUT
#define PORTD_PIN2_DIR       OUTPUT
#define PORTD_PIN3_DIR       OUTPUT
#define PORTD_PIN4_DIR       OUTPUT
#define PORTD_PIN5_DIR       OUTPUT
#define PORTD_PIN6_DIR       OUTPUT
#define PORTD_PIN7_DIR       OUTPUT



/*Configure the initial value, options 1- LOW
                                       2- HIGH
  Keypad rows are inputs with pull-ups. Columns idle high. */

#define PORTA_PIN0_INITIAL_VAL      LOW
#define PORTA_PIN1_INITIAL_VAL      HIGH
#define PORTA_PIN2_INITIAL_VAL      HIGH
#define PORTA_PIN3_INITIAL_VAL      HIGH
#define PORTA_PIN4_INITIAL_VAL      LOW
#define PORTA_PIN5_INITIAL_VAL      LOW
#define PORTA_PIN6_INITIAL_VAL      LOW
#define PORTA_PIN7_INITIAL_VAL      LOW



#define PORTB_PIN0_INITIAL_VAL      LOW
#define PORTB_PIN1_INITIAL_VAL      LOW
#define PORTB_PIN2_INITIAL_VAL      LOW
#define PORTB_PIN3_INITIAL_VAL      LOW
#define PORTB_PIN4_INITIAL_VAL      LOW
#define PORTB_PIN5_INITIAL_VAL      LOW
#define PORTB_PIN6_INITIAL_VAL      LOW
#define PORTB_PIN7_INITIAL_VAL      LOW



#define PORTC_PIN0_INITIAL_VAL      LOW
#define PORTC_PIN1_INITIAL_VAL      LOW
#define PORTC_PIN2_INITIAL_VAL      LOW
#define PORTC_PIN3_INITIAL_VAL      LOW
#define PORTC_PIN4_INITIAL_VAL      LOW
#define PORTC_PIN5_INITIAL_VAL      LOW
#define PORTC_PIN6_INITIAL_VAL      LOW
#define PORTC_PIN7_INITIAL_VAL      LOW



#define PORTD_PIN0_INITIAL_VAL      HIGH
#define PORTD_PIN1_INITIAL_VAL      HIGH
#define PORTD_PIN2_INITIAL_VAL      HIGH
#define PORTD_PIN3_INITIAL_VAL      HIGH
#define PORTD_PIN4_INITIAL_VAL      LOW
#define PORTD_PIN5_INITIAL_VAL      LOW
#define PORTD_PIN6_INITIAL_VAL      LOW
#define PORTD_PIN7_INITIAL_VAL      HIGH


#endif // !
