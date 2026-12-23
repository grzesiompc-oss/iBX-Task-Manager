#ifndef IBX_SWAPCONFIG_H
#define IBX_SWAPCONFIG_H
#include <windows.h>
#include "config.h"
enum {IBX_SC_NOT_READ,IBX_SC_LIMIT,IBX_SC_AUTO_MISSING,IBX_SC_PATH,IBX_SC_OPEN,IBX_SC_READ,IBX_SC_SIZE,IBX_SC_NUL,IBX_SC_LINE,IBX_SC_DUPLICATE,IBX_SC_VALUE_LONG,IBX_SC_PAGING,IBX_SC_PROFILE_LONG,IBX_SC_MISMATCH,IBX_SC_INVALID,IBX_SC_CLOSE};
typedef struct {
    DWORD kib,error,api_error;int state;unsigned reason;
    char raw[64],path[MAX_PATH];
} IbxSwapConfig;
const char *ibx_swapconfig_reason(unsigned reason);
/* 0=N/D; 1=jawne maksimum; 2=brak klucza (automatyczna). */
int ibx_swapconfig_number(const char *text,DWORD *value);
void ibx_swapconfig_read(IbxSwapConfig *s);
void ibx_swapconfig_text(const IbxSwapConfig *s,char *out);
#endif
