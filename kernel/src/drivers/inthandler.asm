section rodata
intVectors:
    times 256 dd 0

section text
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

section rodata
dd isr_%1
%endmacro

ISRHANDLER 0, 0
ISRHANDLER 1, 0
ISRHANDLER 2, 0
ISRHANDLER 3, 0
ISRHANDLER 4, 0
ISRHANDLER 5, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0
ISRHANDLER 6, 0