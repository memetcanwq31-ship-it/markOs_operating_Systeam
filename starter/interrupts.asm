global gdt_flush
global load_idt
global irq0
global irq1
global irq2
global irq3
global irq4
global irq5
global irq6
global irq7
global irq8
global irq9
global irq10
global irq11
global irq12
global irq13
global irq14
global irq15

extern irq_handler

%macro IRQ 1
global irq%1
irq%1:
    push dword 0
    push dword %1
    jmp irq_common
%endmacro

%macro IRQ_WITH_ERR 1
global irq%1
irq%1:
    push dword %1
    jmp irq_common
%endmacro

; Timer and keyboard IRQs
IRQ 0
IRQ 1
IRQ 2
IRQ 3
IRQ 4
IRQ 5
IRQ 6
IRQ 7
IRQ 8
IRQ 9
IRQ 10
IRQ 11
IRQ 12
IRQ 13
IRQ 14
IRQ 15

irq_common:
    pusha
    mov ax, ds
    push eax
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    push esp
    call irq_handler
    add esp, 4
    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa
    add esp, 8
    mov al, 0x20
    out 0x20, al
    cmp dword [esp+4], 8
    jl .done
    out 0xA0, al
.done:
    iret

gdt_flush:
    mov eax, [esp+4]
    lgdt [eax]
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    jmp 0x08:.flush
.flush:
    ret

load_idt:
    mov eax, [esp+4]
    lidt [eax]
    ret
