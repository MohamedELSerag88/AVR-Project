#ifndef TIMER_REG_H
#define TIMER_REG_H

#define TCCR0           *((volatile u8*)0x53)
#define TCCR0_WGM00     6u
#define TCCR0_COM01     5u
#define TCCR0_COM00     4u
#define TCCR0_WGM01     3u
#define TCCR0_CS02      2u
#define TCCR0_CS01      1u
#define TCCR0_CS00      0u

#define TCNT0           *((volatile u8*)0x52)
#define OCR0            *((volatile u8*)0x5C)

#define TCCR2           *((volatile u8*)0x45)
#define TCCR2_WGM20     6u
#define TCCR2_WGM21     3u
#define TCCR2_CS22      2u
#define TCCR2_CS21      1u
#define TCCR2_CS20      0u

#define TCNT2           *((volatile u8*)0x44)
#define OCR2            *((volatile u8*)0x43)

#define TCCR1A          *((volatile u8*)0x4F)
#define TCCR1A_COM1A1   7u
#define TCCR1A_COM1A0   6u
#define TCCR1A_COM1B1   5u
#define TCCR1A_COM1B0   4u
#define TCCR1A_WGM11    1u
#define TCCR1A_WGM10    0u

#define TCCR1B          *((volatile u8*)0x4E)
#define TCCR1B_WGM13    4u
#define TCCR1B_WGM12    3u
#define TCCR1B_CS12     2u
#define TCCR1B_CS11     1u
#define TCCR1B_CS10     0u

/* High byte first, then low byte, so the 16-bit write uses the TEMP register. */
#define ICR1L           *((volatile u8*)0x46)
#define ICR1H           *((volatile u8*)0x47)
#define OCR1AL          *((volatile u8*)0x4A)
#define OCR1AH          *((volatile u8*)0x4B)

#define TIMSK           *((volatile u8*)0x59)
#define TIMSK_OCIE2     7u

#endif
