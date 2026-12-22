#ifndef _YAOS_K_INT
#define _YAOS_K_INT

#include <stdint.h>

void idt_init(uint16_t code_selector);

struct registers {
    uint32_t edi, esi, ebp, esp_dummy, ebx, edx, ecx, eax; // from pushad
    uint32_t int_no;                                        // pushed by macro
    uint32_t err_code;                                      // pushed by macro or CPU
    uint32_t eip, cs, eflags;                               // pushed automatically by CPU
};

#endif