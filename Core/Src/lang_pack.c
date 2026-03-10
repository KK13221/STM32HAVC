#include "lang_pack.h"

static const char* english_strings[STR_COUNT] = {
    "HVAC System Login",
    "Username:",
    "Password:",
    "Login",
    "HVAC Dashboard",
    "Temperature (C):",
    "Fan Speed:",
    "Mode:"
};

static const char* spanish_strings[STR_COUNT] = {
    "Inicio de sistema HVAC",
    "Usuario:",
    "Contraseña:",
    "Entrar",
    "Panel de Control HVAC",
    "Temperatura (C):",
    "Ventilador:",
    "Modo:"
};

static const char* french_strings[STR_COUNT] = {
    "Connexion système HVAC",
    "Nom d'utilisateur:",
    "Mot de passe:",
    "Connexion",
    "Tableau de bord HVAC",
    "Température (C):",
    "Vitesse ventilo:",
    "Mode:"
};

const char* Lang_GetString(Language_t lang, StringID_t str_id) {
    if (str_id >= STR_COUNT) return "";
    
    switch (lang) {
        case LANG_ENGLISH: return english_strings[str_id];
        case LANG_SPANISH: return spanish_strings[str_id];
        case LANG_FRENCH:  return french_strings[str_id];
        default:           return english_strings[str_id];
    }
}
