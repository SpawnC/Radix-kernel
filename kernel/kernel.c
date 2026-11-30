//kernel.c - Radix kernel entry point
//15.03.2026
#include "usr/typec.h"
#include "drivers/vga/vga.h"
extern void vga_set_mode_13h(void);
extern void vga_set_mode_text(void);
extern void vga_put_pixel(int x, int y, ut8 color);
static ut8 wait_key(void) {
    ut8 scancode;
    do {
        __asm__ volatile ("inb $0x60, %0" : "=a"(scancode));
    } while (scancode & 0x80);
    return scancode;
}
void kernel_main(void) {
    vga_init();
    vga_set_mode_13h();
    //demo
    for (int y = 80; y < 120; y++) {
        for (int x = 120; x < 200; x++) {
            vga_put_pixel(x, y, 0x0F);
        }
    }
    wait_key();
    vga_set_mode_text();
    chr* vm = (chr*)0xb8000;
    cstchr* hfk = "Hello from kernel!";
    int i = 0;
    while (hfk[i] != '\0') {
        vm[i * 2] = hfk[i];
        vm[i * 2 + 1] = 0x02;
        i++;
    }
    while (1) {
        __asm__ volatile ("hlt");
    }
}
