#ifndef IBX_TRAY_MENU_H
#define IBX_TRAY_MENU_H
#include <windows.h>
#define TRAY_RATE0 170
#define TRAY_RATE1 171
#define TRAY_RATE2 172
#define TRAY_RATE3 173
extern const DWORD ibx_tray_rates[4];
HMENU ibx_tray_rate_menu(DWORD current);
void ibx_tray_rate_check(HMENU menu,DWORD current);
#endif
