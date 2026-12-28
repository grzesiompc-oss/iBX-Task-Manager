#include "launch.h"
#include <string.h>
int ibx_launch_autostart_flag(const char *p)
{
    char arg[16];unsigned n=0,w;int quote=0;
    if(!p)return 0;while(*p==' '||*p=='\t')++p;
    if(*p=='"') {quote=1;++p;}
    while(*p) {
        w=(BYTE)*p>=128 && IsDBCSLeadByte((BYTE)*p)?2:1;if(w==2) {if(!p[1])return 0;p+=2;continue;}
        if(quote && *p=='"') {++p;quote=0;break;}if(!quote && (*p==' '||*p=='\t'))break;++p;
    }
    if(quote || (*p && *p!=' ' && *p!='\t'))return 0;
    while(*p==' '||*p=='\t')++p;
    while(*p && *p!=' ' && *p!='\t') {if(n+1>=sizeof(arg))return 0;arg[n++]=*p++;}arg[n]=0;
    while(*p==' '||*p=='\t')++p;return !*p && !lstrcmpiA(arg,"/autostart");
}
int ibx_instance_begin(HANDLE *mutex,UINT *message)
{
    DWORD error;HWND previous;
    *mutex=NULL;*message=0;SetLastError(0);
    *mutex=CreateMutexA(NULL,FALSE,"iBX_Task_Manager_GrzesioMPC_Common");error=GetLastError();
    if(!*mutex)return -1;
    *message=RegisterWindowMessageA("iBX_Task_Manager_Restore");
    if(!*message) {CloseHandle(*mutex);*mutex=NULL;return -1;}
    if(error==ERROR_ALREADY_EXISTS) {
        previous=FindWindowA("IBXTM01",NULL);if(previous)PostMessageA(previous,*message,0,0);
        CloseHandle(*mutex);*mutex=NULL;return 0;
    }
    return 1;
}
