#include "video.h"
#include "io.h"
#include "interrupt.h"
#include "kernel.h"
#include <stdbool.h>
#include "keyboard.h"

void kpanic(int code);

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
	idt_init(0x08);
	PIC_init();
	asm("sti");
	clear(0x0B);
	kprint("Kernel Loading with interrupts...\n");
	while (true) {
		uint8_t key = getLatestKeyAscii();
		if (key!=0xFF) {
			kprint("key!");
		}
		kprint("Kernel Working...\n");
		asm("hlt");
	}
	return;
}

void kpanic(int code) {
	if (code==3) {
		set_attrib(0x0E);
		kprint("-- KERNEL BREAKPOINT -- Press space to return.\n");
		return;
	}
	clear(0x4F);
	kprint("Error.\nType: ");
	switch (code) {
		case 0:
			kprint("Divide Error");
			break;
		case 1:
			kprint("Debug Error");
			break;
		case 3:
			kprint("Breakpoint");
			break;
		case 4:
			kprint("Overflow");
			break;
		case 5:
			kprint("Bound Range Exceeded");
			break;
		case 6:
			kprint("Breakpoint");
			break;
		case 7:
			kprint("Breakpoint");
			break;
		case 8:
			kprint("Breakpoint");
			break;
		case 9:
			kprint("Breakpoint");
			break;
		case 10:
			kprint("Breakpoint");
			break;
		case 11:
			kprint("Breakpoint");
			break;
		case 12:
			kprint("Breakpoint");
			break;
		case 13:
			kprint("Breakpoint");
			break;
		case 14:
			kprint("Breakpoint");
			break;
		case 15:
			kprint("Breakpoint");
			break;
		case 16:
			kprint("Breakpoint");
			break;
		case 17:
			kprint("Breakpoint");
			break;
		default:
			kprint("Unknown or manual trigger.");
			break;
	}
	for (;;) {
		asm("cli");
		asm("hlt");
	}
}