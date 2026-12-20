#include <stdint.h>

#include "cpu.h"
#include "limine.h"

#define COM1 0x3F8

// ---------------------------------
// Limine boot protocol
// ---------------------------------

__attribute__((used, section(".limine_requests_start"))) static volatile uint64_t requests_start[] =
    LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests"))) static volatile uint64_t base_revision[] =
    LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_end"))) static volatile uint64_t requests_end[] =
    LIMINE_REQUESTS_END_MARKER;

// ---------------------------------
// Serial console
// ---------------------------------

static void serial_init(void)
{
    outb(COM1 + 1, 0x00); // 关闭所有串口中断
    outb(COM1 + 3, 0x80); // 0x3F8和0x3F9是复用的，根据 +3 LCR的DLAB位（bit7）改变

    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);

    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x03);
}

static void serial_putchar(char c)
{
    while ((inb(COM1 + 5) & 0x20) == 0)
    {
        // Wait until the transmit buffer is ready.
    }

    outb(COM1, (uint8_t)c);
}

static void serial_write(const char *str)
{
    while (*str != '\0')
    {
        if (*str == '\n')
        {
            serial_putchar('\r');
        }

        serial_putchar(*str++);
    }
}

// ---------------------------------
// Kernel entry point
// ---------------------------------

_Noreturn void kernel_main(void)
{
    serial_init();

    serial_write("mcOS v0.0.1\n");
    serial_write("Hello from mcOS!\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED(base_revision))
    {
        serial_write("Unsupported Limine revision.\n");
        cpu_halt();
    }

    serial_write("Limine protocol OK.\n");
    serial_write("Kernel halted.\n");

    cpu_halt();
}