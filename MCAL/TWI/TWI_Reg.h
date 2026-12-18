#ifndef TWI_REG_H
#define TWI_REG_H


#define TWBR *((volatile u8*)0x20)

#define TWCR *((volatile u8*)0x56)
#define TWCR_TWINT      7u
#define TWCR_TWEA       6u
#define TWCR_TWSTA      5u
#define TWCR_TWSTO      4u
#define TWCR_TWWC       3u
#define TWCR_TWEN       2u
#define TWCR_TWIE       0u


#define TWAR            *((volatile u8*)0x22)
#define TWAR_TWGCE      0u

#define TWDR            *((volatile u8*)0x23)

#define TWSR            *((volatile u8*)0x21)
#define TWSR_TWPS0      0u
#define TWSR_TWPS1      1u



#endif 