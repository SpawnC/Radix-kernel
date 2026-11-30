//vga.c
#include "vga.h"
#include "usr/typec.h"
static inline void outb(ut16 port, ut8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline ut8 inb(ut16 port) {
    ut8 result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}
int vga_init(void) {
    volatile ut16* text_mem = (volatile ut16*)0xB8000;
    text_mem[0] = 0x0720; 
    return 0;
}
void vga_set_mode_13h(void)
{
    __asm__ volatile ("cli");
    outb(0x3C2, 0x63);
    outb(0x3C4, 0x00);
    outb(0x3C5, 0x01);
    outb(0x3C4, 0x01);
    outb(0x3C5, 0x01);
    outb(0x3C4, 0x02);
    outb(0x3C5, 0x0F);
    outb(0x3C4, 0x03);
    outb(0x3C5, 0x00);
    outb(0x3C4, 0x04);
    outb(0x3C5, 0x0E);
    outb(0x3C4, 0x00);
    outb(0x3C5, 0x03);
    outb(0x3D4, 0x11);
    outb(0x3D5, 0x0E);
    const unsigned char crtc[] = {
        0x5F, 0x4F, 0x50, 0x82,
        0x54, 0x80, 0xBF, 0x1F,
        0x00, 0x41, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x9C, 0x8E, 0x8F, 0x28,
        0x40, 0x96, 0xB9, 0xA3,
        0xFF
    };
    for (unsigned char i = 0; i < 25; i++) {
        outb(0x3D4, i);
        outb(0x3D5, crtc[i]);
    }
    const unsigned char gc[] = {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x40, 0x05, 0x0F,
        0xFF
    };

    for (unsigned char i = 0; i < 9; i++) {
        outb(0x3CE, i);
        outb(0x3CF, gc[i]);
    }
    const unsigned char ac[] = {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B,
        0x0C, 0x0D, 0x0E, 0x0F,
        0x41, 0x00, 0x0F, 0x00,
        0x00
    };
    for (unsigned char i = 0; i < 21; i++) {
        inb(0x3DA);
        outb(0x3C0, i);
        outb(0x3C0, ac[i]);
    }
    inb(0x3DA);
    outb(0x3C0, 0x20);
    outb(0x3C8, 0);
    for (unsigned short i = 0; i < 256; i++) {
        outb(0x3C9, ((i >> 5) & 7) * 9);
        outb(0x3C9, ((i >> 2) & 7) * 9);
        outb(0x3C9, (i & 3) * 21);
    }
    volatile unsigned char *vram =
        (volatile unsigned char *)0xA0000;

    for (unsigned int i = 0; i < 64000; i++) {
        vram[i] = 0;
    }
    __asm__ volatile ("sti");
}
void vga_put_pixel(int x, int y, ut8 color) {
    if (x < 0 || x >= 320 || y < 0 || y >= 200) return;
    ut8* fb = (ut8*)VGA_FRAMEBUFFER;
    fb[y * 320 + x] = color;
}
ut8 vga_get_pixel(int x, int y) {
    if (x < 0 || x >= 320 || y < 0 || y >= 200) return 0;
    ut8* fb = (ut8*)VGA_FRAMEBUFFER;
    return fb[y * 320 + x];
}
void vga_set_palette(ut8 index, ut8 r, ut8 g, ut8 b) {
    outb(0x3C8, index);
    outb(0x3C9, r >> 2); 
    outb(0x3C9, g >> 2);
    outb(0x3C9, b >> 2);
}
void vga_set_mode_text(void) {
    __asm__ volatile ("cli");
    outb(0x3C2, 0x67);
    outb(0x3C4, 0x00);
    outb(0x3C5, 0x01);  
    outb(0x3C4, 0x01);
    outb(0x3C5, 0x00);  
    outb(0x3C4, 0x02);
    outb(0x3C5, 0x03);  
    outb(0x3C4, 0x03);
    outb(0x3C5, 0x00);  
    outb(0x3C4, 0x04);
    outb(0x3C5, 0x02);  
    outb(0x3C4, 0x00);
    outb(0x3C5, 0x03);  
    outb(0x3D4, 0x11);
    outb(0x3D5, 0x0E);  
    const unsigned char crtc[] = {
        0x5F, 0x4F, 0x50, 0x82,
        0x55, 0x81, 0xBF, 0x1F,
        0x00, 0x4F, 0x0D, 0x0E,
        0x00, 0x00, 0x00, 0x00,
        0x9C, 0x8E, 0x8F, 0x28,
        0x1F, 0x96, 0xB9, 0xA3,
        0xFF
    };
    for (unsigned char i = 0; i < 25; i++) {
        outb(0x3D4, i);
        outb(0x3D5, crtc[i]);
    }
    const unsigned char gc[] = {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x10, 0x0E, 0x00,
        0xFF
    };
    for (unsigned char i = 0; i < 9; i++) {
        outb(0x3CE, i);
        outb(0x3CF, gc[i]);
    }
    const unsigned char ac[] = {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B,
        0x0C, 0x0D, 0x0E, 0x0F,
        0x41, 0x00, 0x0F, 0x00,
        0x00
    };
    for (unsigned char i = 0; i < 21; i++) {
        inb(0x3DA);
        outb(0x3C0, i);
        outb(0x3C0, ac[i]);
    }
    inb(0x3DA);
    outb(0x3C0, 0x20); 
    volatile unsigned short *text_mem = (volatile unsigned short *)0xB8000;
    for (int i = 0; i < 80 * 25; i++) {
        text_mem[i] = 0x0720;  
    }
    __asm__ volatile ("sti");
}
