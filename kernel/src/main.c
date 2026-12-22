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
	clear(0x0B);
	kprint("YaOS Flexi Kernel ALPHA\n");
	set_attrib(0x0F);
	idt_init(0x08);
	kprint("[DONE] Set up IDT/interrupts.\n");
	PIC_init();
	kprint("[DONE] Remapped PIC\n");
	asm("sti");
	kprint("KEYBOARD TEST: Type and see what the results are.\n");
	while (true) {
		uint8_t key = getLatestKeyAscii();
		if (key!=0xFF) {
			putchar(key);
		}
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
			kprint("Invalid Opcode");
			break;
		case 7:
			kprint("Device Unavalible");
			break;
		case 8:
			kprint("!! Double Fault !!");
			break;
		case 9:
			kprint("Reserved");
			break;
		case 10:
			kprint("Invalid TSS");
			break;
		case 11:
			kprint("Segment not Present");
			break;
		case 12:
			kprint("Stack Segment Fault");
			break;
		case 13:
			kprint("General Protection Fault");
			break;
		case 14:
			kprint("Page Fault");
			break;
		case 15:
			kprint("Reserved");
			break;
		case 16:
			kprint("Floating Point (x87) exception");
			break;
		case 17:
			kprint("Alignment Check");
			break;
		case 18:
			kprint("Machine Check");
			break;
		case 19:
			kprint("Floating Point (SIMD) Exception");
			break;
		case 20:
			kprint("Virtualization Exception");
			break;
		case 21:
			kprint("Control Protection Exception");
			break;
		case 28:
			kprint("Hypervisor Injection Exception");
			break;
		case 29:
			kprint("VMM Communication Exception");
			break;
		case 30:
			kprint("Security Exception");
			break;
		default:
			kprint("Unknown or manual trigger: Code ");
			kprint_hex(code);
			break;
	}
	for (;;) {
		asm("cli");
		asm("hlt");
	}
}