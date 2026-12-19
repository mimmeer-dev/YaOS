#include "video.h"
#include "io.h"
#include <stdbool.h>


void PIC_init() {
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);  // starts the initialization sequence (in cascade mode)
	wait_io();
	outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
	wait_io();
	outb(PIC1_DATA, 0x20);                 // ICW2: Master PIC vector offset
	wait_io();
	outb(PIC2_DATA, 0x28);                 // ICW2: Slave PIC vector offset
	wait_io();
	outb(PIC1_DATA, 1 << CASCADE_IRQ);        // ICW3: tell Master PIC that there is a slave PIC at IRQ2
	wait_io();
	outb(PIC2_DATA, CASCADE_IRQ);             // ICW3: tell Slave PIC its cascade identity
	wait_io();
	
	outb(PIC1_DATA, ICW4_8086);               // ICW4: have the PICs use 8086 mode (and not 8080 mode)
	wait_io();
	outb(PIC2_DATA, ICW4_8086);
	wait_io();

	// Unmask both PICs.
	outb(PIC1_DATA, 0);
	outb(PIC2_DATA, 0);
}

void _kentry() {
    PIC_init();
    clear(0x0B);
    kprint("K");
    while (true) {
        asm("hlt");
    }
    return;
}