#ifndef _YAOS_K_INT
#define _YAOS_K_INT

#include <stdint.h>

void idt_init(uint16_t code_selector);

extern uintptr_t intVectors[256];

#endif