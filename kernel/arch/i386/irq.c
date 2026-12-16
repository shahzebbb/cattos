#include <kernel/irq.h>
#include <kernel/pic.h>

volatile uint32_t timer_ticks;

void irq_handler(uint32_t vector) {
    uint32_t interrupt_number = vector - 32;

    if (interrupt_number == 0)
        timer_ticks++;
    
    pic_send_eoi(interrupt_number);
}
