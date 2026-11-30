#include <stdint.h>
#include <soraos/serial.h>

#define COM1 0x3f8

static inline void port_write(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t port_read(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init(void) {
    port_write(COM1 + 1, 0x00); /* Disable interrupts. */
    port_write(COM1 + 3, 0x80); /* Enable divisor latch. */
    port_write(COM1 + 0, 0x01); /* 115200 baud. */
    port_write(COM1 + 1, 0x00);
    port_write(COM1 + 3, 0x03); /* 8 data bits, no parity, one stop bit. */
    port_write(COM1 + 2, 0xc7); /* Enable and clear FIFO. */
    port_write(COM1 + 4, 0x0b);
}

void serial_write_char(char character) {
    while ((port_read(COM1 + 5) & 0x20) == 0) {
    }
    port_write(COM1, (uint8_t)character);
}

void serial_write(const char *message) {
    while (*message != '\0') {
        serial_write_char(*message++);
    }
}
