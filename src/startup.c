/* Stage 7: cudze rekordy tylko do odczytu. Brak przenoszenia do Run-.
   Jedyny zapis autostartu: zarezerwowany wpis wlasny HKCU, po zgodzie GUI. */
#include "startup.h"
#include "settings.h"
#include <string.h>
static void failure(IbxStartup *s,LONG e) {++s->errors;s->error=(DWORD)e;}
static IbxStartupItem *append(IbxStartup *s)
{
    IbxStartupItem *i;if(s->count==IBX_STARTUP_MAX) {++s->omitted;return NULL;}
    i=&s->items[s->count++];memset(i,0,sizeof(*i));return i;
}
const char *ibx_startup_state(const IbxStartupItem *i)
{
    if(!strncmp(i->command,"N/D",3))return "N/D / tylko odczyt";
    if(i->protected_item)return i->disabled?"Wyłączony / chroniony":"Chroniony / tylko odczyt";
    return i->disabled?"Wyłączony / tylko odczyt":"Włączony / tylko odczyt";
}
static void registry(IbxStartup *s,HKEY hive,const char *prefix,const char *leaf,int disabled,int protect)
{
    HKEY key;char path[160],name[256];BYTE data[1024];DWORD index,n,bytes,type;LONG e;IbxStartupItem *i;
    lstrcpyA(path,"Software\\Microsoft\\Windows\\CurrentVersion\\");lstrcatA(path,leaf);
    e=RegOpenKeyExA(hive,path,0,KEY_QUERY_VALUE,&key);if(e==ERROR_FILE_NOT_FOUND)return;
    if(e) {failure(s,e);return;}
    for(index=0;index<4096;++index) {
        n=sizeof(name);bytes=sizeof(data);type=0;memset(name,0,sizeof(name));memset(data,0,sizeof(data));
        e=RegEnumValueA(key,index,name,&n,NULL,&type,data,&bytes);
        if(e==ERROR_NO_MORE_ITEMS)break;
        if(e) {failure(s,e);++s->omitted;continue;}
        if(n>=sizeof(name)) {failure(s,ERROR_MORE_DATA);++s->omitted;continue;}
        i=append(s);if(!i)continue;
        lstrcpyA(i->name,name);wsprintfA(i->location,"%s\\%s",prefix,path);i->disabled=disabled;i->protected_item=protect;
        if(type!=REG_SZ || !bytes || bytes>sizeof(data) || data[bytes-1] || strlen((char*)data)!=bytes-1)
            lstrcpyA(i->command,"N/D — nieobsługiwany typ lub uszkodzone dane");
        else lstrcpyA(i->command,(char*)data);
    }
    if(index==4096)failure(s,ERROR_MORE_DATA);
    e=RegCloseKey(key);if(e)failure(s,e);
}
static void folder(IbxStartup *s,HKEY hive,const char *value,const char *label)
{
    HKEY key;char path[MAX_PATH],pattern[MAX_PATH];DWORD type=0,n=sizeof(path);LONG e;HANDLE find;
    WIN32_FIND_DATAA d;IbxStartupItem *i;
    e=RegOpenKeyExA(hive,"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders",0,KEY_QUERY_VALUE,&key);
    if(e==ERROR_FILE_NOT_FOUND)return;if(e) {failure(s,e);return;}
    memset(path,0,sizeof(path));e=RegQueryValueExA(key,value,NULL,&type,(BYTE*)path,&n);RegCloseKey(key);
    if(e==ERROR_FILE_NOT_FOUND)return;
    if(e || type!=REG_SZ || !n || n>sizeof(path) || path[n-1] || strlen(path)!=n-1 || strlen(path)>MAX_PATH-5) {failure(s,e?e:ERROR_INVALID_DATA);return;}
    lstrcpyA(pattern,path);lstrcatA(pattern,"\\*");SetLastError(0);find=FindFirstFileA(pattern,&d);
    if(find==INVALID_HANDLE_VALUE) {e=GetLastError();if(e!=ERROR_FILE_NOT_FOUND && e!=ERROR_PATH_NOT_FOUND)failure(s,e);return;}
    do {
        if(d.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)continue;
        i=append(s);if(!i)continue;lstrcpyA(i->name,d.cFileName);
        wsprintfA(i->location,"%s: %s",label,path);lstrcpyA(i->command,path);lstrcatA(i->command,"\\");lstrcatA(i->command,d.cFileName);
    } while(FindNextFileA(find,&d));
    e=GetLastError();if(e!=ERROR_NO_MORE_FILES)failure(s,e);FindClose(find);
}
void ibx_startup_own_read(IbxStartup *s)
{
    char path[MAX_PATH],value[264];DWORD n,type,bytes;HKEY key;LONG e,closed;
    s->own_state=-1;s->own_reason=IBX_OWN_NOT_READ;s->own_error=0;s->own_command[0]=0;
    SetLastError(0);n=GetModuleFileNameA(NULL,path,sizeof(path));
    if(!n || n>=sizeof(path)) {s->own_reason=IBX_OWN_EXE;s->own_error=n?ERROR_MORE_DATA:GetLastError();return;}
    wsprintfA(s->own_command,"\"%s\"",path);
    e=RegOpenKeyExA(HKEY_CURRENT_USER,IBX_STARTUP_RUN,0,KEY_QUERY_VALUE,&key);
    if(e==ERROR_FILE_NOT_FOUND) {s->own_state=0;s->own_reason=IBX_OWN_NO_KEY;return;}
    if(e) {s->own_error=e;s->own_reason=IBX_OWN_API;return;}
    bytes=sizeof(value);type=0;memset(value,0,sizeof(value));
    e=RegQueryValueExA(key,IBX_STARTUP_OWN,NULL,&type,(BYTE*)value,&bytes);closed=RegCloseKey(key);
    if(closed) {s->own_error=closed;s->own_reason=IBX_OWN_API;return;}
    if(e==ERROR_FILE_NOT_FOUND) {s->own_state=0;s->own_reason=IBX_OWN_NO_VALUE;}
    else if(e) {s->own_error=e;s->own_reason=IBX_OWN_API;}
    else if(type!=REG_SZ) {s->own_state=2;s->own_reason=IBX_OWN_TYPE;}
    else if(!bytes || bytes>sizeof(value) || value[bytes-1] || strlen(value)!=bytes-1) {s->own_state=2;s->own_reason=IBX_OWN_DATA;}
    else if(bytes==strlen(s->own_command)+1 && !memcmp(value,s->own_command,bytes)) {s->own_state=1;s->own_reason=IBX_OWN_MATCH;}
    else {s->own_state=2;s->own_reason=IBX_OWN_CONFLICT;}
}
int ibx_startup_own_set(IbxStartup *s,int enable)
{
    HKEY key,backup;DWORD disp,n,type;LONG e;char current[264],copy[264];int before;
    s->last_ok=0;s->op_error=0;s->last_phase="Ponowny odczyt wpisu własnego";ibx_startup_own_read(s);before=s->own_state;
    if(before<0 || before==2 || !*s->own_command) {s->op_error=s->own_error;return 0;}
    if((enable && before==1) || (!enable && before==0)) {s->last_ok=1;return 1;}
    s->last_phase="Otwarcie HKCU Run";
    e=RegCreateKeyExA(HKEY_CURRENT_USER,IBX_STARTUP_RUN,0,NULL,REG_OPTION_NON_VOLATILE,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&key,&disp);
    if(e) {s->op_error=e;return 0;}
    n=sizeof(current);type=0;memset(current,0,sizeof(current));e=RegQueryValueExA(key,IBX_STARTUP_OWN,NULL,&type,(BYTE*)current,&n);
    if((before==0 && e!=ERROR_FILE_NOT_FOUND) || (before==1 && (e || type!=REG_SZ || n!=strlen(s->own_command)+1 || memcmp(current,s->own_command,n)))) {
        s->last_phase="Konflikt / wpis zmieniony po wyborze";s->op_error=e==ERROR_FILE_NOT_FOUND && before==0?0:e;RegCloseKey(key);return 0;
    }
    if(enable) {
        s->last_phase="Dodanie własnego wpisu";
        e=RegSetValueExA(key,IBX_STARTUP_OWN,0,REG_SZ,(BYTE*)s->own_command,(DWORD)strlen(s->own_command)+1);
    } else {
        /* Kopia pelnych bajtow przed usunieciem. Tylko nasz, potwierdzony wpis. */
        s->last_phase="Kopia wpisu własnego przed wyłączeniem";
        e=RegCreateKeyExA(HKEY_CURRENT_USER,IBX_SETTINGS_KEY,0,NULL,REG_OPTION_NON_VOLATILE,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&backup,&disp);
        if(!e) {
            e=RegSetValueExA(backup,"OwnStartupBackup",0,REG_SZ,(BYTE*)current,n);
            disp=sizeof(copy);type=0;memset(copy,0,sizeof(copy));
            if(!e)e=RegQueryValueExA(backup,"OwnStartupBackup",NULL,&type,(BYTE*)copy,&disp);
            if(!e && (type!=REG_SZ || disp!=n || memcmp(copy,current,n)))e=ERROR_INVALID_DATA;
            RegCloseKey(backup);
        }
        if(!e) {
            disp=sizeof(copy);type=0;memset(copy,0,sizeof(copy));e=RegQueryValueExA(key,IBX_STARTUP_OWN,NULL,&type,(BYTE*)copy,&disp);
            if(!e && (type!=REG_SZ || disp!=n || memcmp(copy,current,n)))e=ERROR_INVALID_DATA;
            if(!e) {s->last_phase="Wyłączenie potwierdzonego własnego wpisu";e=RegDeleteValueA(key,IBX_STARTUP_OWN);}
        }
    }
    s->op_error=e;RegCloseKey(key);ibx_startup_own_read(s);
    if(!s->op_error)s->op_error=s->own_error;
    s->last_ok=!e && s->own_state==(enable?1:0);
    if(s->last_ok)s->last_phase="Zapis i ponowny odczyt potwierdzone";
    else if(!e)s->last_phase="Niepotwierdzony wynik odczytu po zmianie";
    return s->last_ok;
}
void ibx_startup_scan(IbxStartup *s)
{
    static const char *leaf[]={"Run","RunServices","RunOnce","RunServicesOnce","Run-","RunServices-","RunOnce-","RunServicesOnce-"};
    unsigned h,j;char path[MAX_PATH],text[1024];UINT n;IbxStartupItem *i;
    if(!s->items)s->items=(IbxStartupItem*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,sizeof(IbxStartupItem)*IBX_STARTUP_MAX);
    s->count=s->omitted=s->errors=0;s->error=0;++s->scans;
    if(!s->items) {failure(s,ERROR_NOT_ENOUGH_MEMORY);return;}
    for(h=0;h<2;++h)for(j=0;j<8;++j)registry(s,h?HKEY_CURRENT_USER:HKEY_LOCAL_MACHINE,h?"HKCU":"HKLM",leaf[j],j>=4,(j%4)!=0);
    folder(s,HKEY_CURRENT_USER,"Startup","Autostart użytkownika");folder(s,HKEY_LOCAL_MACHINE,"Common Startup","Autostart wspólny");
    n=GetWindowsDirectoryA(path,sizeof(path));
    if(n && n<MAX_PATH-9) {
        lstrcatA(path,"\\WIN.INI");
        for(j=0;j<2;++j) {
            n=GetPrivateProfileStringA("windows",j?"run":"load","",text,sizeof(text),path);
            if(n>=sizeof(text)-1) {failure(s,ERROR_MORE_DATA);continue;}if(!n)continue;
            i=append(s);if(!i)continue;lstrcpyA(i->name,j?"run":"load");lstrcpyA(i->command,text);wsprintfA(i->location,"%s [windows]",path);i->protected_item=1;
        }
    } else failure(s,ERROR_INVALID_DATA);
    ibx_startup_own_read(s);
}
void ibx_startup_close(IbxStartup *s) {if(s->items)LocalFree((HLOCAL)s->items);s->items=NULL;s->count=0;}
