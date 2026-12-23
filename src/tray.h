#ifndef IBX_TRAY_H
#define IBX_TRAY_H
#include <windows.h>
#include <shellapi.h>
#include "core.h"
#define IBX_TRAY_MESSAGE (WM_APP+10)
/* Powłoka 4.x: dokładnie struktura V1 z tooltipem 64 B. */
typedef struct {
    DWORD cbSize; HWND hWnd; UINT uID,uFlags,uCallbackMessage;
    HICON hIcon; CHAR szTip[64];
} IbxNotifyV1;
typedef struct { HICON icon; unsigned level; COLORREF color; char tip[64]; int added; } IbxTrayItem;
typedef struct {
    HWND owner;
    UINT taskbar_created;
    unsigned enabled;
    int cpu_strict;
    COLORREF colors[3];
    IbxTrayItem item[3];
    unsigned adds, modifies, deletes, creates, destroys, failures, last_failure;
} IbxTray;
void ibx_tray_init(IbxTray *t, HWND owner);
void ibx_tray_update(IbxTray *t, const IbxPoint *p, int paused);
void ibx_tray_recreate(IbxTray *t, const IbxPoint *p, int paused);
int ibx_tray_present(const IbxTray *t);
void ibx_tray_close(IbxTray *t);
#endif
