#ifndef ADC_REG_H
#define ADC_REG_H

#define ADMUX       *((volatile u8*)0x27) /*ADC Multiplexer selection reg*/
#define ADMUX_REFS1     7u                  /*Referance selection bit1 */
#define ADMUX_REFS0     6u                  /*Referance selection bit0 */
#define ADMUX_ADLAR     5u                  /*Left adjust result */
 
#define ADCSRA         *((volatile u8*)0x26) /*ADC control state reg*/
#define ADCSRA_ADEN    7u                    /*ADC  Enable*/   
#define ADCSRA_ADSC    6u                    /*ADC Strat converstion */
#define ADCSRA_ADATE   5u                    /*ADC Auto trigger mode */
#define ADCSRA_ADIF    4u                   /*ADC Interrupt flag */
#define ADCSRA_ADIE    3u                   /*ADC  Interrupt enable */

#define ADCH           *((volatile u8*)0x25)
#define ADCL           *((volatile u8*)0x24)

#define ADC             *((volatile u16*)0x24)

#endif 
