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
    push esp
    call interrupt_handler
    add esp, 4
    popad
    add esp, 8 ; discard the 2 arguments now.
    iret ; return
%endmacro

global default_isr
default_isr:
    push dword 0
    push dword 0xFF ; make it so we know it's undefined.
    pushad
    cld    ; C code following the sysV ABI requires DF to be clear on function entry
    push esp
    call interrupt_handler
    add esp, 4
    popad
    add esp, 8 ; discard the 2 arguments now.
    iret ; return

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
ISRHANDLER 34, 0
ISRHANDLER 35, 0
ISRHANDLER 36, 0
ISRHANDLER 37, 0
ISRHANDLER 38, 0
ISRHANDLER 39, 0
ISRHANDLER 40, 0
ISRHANDLER 41, 0
ISRHANDLER 42, 0
ISRHANDLER 43, 0
ISRHANDLER 44, 0
ISRHANDLER 45, 0
ISRHANDLER 46, 0
ISRHANDLER 47, 0
; finish later

; do some code here:
section .rodata
global intVectors
intVectors:
%assign i 0
%rep 256
    %ifidni __?PASS?__, 2
        ; Point to isr_<i> if defined, otherwise default_isr
        %ifdef isr_%[i]
            dd isr_%[i]
        %else
            dd default_isr
        %endif
    %else
        dd default_isr
    %endif
%assign i i+1
%endrep