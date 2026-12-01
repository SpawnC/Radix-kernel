// print.c
#include "plug/print.h"
#include "plug/io.h"
#define COLS  80
#define ROWS  25
#define COLOR 0x02
static volatile ut16* const video = (volatile ut16*)0xB8000;
static ut32 x = 0, y = 0;

static inline ut16 cell(chr c) {
    return (ut16)((COLOR << 8) | (ut8)c);
}
static void update_cursor(void) {
    ut16 pos = (ut16)(y * COLS + x);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (ut8)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (ut8)(pos >> 8));
}
static void scroll(void) {
    for (ut32 i = 0; i < (ROWS - 1) * COLS; i++) {
        video[i] = video[i + COLS];
    }
    for (ut32 j = 0; j < COLS; j++) {
        video[(ROWS - 1) * COLS + j] = cell(' ');
    }
    y = ROWS - 1;
}
static void newline(void) {
    x = 0;
    y++;
    if (y >= ROWS) scroll();
}
static void put(chr c) {
    switch (c) {
    case '\n':
        newline();
        break;
    case '\r':
        x = 0;
        break;
    case '\b':
        if (x > 0) {
            x--;
            video[y * COLS + x] = cell(' ');
        }
        break;
    case '\t':
        x = (x + 8) & ~7u;
        if (x >= COLS) newline();
        break;
    default:
        video[y * COLS + x] = cell(c);
        if (++x >= COLS) newline();
        break;
    }
}
void console_clear(void) {
    for (ut32 i = 0; i < COLS * ROWS; i++) video[i] = cell(' ');
    x = 0;
    y = 0;
    update_cursor();
}
void console_putc(chr c) {
    put(c);
    update_cursor();
}
void print(const char* ptr) {
    if (!ptr) return;
    while (*ptr) put(*ptr++);
    update_cursor();
}
void print_hex(ut32 value) {
    static const char digits[] = "0123456789ABCDEF";
    char buf[11];
    buf[0] = '0';
    buf[1] = 'x';
    for (int i = 0; i < 8; i++) {
        buf[2 + i] = digits[(value >> (28 - 4 * i)) & 0xF];
    }
    buf[10] = '\0';
    print(buf);
}
