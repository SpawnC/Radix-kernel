#ifndef PRINT_H
#define PRINT_H
#include "usr/typec.h"
void console_clear(void);
void console_putc(chr c);
void print(const char* ptr);
void print_hex(ut32 value);
#endif
