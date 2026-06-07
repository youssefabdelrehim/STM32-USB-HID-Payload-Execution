#ifndef KEYMAP_H
#define KEYMAP_H

#include <stdint.h>

/* Modifier key bitmask values */
#define MOD_NONE    0x00
#define MOD_LCTRL   0x01
#define MOD_LSHIFT  0x02
#define MOD_LALT    0x04
#define MOD_LGUI    0x08

/* Special key HID keycodes */
#define KEY_NONE    0x00
#define KEY_ENTER   0x28
#define KEY_ESC     0x29
#define KEY_BACKSP  0x2A
#define KEY_TAB     0x2B
#define KEY_SPACE   0x2C
#define KEY_d       0x07
#define KEY_f       0x09
#define KEY_R       0x15
#define KEY_D   0x07
#define KEY_F   0x09

typedef struct {
  uint8_t modifier;
  uint8_t keycode;
} KeyMap_t;

KeyMap_t get_key(char c);

#endif
