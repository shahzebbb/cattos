#include <stdio.h>
#include <stdint.h>

#include <kernel/tty.h>
#include <kernel/serial.h>
#include <kernel/panic.h>
#include <kernel/pic.h>
#include <kernel/gdt.h>
#include <kernel/idt.h>

extern volatile uint32_t timer_ticks;

void kernel_main(void) {
    if (serial_initialise() == 1) {
        panic("Initialising serial output failed");
        return;
    }
        
    serial_writestring("Launching Kernel....\n");

    serial_writestring("Initialising GDT\n");
    gdt_init();

    serial_writestring("Initialising IDT\n");
    idt_init();

    serial_writestring("Remapping PIC\n");
    pic_remap(0x20, 0x28);

    serial_writestring("Initialising terminal\n");
    terminal_initialise();
    
    serial_writestring("Calling interrupt 3\n");
    __asm__ volatile("int $0x03");

    serial_writestring("Calling interrupt 23\n");
    __asm__ volatile("int $0x17");

    serial_writestring("Testing IRQs\n");
    pic_clear_mask(0);
    __asm__ volatile("sti");

    while (1) {
        if (timer_ticks > 100) {
            printf("Recevied a 100 timer interrupts\n");
            break;
        }
    }
    
    printf("Hello, kernel World!\nHow are you?\n");

    serial_writestring("Exiting terminal...\n");
}
