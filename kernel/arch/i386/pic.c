#include <kernel/pic.h>
#include "io_ports.h"


#define MASTER_PIC 0x20 // IO base address for master PIC
#define WORKER_PIC 0xA0 // IO base address for worker PIC

#define MASTER_PIC_COMMAND MASTER_PIC
#define MASTER_PIC_DATA    (MASTER_PIC + 1)

#define WORKER_PIC_COMMAND WORKER_PIC 
#define WORKER_PIC_DATA    (WORKER_PIC + 1)

#define ICW1_ICW4 0x01 // Indicates that ICW4 will be 
                       // TODO: figure out why we need ICW4
#define ICW1_INIT 0x10 // Initialisation command word
#define ICW4_8086 0x01 // 8086 mode

#define CASCADE_IRQ 2

#define PIC_EOI 0x20

void pic_remap(int master_offset, int worker_offset) {

    /* Start at the initialisation sequence */
    outb(MASTER_PIC_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    
    outb(WORKER_PIC_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();

    /* ICW2: Master PIC vector offset */
    outb(MASTER_PIC_DATA, master_offset);
    io_wait();

    /* ICW2: Worker PIC vector offset */
    outb(WORKER_PIC_DATA, worker_offset);
    io_wait();

    /* ICW3: tell Master PIC that there is a worker PIC at IRQ2 */
    outb(MASTER_PIC_DATA, 1 << CASCADE_IRQ);
    io_wait();

    /* ICW3: Tell Worker PIC its cascade identity */
    outb(WORKER_PIC_DATA, CASCADE_IRQ);
    io_wait();

    /* ICW4: Set PICs to use 8086 mode */
    outb(MASTER_PIC_DATA, ICW4_8086);
    io_wait();
    outb(WORKER_PIC_DATA, ICW4_8086);
    io_wait();

    /* Mask both PICs. */
    outb(MASTER_PIC_DATA, 0xFF);
    outb(WORKER_PIC_DATA, 0xFF);
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8)
        outb(MASTER_PIC_COMMAND, PIC_EOI);
    
    outb(MASTER_PIC_COMMAND, PIC_EOI);
}

/** 
 * pic_set_mask() -  Mask a hardware interrupt request 
 * @irq_line: IRQ number to mask (0-15)
 * 
 * Disables the specified IRQ by setting its corresponding bit
 * in the interrupt mask register (IMR) of the master or worker PIC.
 */
void pic_set_mask(uint8_t irq_line) {
    uint16_t port;
    uint8_t value;

    if (irq_line < 8) {
        port = MASTER_PIC_DATA;
    } else {
        port = WORKER_PIC_DATA;
        irq_line -= 8;
    }
    /* Get the current mask so we don't accidentally overwrite it */
    value = inb(port) | (1 << irq_line);
    outb(port, value);
}

/** 
 * pic_clear_mask() -  Mask a hardware interrupt request 
 * @irq_line: IRQ number to mask (0-15)
 * 
 * Enables the specified IRQ by setting its corresponding bit
 * in the interrupt mask register (IMR) of the master or worker PIC.
 */
void pic_clear_mask(uint8_t irq_line) {
    uint16_t port;
    uint8_t value;

    if (irq_line < 8) {
        port = MASTER_PIC_DATA;
    } else {
        port = WORKER_PIC_DATA;
        irq_line -= 8;
    }
    /* Get the current mask so we don't accidentally overwrite it */
    value = inb(port) & ~(1 << irq_line);
    outb(port, value);
}
