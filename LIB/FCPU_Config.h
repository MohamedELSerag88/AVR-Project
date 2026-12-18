#ifndef FCPU_CONFIG_H
#define FCPU_CONFIG_H

/*
 * Kit crystal and the Proteus clock must match this value.
 * 9600 baud UBRR = (F_CPU / (16 * 9600)) - 1
 *   4 MHz  -> 25
 *   8 MHz  -> 51
 *   16 MHz -> 103
 * A -DF_CPU=... compiler flag overrides this default.
 */
#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#endif
