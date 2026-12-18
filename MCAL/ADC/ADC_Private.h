#ifndef ADC_PRIVATE_H
#define ADC_PRIVATE_H


#define AREF_REF    1u
#define AVCC_REF    2u
#define INTERNAL_2560mV_REF 3u



#define EGHIT_BIT   1u
#define TEN_BIT     2u


#define ENABLED   1u
#define DISABLED  2u


#define DEVIDE_BY_128    7
#define DEVIDE_BY_64     6
#define DEVIDE_BY_32     5
#define DEVIDE_BY_16     4
#define DEVIDE_BY_8      3
#define DEVIDE_BY_4      2
#define DEVIDE_BY_2      1


#define PERSCALER_MASK 0b11111000
#define CHANNEL_MASK   0b11100000


#define SINGLE_ENDED_CHANNEL0    0
#define SINGLE_ENDED_CHANNEL1    1
#define SINGLE_ENDED_CHANNEL2    2
#define SINGLE_ENDED_CHANNEL3    3
#define SINGLE_ENDED_CHANNEL4    4
#define SINGLE_ENDED_CHANNEL5    5
#define SINGLE_ENDED_CHANNEL6    6
#define SINGLE_ENDED_CHANNEL7    7

#endif 
