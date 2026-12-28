#ifndef IBX_SETTINGS_H
#define IBX_SETTINGS_H
#include <windows.h>
#include "config.h"
#define IBX_SETTINGS_COUNT 10
#define IBX_SETTINGS_KEY "Software\\GrzesioMPC\\iBX Task Manager"
typedef struct {
    DWORD value[IBX_SETTINGS_COUNT];
    DWORD load_error,save_error,invalid_mask,loaded_mask,unsaved_mask;
    unsigned reads,writes,save_index;int loaded,save_attempted;
} IbxSettings;
void ibx_settings_load(IbxSettings *s);
int ibx_settings_set(IbxSettings *s,unsigned index,DWORD value);
const char *ibx_settings_name(unsigned index);
#endif
