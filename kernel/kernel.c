// kernel.c
//15.03.2026
#include "usr/typec.h"
#include "plug/print.h"
#include "drivers/vga/vga.h"
#include "drivers/keyboard/keyboard.h"
#include "kernel/gdt.h"
#include "kernel/idt.h"
#include "kernel/pic.h"
#define MULTIBOOT_MAGIC 0x2BADB002
static void graphics_demo(void) {
    vga_set_mode_13h();
    for (int y = 80; y < 120; y++) {
        for (int x = 100; x < 220; x++) {
            vga_put_pixel(x, y, 0xFF);        /* 0xFF = white in the 3-3-2 palette */
        }
    }
    keyboard_read();                          /* any key returns to text mode */
    vga_set_mode_text();
    console_clear();
    print("Back in text mode\n> ");
}
void kernel_main(ut32 magic, ut32 mbi) {
    (void)mbi;
    vga_init();                              
    console_clear();
    print("Radix kernel\n");
    if (magic != MULTIBOOT_MAGIC) {
        print("warning: not booted by a multiboot loader\n");
    }
    gdt_init();
    idt_init();
    pic_remap();
    keyboard_init();
    __asm__ volatile ("sti");
    print("Type something. F1 = graphics demo.\n> ");
    for (;;) {
        int key = keyboard_read();
        if (key == KEY_F1) {
            graphics_demo();
        } else if (key < 0x100) {
            console_putc((chr)key);
            if (key == '\n') print("> ");
        }
    }
}
