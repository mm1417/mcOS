#include <stdint.h>

volatile uint64_t boot_counter = 0;

void kernel_main(void)
{
    boot_counter = 1;
    for (;;)
    {
        __asm__ volatile("pause");
    }
}