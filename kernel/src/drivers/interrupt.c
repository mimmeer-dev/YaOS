#include "interrupt.h"
#include "video.h"
#include "io.h"
#include "keyboard.h"
#include "kernel.h"

extern uintptr_t intVectors[256];

struct idt_entry {
    uint16_t offset_low;   // Handler address bits 0..15
    uint16_t selector;     // GDT code segment selector (e.g., 0x08)
    uint8_t  zero;         // Always 0
    uint8_t  type_attr;    // 0x8E = present, DPL 0, 32-bit interrupt gate
    uint16_t offset_high;  // Handler address bits 16..31
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;        // Size of IDT in bytes minus 1 (256 * 8 - 1 = 2047)
    uint32_t base;         // Linear address of idt[0]
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_ptr idtp;

static void idt_set_gate(uint8_t num, uint32_t handler, uint16_t sel, uint8_t flags) {
    idt[num].offset_low  = (uint16_t)(handler & 0xFFFF);
    idt[num].selector    = sel;
    idt[num].zero        = 0;
    idt[num].type_attr   = flags;
    idt[num].offset_high = (uint16_t)((handler >> 16) & 0xFFFF);
}

void interrupt_handler(struct registers *r) {
    int iNo = r->int_no;
    if (iNo >= 0x20 && iNo <= 0x30) { // PIC interrupt
        if (iNo == 0x21) {
            // Keyboard
            KB_intHandler();
        }
        PIC_sendEOI(iNo-0x20);
    } else {
        kpanic(iNo);
    }
}

void idt_init(uint16_t code_selector) {
    for (int i=0; i < 256; i++) {
        idt_set_gate((uint8_t)i, (uint32_t)intVectors[i], code_selector, 0x8E);
    }

    idtp.limit = (uint16_t)(sizeof(idt) - 1);
    idtp.base  = (uint32_t)&idt[0];

    __asm__ volatile ("lidt %0" : : "m"(idtp));
}