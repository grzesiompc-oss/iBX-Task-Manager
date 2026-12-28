#include "tray.h"
#include <string.h>
typedef struct {DWORD cbSize,major,minor,build,platform;} IbxShellVersion;
typedef LONG (WINAPI *IbxShellVersionProc)(IbxShellVersion*);
static int supported(IbxTray *t)
{
    HMODULE shell;IbxShellVersionProc version;IbxShellVersion v;
    if(t->shell_checked)return t->shell_info;t->shell_checked=1;
    shell=GetModuleHandleA("SHELL32.DLL");if(!shell)return 0;
    version=(IbxShellVersionProc)GetProcAddress(shell,"DllGetVersion");if(!version)return 0;
    memset(&v,0,sizeof(v));v.cbSize=sizeof(v);
    if(version(&v)!=0 || v.cbSize!=sizeof(v) || v.major<5 || v.platform!=1)return 0;
    t->shell_major=v.major;t->shell_minor=v.minor;t->shell_info=1;return 1;
}
int ibx_tray_balloon(IbxTray *t,unsigned event)
{
    static const char *text[]={"Hej! Jestem tu :)","Hej! System gotowy do pracy :)","Nadal pracuję w tle :)"};
    IbxNotifyV2 n;unsigned i;
    if(event>=3 || !t->balloons || !ibx_tray_present(t))return 0;
    if(!supported(t))return 0;
    for(i=0;i<3 && !t->item[i].added;++i) {}if(i==3)return 0;
    memset(&n,0,sizeof(n));n.cbSize=sizeof(n);n.hWnd=t->owner;n.uID=i+1;n.uFlags=0x10;
    lstrcpyA(n.szInfo,text[event]);lstrcpyA(n.szInfoTitle,"iBX Task Manager");n.dwInfoFlags=1;n.uTimeout=10000;
    if(!Shell_NotifyIconA(NIM_MODIFY,(PNOTIFYICONDATAA)&n)) {++t->balloons_failed;return 0;}
    ++t->balloons_sent;return 1;
}
