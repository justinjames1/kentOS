#include <stdint.h>

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void qemu_putchar(char c) {
    outb(0xe9, c);
}

void qemu_print(const char *s) {
    while (*s) {
        qemu_putchar(*s++);
    }
} 

void log(const char *abc) {
    qemu_print(abc);
}
