#ifndef ADC_CONFIG_H
#define ADC_CONFIG_H


/*Select Referance voltage options
    Options:
             1- AREF_REF
             2- AVCC_REF
             3- INTERNAL_2560mV_REF


*/
#define ADC_REF_VOLT      AVCC_REF


/* 10-bit and AVCC so tempC = adc * 500 / 1024. Interrupt stays off:
   the sample is polled, and a missing ADC ISR would reset the chip. */
#define ADC_RESELUTION      TEN_BIT


#define ADC_INT_STATE       DISABLED

#define PERSECALER_VAL      DEVIDE_BY_128


#define ADC_CHANNEL         SINGLE_ENDED_CHANNEL0
#endif 
