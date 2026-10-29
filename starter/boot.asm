; MarkOS 2026.0.1 bootloader
; 16-bit MBR boot sector

[org 0x7c00]
[bits 16]

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    mov [boot_drive], dl
    sti

    mov si, msg_boot
    call print16

    ; kernel'i diskten yükle: LBA sector 2 -> 0x1000
    mov ah, 0x02
    mov al, 16
    mov ch, 0x00
    mov cl, 0x02
    mov dh, 0x00
    mov dl, [boot_drive]
    mov bx, 0x1000
    int 0x13
    jc disk_error

    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEG:protected_mode

print16:
    lodsb
    or al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp print16
.done:
    ret

disk_error:
    mov si, msg_err
    call print16
    hlt
    jmp $

[bits 32]
protected_mode:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    ; kernel'i 0x1000 adresinden 0x100000'e kopyala
    cld
    mov esi, 0x1000
    mov edi, 0x100000
    mov ecx, 8192
    rep movsb

    jmp 0x100000

boot_drive db 0
msg_boot db "MarkOS 2026.0.1 bootloader OK...", 13, 10, 0
msg_err db "Disk error!", 13, 10, 0

; Global Descriptor Table
align 4
gdt_start:
    dq 0

gdt_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x9A
    db 0xCF
    db 0x00

gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x92
    db 0xCF
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

times 510 - ($ - $$) db 0
dw 0xAA55
