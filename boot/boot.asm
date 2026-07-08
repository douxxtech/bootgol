[org 0x7C00]  ; BIOS loads us here, tell NASM so labels resolve correctly
[bits 16]     ; real mode on boot

start:
    ; BIOS doesn't guarantee segment registers on boot, so we set them
    ; ourselves before touching any memory-relative labels

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00     ; stack grows downward

    mov si, hello_msg
    call print_string

load_sectors:
    ; Read kernel sectors from disk into memory

    ; int 0x13, ah=0x02 (read sectors)
    mov ah, 0x02
    mov al, 20          ; number of sectors to read
    mov ch, 0           ; cylinder 0
    mov cl, 2           ; start at sector 2 (sector 1 is this boot sector)
    mov dh, 0           ; head 0
    ; dl already holds boot drive number, set by BIOS
    mov bx, 0x1000      ; es:bx = load address
    int 0x13

    jc .disk_error      ; carry flag set = read failed
    jmp switch_vga_vid

.disk_error:
    mov si, disk_error_msg
    call print_string
    jmp done

switch_vga_vid:
    ; Switch to VGA mode 13h (320x200, 256 colors)

    ; int 0x10, ah=0x00 (set video mode)
    mov ah, 0x00
    mov al, 0x13
    int 0x10

disable_interrupts:
    cli  ; mask CPU interrupts

load_gdt:
    lgdt [gdt_descriptor]

enter_protected:
    mov eax, cr0
    or eax, 1     ; set PE bit, leave every other bit untouched
    mov cr0, eax
    jmp CODE_SEG:protected_mode_start  ; far jump flushes the prefetch queue

done:
    jmp $  ; halt forever


print_string:
    ; Print a null-terminated string via BIOS teletype
    ; Args:
    ;   si: pointer to null-terminated string
    ; Clobbers: al, ah, si

.loop:
    lodsb      ; al = [si], si++
    cmp al, 0
    jz .done

    ; int 0x10, ah=0x0E (teletype output)
    mov ah, 0x0E
    int 0x10

    jmp .loop

.done:
    ret

gdt_start:

gdt_null:
    ; first entry must be null, CPU requires this
    dq 0x0

gdt_code:
    ; code segment descriptor
    dw 0xFFFF     ; limit (bits 0-15)
    dw 0x0        ; base (bits 0-15)
    db 0x0        ; base (bits 16-23)
    db 10011010b  ; access: present, ring 0, code, executable, readable
    db 11001111b  ; flags + limit (bits 16-19): 4k granularity, 32-bit
    db 0x0        ; base (bits 24-31)

gdt_data:
    ; data segment descriptor, same as code
    dw 0xFFFF
    dw 0x0
    db 0x0
    db 10010010b  ; access: present, ring 0, data, writable
    db 11001111b
    db 0x0

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1  ; size of GDT, minus 1
    dd gdt_start                ; address of GDT

CODE_SEG equ gdt_code - gdt_start  ; selector for code descriptor
DATA_SEG equ gdt_data - gdt_start  ; selector for data descriptor

[bits 32]
protected_mode_start:

    ; Reload segment registers with the flat data selector now that
    ; segmentation means something different in protected mode
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, 0x90000  ; fresh 32-bit stack

    jmp 0x1000        ; jump to the loaded kernel

hello_msg       db "Hello, World!", 0
disk_error_msg  db "Disk error :/", 0

times 510-($-$$) db 0  ; pad to 510 bytes
dw 0xAA55              ; boot signature BIOS looks for