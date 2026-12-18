#ifndef USART_REG_H
#define USART_REG_H

#define UDR             *((volatile u8*)0x2C)  /*USART DATA REG*/
#define UBRRH           *((volatile u8 *)0x40) /*USART Buadrate high*/
#define UBRRH_URSEL      7u
#define UBRRL           *((volatile u8*)0X29)

#define UCSRA           *((volatile u8*)0x2B) /*USART Control and Status Rigister A*/
#define UCSRA_RXC        7u        
#define UCSRA_TXC        6u          
#define UCSRA_UDRE       5u          
#define UCSRA_FE         4u             
#define UCSRA_DOR        3u         
#define UCSRA_PE         2u           
#define UCSRA_U2X        1u         
#define UCSRA_MPCM       0u        

#define	UCSRB			*((volatile u8*)0x2A)		/*USART Control and Status Rigister B*/
#define	UCSRB_RXCIE		7u							/*RX Complate interrupt enable*/
#define	UCSRB_TXCIE		6u							/*TX Complate interrupt enable*/
#define	UCSRB_UDRIE		5u							/*USART Data Register Empty interrupt enable*/
#define	UCSRB_RXEN		4u							/*Receiver Enable*/
#define	UCSRB_TXEN		3u							/*Transmitter Enable*/
#define	UCSRB_UCSZ2		2u							/*USART Character Size Bit 2*/
#define	UCSRB_RXB8		1u							/*Receive Data Bit 8*/
#define	UCSRB_TXB8		0u							/*Transmit Data Bit 8*/

#define	UCSRC			*((volatile u8*)0x40)		/*USART Control and Status Rigister C*/
#define	UCSRC_URSEL		7u							/*Register Select*/
#define	UCSRC_UMSEL		6u							/*USART Mode Select (Synchronous or Asynchronous)*/
#define	UCSRC_UPM1		5u							/*USART Parity Mode Bit 1*/
#define	UCSRC_UPM0		4u							/*USART Parity Mode Bit 0*/
#define	UCSRC_USBS		3u							/*Stop Bit Select*/
#define	UCSRC_UCSZ1		2u							/*USART Character Size Bit 1*/
#define	UCSRC_UCSZ0		1u							/*USART Character Size Bit 0*/
#define	UCSRC_UCPOL		0u							/*USART Clock Polarity*/


#endif 