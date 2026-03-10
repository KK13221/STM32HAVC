#ifndef UI_APP_H
#define UI_APP_H

#include "main.h"

#define PAGE_LOGIN      0x0000
#define PAGE_DASHBOARD  0x0001

/* VP Addresses for UI components */
#define VP_LOGIN_TITLE      0x1000
#define VP_USERNAME         0x1010
#define VP_PASSWORD         0x1020
#define VP_LOGIN_BTN        0x1030

#define VP_DASH_TITLE       0x2000
#define VP_TEMP_LABEL       0x2010
#define VP_TEMP_VAL         0x2020
#define VP_FAN_LABEL        0x2030
#define VP_FAN_VAL          0x2040
#define VP_MODE_LABEL       0x2050
#define VP_MODE_VAL         0x2060
#define VP_LANG_SEL         0x2070

typedef struct {
    int8_t temperature;
    uint8_t fan_speed;
    uint8_t mode; /* 0: Auto, 1: Cool, 2: Heat */
} HVAC_State_t;

/* Initialize UI */
void UI_Init(void);

/* Update labels based on language */
void UI_UpdateLanguageStrings(void);

/* Handle events coming from DWIN display */
void UI_HandleEvent(uint16_t vp_addr, uint16_t value);

#endif /* UI_APP_H */
