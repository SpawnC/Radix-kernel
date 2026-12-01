//kernel/gdt.c
#include "kernel/gdt.h"
#include "usr/typec.h"
struct gdt_entry {
    ut16 limit_low;
    ut16 base_low;
    ut8  base_mid;
    ut8  access;
    ut8  granularity;
    ut8  base_high;
} __attribute__((packed));
struct gdt_ptr {
    ut16 limit;
    ut32 base;
} __attribute__((packed));
static struct gdt_entry gdt[3];
static struct gdt_ptr   gp;
static void gdt_set(int i, ut32 base, ut32 limit, ut8 access, ut8 gran) {
    gdt[i].base_low    = base & 0xFFFF;
    gdt[i].base_mid    = (base >> 16) & 0xFF;
    gdt[i].base_high   = (base >> 24) & 0xFF;
    gdt[i].limit_low   = limit & 0xFFFF;
    gdt[i].granularity = ((limit >> 16) & 0x0F) | (gran & 0xF0);
    gdt[i].access      = access;
}
void gdt_init(void) {
    gdt_set(0, 0, 0, 0, 0);
    gdt_set(1, 0, 0xFFFFF, 0x9A, 0xCF);   
    gdt_set(2, 0, 0xFFFFF, 0x92, 0xCF);  
    gp.limit = sizeof(gdt) - 1;
    gp.base  = (ut32)&gdt;
    __asm__ volatile (
        "lgdt %0\n\t"
        "ljmp $0x08, $1f\n"
        "1:\n\t"
        "mov $0x10, %%ax\n\t"
        "mov %%ax, %%ds\n\t"
        "mov %%ax, %%es\n\t"
        "mov %%ax, %%fs\n\t"
        "mov %%ax, %%gs\n\t"
        "mov %%ax, %%ss\n\t"
        : : "m"(gp) : "eax", "memory");
}
