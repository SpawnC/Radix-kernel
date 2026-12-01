//kernel/idt.c 
#include "kernel/idt.h"
#include "usr/typec.h"
#include "plug/print.h"
struct idt_entry {
    ut16 offset_low;
    ut16 selector;
    ut8  zero;
    ut8  flags;
    ut16 offset_high;
} __attribute__((packed));
struct idt_ptr {
    ut16 limit;
    ut32 base;
} __attribute__((packed));
static struct idt_entry idt[256];
static struct idt_ptr   idtp;
extern void irq1_stub(void);      
extern void irq_ignore(void);
#define ISR_LIST(X) \
    X(0)  X(1)  X(2)  X(3)  X(4)  X(5)  X(6)  X(7)  \
    X(8)  X(9)  X(10) X(11) X(12) X(13) X(14) X(15) \
    X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) \
    X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)
#define ISR_ASM(n) \
    __asm__(".section .text\n" \
            ".global isr" #n "\n" \
            "isr" #n ":\n" \
            "    pushl $" #n "\n" \
            "    jmp isr_common\n");
#define ISR_DECL(n) extern void isr##n(void);
#define ISR_PTR(n)  isr##n,
ISR_LIST(ISR_ASM)
ISR_LIST(ISR_DECL)
static void (* const isr_table[32])(void) = { ISR_LIST(ISR_PTR) };
__asm__(".section .text\n"
        ".global isr_common\n"
        "isr_common:\n"
        "    cld\n"
        "    pushl (%esp)\n"       
        "    call exception_handler\n"
        "1:  cli\n"
        "    hlt\n"
        "    jmp 1b\n"
        ".global irq_ignore\n"
        "irq_ignore:\n"
        "    iret\n");
static const char* const exc_names[20] = {
    "Divide Error", "Debug", "NMI", "Breakpoint", "Overflow",
    "BOUND Range Exceeded", "Invalid Opcode", "Device Not Available",
    "Double Fault", "Coprocessor Overrun", "Invalid TSS",
    "Segment Not Present", "Stack Fault", "General Protection",
    "Page Fault", "Reserved", "x87 FP Error", "Alignment Check",
    "Machine Check", "SIMD FP Error"
};
void exception_handler(ut32 vector);
void exception_handler(ut32 vector) {
    print("\n*** CPU EXCEPTION ");
    print_hex(vector);
    print(": ");
    print(vector < 20 ? exc_names[vector] : "Reserved");
    print(" - system halted\n");
    for (;;) __asm__ volatile ("cli; hlt");
}
static void idt_set(ut8 n, ut32 handler) {
    idt[n].offset_low  = handler & 0xFFFF;
    idt[n].selector    = 0x08;
    idt[n].zero        = 0;
    idt[n].flags       = 0x8E;           
    idt[n].offset_high = (handler >> 16) & 0xFFFF;
}
void idt_init(void) {
    for (int i = 0; i < 256; i++) idt_set((ut8)i, (ut32)irq_ignore);
    for (int i = 0; i < 32; i++)  idt_set((ut8)i, (ut32)isr_table[i]);
    idt_set(0x21, (ut32)irq1_stub);

    idtp.limit = sizeof(idt) - 1;
    idtp.base  = (ut32)&idt;
    __asm__ volatile ("lidt %0" : : "m"(idtp));
}
