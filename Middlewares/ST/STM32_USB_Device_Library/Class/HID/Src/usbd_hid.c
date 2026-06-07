#include "usbd_hid.h"
#include "usbd_ctlreq.h"

static uint8_t USBD_HID_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_HID_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_HID_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req);
static uint8_t USBD_HID_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t *USBD_HID_GetHSCfgDesc(uint16_t *length);
static uint8_t *USBD_HID_GetFSCfgDesc(uint16_t *length);
static uint8_t *USBD_HID_GetOtherSpeedCfgDesc(uint16_t *length);
static uint8_t *USBD_HID_GetDeviceQualifierDesc(uint16_t *length);

USBD_ClassTypeDef USBD_HID = {
    USBD_HID_Init,
    USBD_HID_DeInit,
    USBD_HID_Setup,
    NULL,
    NULL,
    USBD_HID_DataIn,
    NULL,
    NULL,
    NULL,
    NULL,
    USBD_HID_GetHSCfgDesc,
    USBD_HID_GetFSCfgDesc,
    USBD_HID_GetOtherSpeedCfgDesc,
    USBD_HID_GetDeviceQualifierDesc,
};

/* Configuration Descriptor */
__ALIGN_BEGIN static uint8_t USBD_HID_CfgDesc[USB_HID_CONFIG_DESC_SIZ] __ALIGN_END = {
    0x09, USB_DESC_TYPE_CONFIGURATION,
    USB_HID_CONFIG_DESC_SIZ, 0x00,
    0x01, 0x01, 0x00,
    0xA0, USBD_MAX_POWER,

    /* Interface */
    0x09, USB_DESC_TYPE_INTERFACE,
    0x00, 0x00, 0x01,
    0x03, 0x01, 0x01, 0x00,

    /* HID */
    0x09, HID_DESCRIPTOR_TYPE,
    0x11, 0x01,
    0x00, 0x01, 0x22,
    45, 0x00,

    /* Endpoint */
    0x07, USB_DESC_TYPE_ENDPOINT,
    HID_EPIN_ADDR,
    0x03,
    HID_EPIN_SIZE, 0x00,
    HID_FS_BINTERVAL,
};

/* HID Descriptor */
__ALIGN_BEGIN static uint8_t USBD_HID_Desc[USB_HID_DESC_SIZ] __ALIGN_END = {
    0x09, HID_DESCRIPTOR_TYPE,
    0x11, 0x01,
    0x00, 0x01, 0x22,
    45, 0x00,
};

/* WORKING KEYBOARD REPORT DESCRIPTOR - From QMK Project */
__ALIGN_BEGIN static uint8_t HID_ReportDesc[45] __ALIGN_END = {
    0x05, 0x01, 0x09, 0x06, 0xA1, 0x01,
    0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7,
    0x15, 0x00, 0x25, 0x01, 0x75, 0x01,
    0x95, 0x08, 0x81, 0x02, 0x95, 0x01,
    0x75, 0x08, 0x81, 0x01, 0x95, 0x06,
    0x75, 0x08, 0x15, 0x00, 0x25, 0x65,
    0x05, 0x07, 0x19, 0x00, 0x29, 0x65,
    0x81, 0x00, 0xC0
};

static uint8_t HIDInEpAdd = HID_EPIN_ADDR;

static uint8_t USBD_HID_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {
    USBD_HID_HandleTypeDef *hhid;
    hhid = USBD_malloc(sizeof(USBD_HID_HandleTypeDef));
    if (hhid == NULL) return USBD_EMEM;

    pdev->pClassData = hhid;
    pdev->ep_in[HIDInEpAdd & 0xFU].bInterval = HID_FS_BINTERVAL;
    USBD_LL_OpenEP(pdev, HIDInEpAdd, USBD_EP_TYPE_INTR, HID_EPIN_SIZE);
    hhid->state = USBD_HID_IDLE;
    return USBD_OK;
}

static uint8_t USBD_HID_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx) {
    USBD_LL_CloseEP(pdev, HIDInEpAdd);
    if (pdev->pClassData) USBD_free(pdev->pClassData);
    return USBD_OK;
}

static uint8_t USBD_HID_Setup(USBD_HandleTypeDef *pdev, USBD_SetupReqTypedef *req) {
    USBD_HID_HandleTypeDef *hhid = pdev->pClassData;
    uint16_t len;
    uint8_t *pbuf;

    if (hhid == NULL) return USBD_FAIL;

    if ((req->bmRequest & USB_REQ_TYPE_MASK) == USB_REQ_TYPE_CLASS) {
        switch (req->bRequest) {
            case USBD_HID_REQ_SET_PROTOCOL:
                hhid->Protocol = req->wValue;
                break;
            case USBD_HID_REQ_GET_PROTOCOL:
                USBD_CtlSendData(pdev, (uint8_t*)&hhid->Protocol, 1);
                break;
            case USBD_HID_REQ_SET_IDLE:
                hhid->IdleState = (req->wValue >> 8);
                break;
            case USBD_HID_REQ_GET_IDLE:
                USBD_CtlSendData(pdev, (uint8_t*)&hhid->IdleState, 1);
                break;
            default:
                USBD_CtlError(pdev, req);
                return USBD_FAIL;
        }
    }
    else if ((req->bmRequest & USB_REQ_TYPE_MASK) == USB_REQ_TYPE_STANDARD) {
        if (req->bRequest == USB_REQ_GET_DESCRIPTOR) {
            if ((req->wValue >> 8) == HID_REPORT_DESC) {
                len = MIN(63, req->wLength);
                pbuf = HID_ReportDesc;
                USBD_CtlSendData(pdev, pbuf, len);
            }
            else if ((req->wValue >> 8) == HID_DESCRIPTOR_TYPE) {
                len = MIN(USB_HID_DESC_SIZ, req->wLength);
                pbuf = USBD_HID_Desc;
                USBD_CtlSendData(pdev, pbuf, len);
            }
            else return USBD_FAIL;
        }
    }
    return USBD_OK;
}

static uint8_t USBD_HID_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum) {
    USBD_HID_HandleTypeDef *hhid = pdev->pClassData;
    hhid->state = USBD_HID_IDLE;
    return USBD_OK;
}

uint8_t USBD_HID_SendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len) {
    USBD_HID_HandleTypeDef *hhid = pdev->pClassData;
    if (hhid == NULL || pdev->dev_state != USBD_STATE_CONFIGURED) return USBD_FAIL;
    if (hhid->state == USBD_HID_IDLE) {
        hhid->state = USBD_HID_BUSY;
        USBD_LL_Transmit(pdev, HIDInEpAdd, report, len);
    }
    return USBD_OK;
}

uint32_t USBD_HID_GetPollingInterval(USBD_HandleTypeDef *pdev) {
    return HID_FS_BINTERVAL;
}

static uint8_t *USBD_HID_GetFSCfgDesc(uint16_t *length) {
    *length = sizeof(USBD_HID_CfgDesc);
    return USBD_HID_CfgDesc;
}

static uint8_t *USBD_HID_GetHSCfgDesc(uint16_t *length) {
    *length = sizeof(USBD_HID_CfgDesc);
    return USBD_HID_CfgDesc;
}

static uint8_t *USBD_HID_GetOtherSpeedCfgDesc(uint16_t *length) {
    *length = sizeof(USBD_HID_CfgDesc);
    return USBD_HID_CfgDesc;
}

static uint8_t *USBD_HID_GetDeviceQualifierDesc(uint16_t *length) {
    static uint8_t qualifier[10] = {0};
    *length = 10;
    return qualifier;
}
