#include "hid_driver.h"
#include "keymap.h"
#include "usb_device.h"
#include "usbd_hid.h"
#include "main.h"
#include <string.h>



extern USBD_HandleTypeDef hUsbDeviceFS;

void hid_send_key(uint8_t modifier, uint8_t keycode) {
    HID_KeyReport_t report = {0};
    report.modifier = modifier;
    report.keycode[0] = keycode;
    USBD_HID_SendReport(&hUsbDeviceFS, (uint8_t*)&report, 8);  // MUST be 8
    HAL_Delay(20);
    memset(&report, 0, 8);
    USBD_HID_SendReport(&hUsbDeviceFS, (uint8_t*)&report, 8);  // MUST be 8
    HAL_Delay(30);
}

void hid_type_string(const char *str) {
  while (*str) {
    KeyMap_t k = get_key(*str);
    hid_send_key(k.modifier, k.keycode);
    str++;
  }
}
