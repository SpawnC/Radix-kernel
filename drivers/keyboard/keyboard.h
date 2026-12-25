#ifndef KEYBOARD_H
#define KEYBOARD_H
#define KEY_F1  0x101
#define KEY_F2  0x102
#define KEY_F3  0x103
#define KEY_F4  0x104
#define KEY_F5  0x105
#define KEY_F6  0x106
#define KEY_F7  0x107
#define KEY_F8  0x108
#define KEY_F9  0x109
#define KEY_F10 0x10A
void keyboard_init(void);
int  keyboard_poll(void);
int  keyboard_read(void);
#endif
