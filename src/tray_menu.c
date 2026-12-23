#include "tray_menu.h"
const DWORD ibx_tray_rates[]={1000,2000,5000,10000};
void ibx_tray_rate_check(HMENU menu,DWORD current)
{
    unsigned i;if(!menu)return;for(i=0;i<4;++i)CheckMenuItem(menu,TRAY_RATE0+i,MF_BYCOMMAND|(current==ibx_tray_rates[i]?MF_CHECKED:MF_UNCHECKED));
}
HMENU ibx_tray_rate_menu(DWORD current)
{
    HMENU menu;unsigned i;static const char *names[]={"1000 ms","2000 ms","5000 ms","10000 ms"};
    menu=CreatePopupMenu();if(!menu)return NULL;
    for(i=0;i<4;++i)if(!AppendMenuA(menu,MF_STRING,TRAY_RATE0+i,names[i])) {DestroyMenu(menu);return NULL;}
    ibx_tray_rate_check(menu,current);return menu;
}
