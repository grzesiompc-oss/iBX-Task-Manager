#include "graphics.h"
#include "core.h"
#include <string.h>
#include <stdint.h>
/* Lokalny uklad DISPLAY_DEVICEA (Win98); brak obowiazkowego importu API. */
typedef struct {DWORD cb;char name[32],description[128];DWORD flags;char id[128],key[128];} Display;
typedef BOOL (WINAPI *EnumDisplay)(const char*,DWORD,Display*,DWORD);
void ibx_graphics_read(IbxGraphics *g)
{
    HMODULE user;EnumDisplay enumerate;Display d;unsigned i;HKEY key;DWORD type,size;LONG rc;
    if(g->ready)return;memset(g,0,sizeof(*g));g->ready=1;++g->scans;
    ibx_copy(g->reason,"Brak potwierdzonego odczytu Windows",sizeof(g->reason));
    user=GetModuleHandleA("USER32.DLL");enumerate=user?(EnumDisplay)GetProcAddress(user,"EnumDisplayDevicesA"):NULL;
    if(!enumerate) {g->error=ERROR_PROC_NOT_FOUND;return;}
    for(i=0;i<16;++i) {
        memset(&d,0,sizeof(d));d.cb=sizeof(d);
        if(!enumerate(NULL,i,&d,0))break;
        if((d.flags&5)!=5)continue; /* aktywne + primary, bez zgadywania po PnP */
        if(!memchr(d.description,0,sizeof(d.description)) || !memchr(d.id,0,sizeof(d.id)) || !memchr(d.key,0,sizeof(d.key))) {g->error=ERROR_INVALID_DATA;return;}
        ibx_copy(g->model,d.description,sizeof(g->model));ibx_copy(g->device,d.id,sizeof(g->device));
        /* Producent tylko z identyfikatora PCI aktywnego adaptera. */
        if(strstr(d.id,"VEN_10DE") || strstr(d.id,"ven_10de")) {g->nvidia=1;ibx_copy(g->vendor,"NVIDIA",sizeof(g->vendor));}
        else if(strstr(d.id,"VEN_1002") || strstr(d.id,"ven_1002"))ibx_copy(g->vendor,"ATI",sizeof(g->vendor));
        else if(strstr(d.id,"VEN_8086") || strstr(d.id,"ven_8086"))ibx_copy(g->vendor,"Intel",sizeof(g->vendor));
        else if(strstr(d.id,"VEN_102B") || strstr(d.id,"ven_102b"))ibx_copy(g->vendor,"Matrox",sizeof(g->vendor));
        else if(strstr(d.id,"VEN_5333") || strstr(d.id,"ven_5333"))ibx_copy(g->vendor,"S3",sizeof(g->vendor));
        if(!strncmp(d.key,"\\Registry\\Machine\\",18)) {
            rc=RegOpenKeyExA(HKEY_LOCAL_MACHINE,d.key+18,0,KEY_READ,&key);
            if(rc==ERROR_SUCCESS) {
                type=0;size=sizeof(g->driver);
                rc=RegQueryValueExA(key,"DriverVersion",NULL,&type,(BYTE*)g->driver,&size);
                if(rc || type!=REG_SZ || !size || size>sizeof(g->driver) || g->driver[size-1])g->driver[0]=0;
                RegCloseKey(key);
            }
        }
        break;
    }
    if(!g->model[0]) {ibx_copy(g->reason,"Brak aktywnego glownego adaptera / API",sizeof(g->reason));return;}
    ibx_copy(g->reason,"Reczny odczyt Windows: aktywny glowny adapter; cache sesji",sizeof(g->reason));
}
