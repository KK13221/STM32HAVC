#ifndef LANG_PACK_H
#define LANG_PACK_H

#include <stdint.h>

typedef enum {
    LANG_ENGLISH = 0,
    LANG_SPANISH,
    LANG_FRENCH,
    LANG_COUNT
} Language_t;

typedef enum {
    STR_LOGIN_TITLE,
    STR_USERNAME,
    STR_PASSWORD,
    STR_LOGIN_BTN,
    STR_HVAC_DASHBOARD,
    STR_TEMP,
    STR_FAN_SPEED,
    STR_MODE,
    STR_COUNT
} StringID_t;

/* Get String by ID and current language */
const char* Lang_GetString(Language_t lang, StringID_t str_id);

#endif /* LANG_PACK_H */
