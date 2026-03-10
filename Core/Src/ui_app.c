#include "ui_app.h"
#include "dwin_driver.h"
#include "lang_pack.h"
#include <stdio.h>
#include <string.h>

static Language_t current_lang = LANG_ENGLISH;
static HVAC_State_t hvac = {22, 1, 0}; /* 22C, Fan 1, Auto */

static void UpdateDashboard(void) {
    uint8_t temp_buf[2] = {0, hvac.temperature};
    DWIN_WriteVP(VP_TEMP_VAL, temp_buf, 2);
    
    uint8_t fan_buf[2] = {0, hvac.fan_speed};
    DWIN_WriteVP(VP_FAN_VAL, fan_buf, 2);
    
    uint8_t mode_buf[2] = {0, hvac.mode};
    DWIN_WriteVP(VP_MODE_VAL, mode_buf, 2);
}

void UI_Init(void) {
    /* Set initial language and strings */
    current_lang = LANG_ENGLISH;
    UI_UpdateLanguageStrings();
    UpdateDashboard();
    
    /* Show Login Page Initially */
    DWIN_ChangePage(PAGE_LOGIN);
}

void UI_UpdateLanguageStrings(void) {
    /* Update Login Page */
    DWIN_WriteText(VP_LOGIN_TITLE, Lang_GetString(current_lang, STR_LOGIN_TITLE));
    DWIN_WriteText(VP_USERNAME, Lang_GetString(current_lang, STR_USERNAME));
    DWIN_WriteText(VP_PASSWORD, Lang_GetString(current_lang, STR_PASSWORD));
    DWIN_WriteText(VP_LOGIN_BTN, Lang_GetString(current_lang, STR_LOGIN_BTN));
    
    /* Update Dashboard */
    DWIN_WriteText(VP_DASH_TITLE, Lang_GetString(current_lang, STR_HVAC_DASHBOARD));
    DWIN_WriteText(VP_TEMP_LABEL, Lang_GetString(current_lang, STR_TEMP));
    DWIN_WriteText(VP_FAN_LABEL, Lang_GetString(current_lang, STR_FAN_SPEED));
    DWIN_WriteText(VP_MODE_LABEL, Lang_GetString(current_lang, STR_MODE));
}

void UI_HandleEvent(uint16_t vp_addr, uint16_t value) {
    switch (vp_addr) {
        case VP_LOGIN_BTN:
            /* Assume value 1 is button press */
            if (value == 1) {
                DWIN_ChangePage(PAGE_DASHBOARD);
            }
            break;
            
        case VP_TEMP_VAL:
            hvac.temperature = (int8_t)value;
            break;
            
        case VP_FAN_VAL:
            hvac.fan_speed = (uint8_t)value;
            break;
            
        case VP_MODE_VAL:
            hvac.mode = (uint8_t)value;
            break;
            
        case VP_LANG_SEL:
            current_lang = (Language_t)value;
            if (current_lang >= LANG_COUNT) current_lang = LANG_ENGLISH;
            UI_UpdateLanguageStrings();
            break;
            
        default:
            break;
    }
}
