#ifndef __USB_HID_H
#define __USB_HID_H

#ifdef __cplusplus
extern "C" {
#endif

#include "usbd_ioreq.h"

#ifndef HID_EPIN_ADDR
#define HID_EPIN_ADDR      0x81U
#endif

#define HID_EPIN_SIZE                  0x08U
#define HID_MOUSE_REPORT_DESC_SIZE     45U
#define USB_HID_CONFIG_DESC_SIZ        34U
#define USB_HID_DESC_SIZ               9U

#define HID_DESCRIPTOR_TYPE            0x21U
#define HID_REPORT_DESC                0x22U

#define HID_FS_BINTERVAL               0x0AU

#define USBD_HID_REQ_SET_PROTOCOL      0x0BU
#define USBD_HID_REQ_GET_PROTOCOL      0x03U
#define USBD_HID_REQ_SET_IDLE          0x0AU
#define USBD_HID_REQ_GET_IDLE          0x02U

typedef struct {
    uint8_t modifier;
    uint8_t reserved;
    uint8_t keycode[6];
} HID_KeyReport_t;

typedef enum {
    USBD_HID_IDLE = 0,
    USBD_HID_BUSY,
} USBD_HID_StateTypeDef;

typedef struct {
    uint32_t Protocol;
    uint32_t IdleState;
    uint32_t AltSetting;
    USBD_HID_StateTypeDef state;
} USBD_HID_HandleTypeDef;

extern USBD_ClassTypeDef USBD_HID;
#define USBD_HID_CLASS &USBD_HID

uint8_t USBD_HID_SendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len);
uint32_t USBD_HID_GetPollingInterval(USBD_HandleTypeDef *pdev);

#ifdef __cplusplus
}
#endif

#endif
