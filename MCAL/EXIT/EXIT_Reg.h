#ifndef EXIT_REG_H
#define EXIT_REG_H

#define MCUCR           *((volatile u8*) 0X55)
#define MCUCR_ISC00     0u
#define MCUCR_ISC01     1u
#define MCUCR_ISC10     2u  
#define MCUCR_ISC11     3u

#define MCUCSR          *((volatile u8*) 0X54)
#define MCUCSR_ISC2     6u

#define GICR            *((volatile u8*) 0X5B)
#define GICR_INT0       6u
#define GICR_INT1       7u
#define GICR_INT2       5u

#endif 