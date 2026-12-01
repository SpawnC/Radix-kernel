//vga.c 
#include "vga.h"
#include "usr/typec.h"
#include "plug/io.h"
#define FONT_SIZE 8192            
static ut8 saved_font[FONT_SIZE];
static ut8 saved_palette[768];
static void seq_write(ut8 index, ut8 value) {
    outb(0x3C4, index);
    outb(0x3C5, value);
}
static void gc_write(ut8 index, ut8 value) {
    outb(0x3CE, index);
    outb(0x3CF, value);
}
static void font_access_begin(void) {
    seq_write(0x00, 0x01);        
    seq_write(0x02, 0x04);        
    seq_write(0x04, 0x07);        
    seq_write(0x00, 0x03);       
    gc_write(0x04, 0x02);         
    gc_write(0x05, 0x00);         
    gc_write(0x06, 0x04);        
}
static void font_access_end(void) {
    seq_write(0x00, 0x01);
    seq_write(0x02, 0x03);
    seq_write(0x04, 0x02);
    seq_write(0x00, 0x03);
    gc_write(0x04, 0x00);
    gc_write(0x05, 0x10);
    gc_write(0x06, 0x0E);
}
static void save_font(void) {
    volatile ut8* src = (volatile ut8*)0xA0000;
    font_access_begin();
    for (int i = 0; i < FONT_SIZE; i++) saved_font[i] = src[i];
    font_access_end();
}
static void restore_font(void) {
    volatile ut8* dst = (volatile ut8*)0xA0000;
    font_access_begin();
    for (int i = 0; i < FONT_SIZE; i++) dst[i] = saved_font[i];
    font_access_end();
}
static void save_palette(void) {
    outb(0x3C7, 0);
    for (int i = 0; i < 768; i++) saved_palette[i] = inb(0x3C9);
}
static void restore_palette(void) {
    outb(0x3C8, 0);
    for (int i = 0; i < 768; i++) outb(0x3C9, saved_palette[i]);
}
int vga_init(void) {
    save_font();
    save_palette();
    return 0;
}
void vga_set_mode_13h(void) {
    ut32 flags = irq_save();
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
    volatile unsigned char* vram = (volatile unsigned char*)0xA0000;
    for (unsigned int i = 0; i < 64000; i++) {
        vram[i] = 0;
    }
    irq_restore(flags);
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
void vga_wait_vsync(void) {
    while (inb(VGA_IO_INPUT_STATUS) & 8) { }
    while (!(inb(VGA_IO_INPUT_STATUS) & 8)) { }
}
void vga_set_mode_text(void) {
    ut32 flags = irq_save();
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
        0x04, 0x05, 0x14, 0x07,
        0x38, 0x39, 0x3A, 0x3B,
        0x3C, 0x3D, 0x3E, 0x3F,
        0x0C, 0x00, 0x0F, 0x08,
        0x00
    };
    for (unsigned char i = 0; i < 21; i++) {
        inb(0x3DA);
        outb(0x3C0, i);
        outb(0x3C0, ac[i]);
    }
    inb(0x3DA);
    outb(0x3C0, 0x20);
    restore_font();      
    restore_palette();   
    volatile unsigned short* text_mem = (volatile unsigned short*)0xB8000;
    for (int i = 0; i < 80 * 25; i++) {
        text_mem[i] = 0x0720;
    }
    irq_restore(flags);
}
