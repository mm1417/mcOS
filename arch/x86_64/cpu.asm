bits 64

section .text

global outb
global inb
global cpu_halt

; void outb(uint16_t port, uint8_t value);
outb:
    mov dx, di
    mov al, sil
    out dx, al
    ret

; uint8_t inb(uint16_t port);
inb:
    mov dx, di
    xor eax, eax
    in al, dx
    ret

; _Noreturn void cpu_halt(void);
cpu_halt:
    cli

.halt_loop:
    hlt 
    jmp .halt_loop