#ifndef MCOS_CPU_H
#define MCOS_CPU_H

#include <stdint.h>

void outb(uint16_t port, uint8_t value);
uint8_t inb(uint16_t);
_Noreturn void cpu_halt(void);

#endif