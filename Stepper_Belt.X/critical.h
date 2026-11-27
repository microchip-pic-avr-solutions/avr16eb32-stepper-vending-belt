#ifndef CRITICAL_H
#define CRITICAL_H

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>

// Disable interrupts and return the previous SREG so nesting and ISR use are safe
static inline uint8_t Critical_Enter(void)
{
    uint8_t sreg = SREG;
    cli();
    return sreg;
}

// Restore the SREG value returned by Critical_Enter()
static inline void Critical_Exit(uint8_t sreg)
{
    SREG = sreg;
    __asm__ volatile ("" ::: "memory");
}

#endif /* CRITICAL_H */
