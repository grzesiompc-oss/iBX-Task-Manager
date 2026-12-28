#include "settings.h"
#include <string.h>
static const char *names[]={"TrayCPUColor","TrayRAMColor","TrayResourcesColor","TrayEnabledMask","RefreshInterval","MinimizeToTray","CPUStrictMode","StartInTray","TrayRefreshInterval","TrayBalloons"};
static const DWORD defaults[]={RGB(240,190,70),RGB(80,160,240),RGB(240,190,70),0,1000,0,0,0,2000,1};
const char *ibx_settings_name(unsigned i) {return i<IBX_SETTINGS_COUNT?names[i]:"N/D";}
static int valid(unsigned i,DWORD v)
{
    if(i<3) return v<=0xffffff;
    if(i==3) return v<=7;
    if(i==8) return v==1000 || v==2000 || v==5000 || v==10000;
    if(i==4) return v>=250 && v<=10000;
    return i<IBX_SETTINGS_COUNT && v<=1;
}
void ibx_settings_load(IbxSettings *s)
{
    HKEY key;DWORD value,type,bytes;LONG e;unsigned i;
    memset(s,0,sizeof(*s));memcpy(s->value,defaults,sizeof(defaults));
    e=RegOpenKeyExA(HKEY_CURRENT_USER,IBX_SETTINGS_KEY,0,KEY_QUERY_VALUE,&key);s->load_error=e;
    if(e!=ERROR_SUCCESS) {
        return;
    }
    s->loaded=1;
    for(i=0;i<IBX_SETTINGS_COUNT;++i) {
        type=0;bytes=4;value=0;++s->reads;e=RegQueryValueExA(key,names[i],NULL,&type,(BYTE*)&value,&bytes);
        if(e==ERROR_SUCCESS && type==REG_DWORD && bytes==4 && valid(i,value)) {s->value[i]=value;s->loaded_mask|=1u<<i;}
        else if(e!=ERROR_FILE_NOT_FOUND) {s->invalid_mask|=1u<<i;if(!s->load_error)s->load_error=e?e:ERROR_INVALID_DATA;}
    }
    e=RegCloseKey(key);if(!s->load_error) s->load_error=e;
}
int ibx_settings_set(IbxSettings *s,unsigned i,DWORD value)
{
    HKEY key;LONG e,close_error;DWORD disposition;
    if(!valid(i,value)) return 0;
    if(s->value[i]==value) return 1;
    s->value[i]=value;s->unsaved_mask|=1u<<i;s->save_attempted=1;s->save_index=i;++s->writes;
    e=RegCreateKeyExA(HKEY_CURRENT_USER,IBX_SETTINGS_KEY,0,NULL,REG_OPTION_NON_VOLATILE,KEY_SET_VALUE,NULL,&key,&disposition);
    if(e==ERROR_SUCCESS) {
        e=RegSetValueExA(key,names[i],0,REG_DWORD,(const BYTE*)&value,4);
        close_error=RegCloseKey(key);if(e==ERROR_SUCCESS)e=close_error;
    }
    s->save_error=e;if(e==ERROR_SUCCESS)s->unsaved_mask&=~(1u<<i);return e==ERROR_SUCCESS;
}
