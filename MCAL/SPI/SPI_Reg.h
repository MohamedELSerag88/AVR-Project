#ifndef SPI_REG_H
#define SPI_REG_H

#define SPCR        *((volatile u8*)0x2D) /*SPI Control Register*/
#define SPCR_SPIE    7u                   /*SPI Interrupt Enable*/
#define SPCR_SPE     6u                   /*SPI Enable*/
#define SPCR_DORD    5u                   /*SPI Data order*/
#define SPCR_MSTR    4u                   /*Master/Slave select*/
#define SPCR_CPOL    3u                   /*Clock polarity*/
#define SPCR_CPHA    2u                   /*Clock Phase*/      
#define SPCR_SPR1    1u                   /*Clock rate select bit 1*/
#define SPCR_SPR0    0u                   /*Clock rate select bit 0*/

#define SPSR        *((volatile u8*)0X2E) /*SPI Status Reg*/
#define SPSR_SPIF   7u      /*SPI Interrupt flag*/
#define SPSR_WCOL   6u      /*Write Colision flag*/
#define SPSR_SPI2X  0u      /*SPI Double speed bits*/

#define SPDR       *((volatile u8*)0x2F)  /*SPI Data register*/

#endif 