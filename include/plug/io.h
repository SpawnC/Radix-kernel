#ifndef IO_H
#define IO_H
#include "usr/typec.h"
static inline void outb(ut16 port, ut8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline ut8 inb(ut16 port) {
    ut8 result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}
static inline void io_wait(void) {
    outb(0x80, 0);
}
static inline ut32 irq_save(void) {
    ut32 flags;
    __asm__ volatile ("pushf; pop %0; cli" : "=r"(flags) : : "memory");
    return flags;
}
static inline void irq_restore(ut32 flags) {
    __asm__ volatile ("push %0; popf" : : "r"(flags) : "memory", "cc");
}
#endif
