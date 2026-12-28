#include "startup.h"
#include "settings.h"
#include <string.h>
int ibx_startup_own_name(const char *name)
{return !lstrcmpiA(name,IBX_STARTUP_OWN) || !lstrcmpiA(name,IBX_STARTUP_LEGACY);}
/* No writes: scan all aliases/states/hives before offering a menu operation. */
void ibx_startup_own_read(IbxStartup *s)
{
    char path[MAX_PATH],legacy[IBX_OWN_COMMAND],data[IBX_OWN_COMMAND],name[256];BYTE check[1024];
    DWORD n,type,bytes,index,names,checked,checktype;unsigned slot,alias,present=0;HKEY key;LONG e,closed;int matched=0,has_arg=0;
    s->own_state=-1;s->own_reason=IBX_OWN_NOT_READ;s->own_error=0;s->own_command[0]=s->own_existing[0]=s->own_name[0]=0;
    s->own_data_bytes=s->own_source=0;s->own_has_arg=0;
    SetLastError(0);n=GetModuleFileNameA(NULL,path,sizeof(path));
    if(!n || n>=sizeof(path)) {s->own_reason=IBX_OWN_EXE;s->own_error=n?ERROR_MORE_DATA:GetLastError();return;}
    wsprintfA(legacy,"\"%s\"",path);lstrcpyA(s->own_command,legacy);lstrcatA(s->own_command," /autostart");
    s->own_state=0;s->own_reason=IBX_OWN_NO_VALUE;
    for(slot=0;slot<16;++slot) {
        HKEY hive;const char *keypath;
        static const char *other[]={"RunServices","RunServices-","RunOnce","RunOnce-","RunServicesOnce","RunServicesOnce-"};
        if(slot<4) {hive=slot<2?HKEY_CURRENT_USER:HKEY_LOCAL_MACHINE;keypath=(slot&1)?IBX_STARTUP_DISABLED:IBX_STARTUP_RUN;}
        else {hive=(slot&1)?HKEY_LOCAL_MACHINE:HKEY_CURRENT_USER;lstrcpyA(path,"Software\\Microsoft\\Windows\\CurrentVersion\\");lstrcatA(path,other[(slot-4)/2]);keypath=path;}
        e=RegOpenKeyExA(hive,keypath,0,KEY_QUERY_VALUE,&key);
        if(e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND) {if(!slot)s->own_reason=IBX_OWN_NO_KEY;continue;}
        if(e)goto api;
        for(alias=0;alias<2;++alias) {
            const char *wanted=alias?IBX_STARTUP_LEGACY:IBX_STARTUP_OWN;
            bytes=sizeof(data);type=0;memset(data,0,sizeof(data));e=RegQueryValueExA(key,wanted,NULL,&type,(BYTE*)data,&bytes);
            if(e==ERROR_FILE_NOT_FOUND)continue;
            if(e && e!=ERROR_MORE_DATA) {closed=RegCloseKey(key);if(closed)e=closed;goto api;}
            ++present;matched=0;has_arg=0;
            if(!e && type==REG_SZ && bytes>1 && bytes<=sizeof(data) && !data[bytes-1] && strlen(data)==bytes-1) {
                has_arg=!lstrcmpiA(data,s->own_command);matched=has_arg || !lstrcmpiA(data,legacy);
            }
            if(present==1) {
                s->own_source=slot==0?IBX_START_HKCU_RUN:slot==1?IBX_START_HKCU_DISABLED:slot==2?IBX_START_HKLM_RUN:slot==3?IBX_START_HKLM_DISABLED:IBX_START_OTHER;
                s->own_state=2;s->own_reason=type!=REG_SZ?IBX_OWN_TYPE:!matched?IBX_OWN_CONFLICT:slot>=2?IBX_OWN_OTHER_HIVE:IBX_OWN_DISABLED;
                if(slot>=4) {s->own_state=2;s->own_reason=IBX_OWN_SOURCE;}
                else if(matched) {
                    s->own_data_bytes=bytes;memcpy(s->own_existing,data,bytes);s->own_has_arg=has_arg;
                    /* Capture exact enumerated spelling, never a case-normalized identity. */
                    for(index=0;index<4096;++index) {
                        names=sizeof(name);checked=sizeof(check);checktype=0;memset(name,0,sizeof(name));
                        e=RegEnumValueA(key,index,name,&names,NULL,&checktype,check,&checked);
                        if(e || names>=sizeof(name) || name[names] || strlen(name)!=names)break;
                        if(!lstrcmpiA(name,wanted)) {
                            if(strlen(name)>=sizeof(s->own_name) || checktype!=type || checked!=bytes || memcmp(check,data,bytes)) {e=ERROR_INVALID_DATA;break;}
                            lstrcpyA(s->own_name,name);break;
                        }
                    }
                    if(e || index==4096 || !s->own_name[0]) {closed=RegCloseKey(key);if(closed)e=closed;if(!e)e=ERROR_INVALID_DATA;goto api;}
                    if(alias) {s->own_state=3;s->own_reason=IBX_OWN_MIGRATE;}
                    else if(!slot) {s->own_state=1;s->own_reason=IBX_OWN_MATCH;}
                }else if(type==REG_SZ && (!bytes || bytes>sizeof(data) || data[bytes-1] || strlen(data)!=bytes-1))s->own_reason=IBX_OWN_DATA;
            }
        }
        closed=RegCloseKey(key);
        if(closed) {e=closed;goto api;}
    }
    if(present>1) {s->own_state=2;s->own_reason=IBX_OWN_BOTH;}return;
api:s->own_state=-1;s->own_reason=IBX_OWN_API;s->own_error=(DWORD)e;
}
int ibx_startup_is_autostart(const IbxStartup *s,int argument)
{
    return argument && !s->own_error && (s->own_state==1 || s->own_state==3) && s->own_has_arg &&
        (s->own_source==IBX_START_HKCU_RUN || s->own_source==IBX_START_HKLM_RUN);
}
int ibx_startup_own_action_matches(IbxStartup *s,const IbxStartupAction *a)
{
    char location[160];
    if(!a || a->rename!=1 || !s->me_run || a->item.type!=REG_SZ || !a->item.valid ||
       a->item.source<IBX_START_HKLM_RUN || a->item.source>IBX_START_HKCU_DISABLED ||
       lstrcmpiA(a->item.name,IBX_STARTUP_LEGACY) || a->enable!=a->item.disabled)return 0;
    wsprintfA(location,"%s\\%s",a->item.source<=IBX_START_HKLM_DISABLED?"HKLM":"HKCU",a->item.disabled?IBX_STARTUP_DISABLED:IBX_STARTUP_RUN);
    if(strcmp(location,a->item.location))return 0;
    ibx_startup_own_read(s);
    return s->own_state==3 && !s->own_error && s->own_source==a->item.source &&
        a->item.disabled==(s->own_source==IBX_START_HKCU_DISABLED || s->own_source==IBX_START_HKLM_DISABLED) &&
        !strcmp(s->own_name,a->item.name) && s->own_data_bytes==a->item.bytes && !memcmp(s->own_existing,a->item.command,s->own_data_bytes);
}
int ibx_startup_own_set(IbxStartup *s,int enable)
{
    HKEY key,backup;DWORD disp,n,type,wanted_bytes;LONG e,closed;char expected[IBX_OWN_COMMAND],current[IBX_OWN_COMMAND],copy[IBX_OWN_COMMAND],name[32];int before;
    s->last_ok=0;s->op_error=0;s->last_phase="Ponowny odczyt obu nazw i stanów";ibx_startup_own_read(s);before=s->own_state;
    if((enable!=0&&enable!=1) || before<0 || before==2 || before==3 || !s->own_command[0]) {s->op_error=s->own_error;return 0;}
    if((enable&&before==1) || (!enable&&!before)) {s->last_ok=1;return 1;}
    lstrcpyA(expected,before?s->own_existing:s->own_command);wanted_bytes=(DWORD)strlen(expected)+1;
    lstrcpyA(name,before?s->own_name:IBX_STARTUP_OWN);
    e=RegCreateKeyExA(HKEY_CURRENT_USER,IBX_STARTUP_RUN,0,NULL,REG_OPTION_NON_VOLATILE,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&key,&disp);
    if(e) {s->op_error=e;return 0;}
    n=sizeof(current);type=0;e=RegQueryValueExA(key,name,NULL,&type,(BYTE*)current,&n);
    if((before==0&&e!=ERROR_FILE_NOT_FOUND) || (before==1&&(e || type!=REG_SZ || n!=wanted_bytes || memcmp(current,expected,n)))) {if(!e)e=ERROR_INVALID_DATA;goto done;}
    ibx_startup_own_read(s);
    if(s->own_state!=before || s->own_error || (before==1 && (s->own_data_bytes!=wanted_bytes || memcmp(s->own_existing,expected,wanted_bytes)))) {e=s->own_error?s->own_error:ERROR_INVALID_DATA;goto done;}
    if(enable) {s->last_phase="Dodanie iBXTM z argumentem /autostart";e=RegSetValueExA(key,IBX_STARTUP_OWN,0,REG_SZ,(BYTE*)expected,wanted_bytes);}
    else {
        s->last_phase="Zweryfikowana kopia własna przed wyłączeniem";
        e=RegCreateKeyExA(HKEY_CURRENT_USER,IBX_SETTINGS_KEY,0,NULL,REG_OPTION_NON_VOLATILE,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&backup,&disp);
        if(!e) {
            e=RegSetValueExA(backup,"OwnStartupBackup",0,REG_SZ,(BYTE*)expected,wanted_bytes);
            n=sizeof(copy);type=0;if(!e)e=RegQueryValueExA(backup,"OwnStartupBackup",NULL,&type,(BYTE*)copy,&n);
            if(!e&&(type!=REG_SZ||n!=wanted_bytes||memcmp(copy,expected,n)))e=ERROR_INVALID_DATA;
            closed=RegCloseKey(backup);if(!e)e=closed;
        }
        if(!e) {
            n=sizeof(copy);type=0;e=RegQueryValueExA(key,name,NULL,&type,(BYTE*)copy,&n);
            if(!e&&(type!=REG_SZ||n!=wanted_bytes||memcmp(copy,expected,n)))e=ERROR_INVALID_DATA;
            if(!e)e=RegDeleteValueA(key,name);
        }
    }
done:closed=RegCloseKey(key);if(!e)e=closed;s->op_error=e;ibx_startup_own_read(s);
    if(!s->op_error)s->op_error=s->own_error;s->last_ok=!s->op_error&&s->own_state==(enable?1:0);
    s->last_phase=s->last_ok?"Własny wpis potwierdzony odczytem":"Wynik niepotwierdzony — STOP, bez automatycznej naprawy";return s->last_ok;
}
