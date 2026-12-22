section .rodata
global intVectors

intVectors:
    times 256 dd 0

section .text
extern interrupt_handler
extern PIC_interrupt_handler

%macro ISRHANDLER 2
global isr_%1
isr_%1:
    %if %2 == 0
        push dword 0
    %endif
    push dword %1
    pushad
    cld    ; C code following the sysV ABI requires DF to be clear on function entry
    call interrupt_handler
    popad
    add esp, 8 ; discard the 2 arguments now.
    iret ; return

section .rodata
    times (intVectors + (%1 * 4)) - $ db 0 ; find the right location
    dd isr_%1 ; push
section .text
%endmacro

; CPU exceptionx
ISRHANDLER 0, 0
ISRHANDLER 1, 0
ISRHANDLER 2, 0
ISRHANDLER 3, 0
ISRHANDLER 4, 0
ISRHANDLER 5, 0
ISRHANDLER 6, 0
ISRHANDLER 7, 0
ISRHANDLER 8, 1
ISRHANDLER 9, 0
ISRHANDLER 10, 1
ISRHANDLER 11, 1
ISRHANDLER 12, 1
ISRHANDLER 13, 1
ISRHANDLER 14, 1
ISRHANDLER 15, 0
ISRHANDLER 16, 0 ; 0x10
ISRHANDLER 17, 1
ISRHANDLER 18, 0
ISRHANDLER 19, 0
ISRHANDLER 20, 0
ISRHANDLER 21, 0
ISRHANDLER 22, 0
ISRHANDLER 23, 0
ISRHANDLER 24, 0
ISRHANDLER 25, 0
ISRHANDLER 26, 0
ISRHANDLER 27, 0
ISRHANDLER 28, 0
ISRHANDLER 29, 0
ISRHANDLER 30, 0
ISRHANDLER 31, 0 ; 0x1F

; PIC
ISRHANDLER 32, 0
ISRHANDLER 33, 0
; finish later