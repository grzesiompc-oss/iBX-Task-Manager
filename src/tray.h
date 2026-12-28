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
/* Shell 5.0 V2 prefix; V1 icon calls are unchanged. SDK offsets are checked separately. */
typedef struct {
    DWORD cbSize;HWND hWnd;UINT uID,uFlags,uCallbackMessage;HICON hIcon;
    CHAR szTip[128];DWORD dwState,dwStateMask;CHAR szInfo[256];UINT uTimeout;
    CHAR szInfoTitle[64];DWORD dwInfoFlags;
} IbxNotifyV2;
typedef struct { HICON icon; unsigned level; COLORREF color; char tip[64]; int added; } IbxTrayItem;
typedef struct {
    HWND owner;
    UINT taskbar_created;
    unsigned enabled;
    int cpu_strict;
    COLORREF colors[3];
    IbxTrayItem item[3];
    unsigned adds, modifies, deletes, creates, destroys, failures, last_failure;
    int balloons,shell_checked,shell_info;DWORD shell_major,shell_minor;
    unsigned balloons_sent,balloons_failed;
} IbxTray;
void ibx_tray_init(IbxTray *t, HWND owner);
void ibx_tray_update(IbxTray *t, const IbxPoint *p, int paused);
void ibx_tray_recreate(IbxTray *t, const IbxPoint *p, int paused);
int ibx_tray_present(const IbxTray *t);
void ibx_tray_close(IbxTray *t);
int ibx_tray_balloon(IbxTray *t,unsigned event);
#endif
