#ifndef IBX_STARTUP_H
#define IBX_STARTUP_H
#include <windows.h>
#include "config.h"
#define IBX_STARTUP_MAX 64
#define IBX_STARTUP_RUN "Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define IBX_STARTUP_OWN "GrzesioMPC_iBXTM"
typedef struct {char name[256],command[1024],location[340];int disabled,protected_item;} IbxStartupItem;
enum {IBX_OWN_NOT_READ,IBX_OWN_MATCH,IBX_OWN_NO_KEY,IBX_OWN_NO_VALUE,IBX_OWN_CONFLICT,IBX_OWN_TYPE,IBX_OWN_DATA,IBX_OWN_API,IBX_OWN_EXE};
typedef struct {
    IbxStartupItem *items;unsigned count,omitted,scans,errors;DWORD error,own_error,op_error;
    unsigned own_reason;
    int own_state,last_ok;char own_command[264];const char *last_phase;
} IbxStartup;
const char *ibx_startup_own_reason(unsigned reason);
void ibx_startup_scan(IbxStartup *s);
void ibx_startup_close(IbxStartup *s);
void ibx_startup_own_read(IbxStartup *s);
int ibx_startup_own_set(IbxStartup *s,int enable);
const char *ibx_startup_state(const IbxStartupItem *i);
#endif
