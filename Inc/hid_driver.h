#ifndef HID_DRIVER_H
#define HID_DRIVER_H

#include "keymap.h"
#include <stdint.h>

void hid_send_key(uint8_t modifier, uint8_t keycode);
void hid_type_string(const char *str);
void hid_release(void);
void hid_type_char(char c);

#endif
