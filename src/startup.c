/* Stage 10D: generic ME Run/Run- transport in the SAME selected hive.
   Record protection is separate; folders/services remain read-only. */
#include "startup.h"
#include "settings.h"
#include <string.h>
static void failure(IbxStartup *s,LONG e) {++s->errors;s->error=(DWORD)e;}
IbxStartupItem *ibx_startup_append(IbxStartup *s)
{
    IbxStartupItem *i;if(s->count==IBX_STARTUP_MAX) {++s->omitted;return NULL;}
    i=&s->items[s->count++];memset(i,0,sizeof(*i));return i;
}
const char *ibx_startup_state(const IbxStartupItem *i)
{
    if(i->collision)return "Kolizja / tylko odczyt";
    if(i->valid==-2)return i->disabled?"Wyłączone / folder nieobecny":"Folder nieobecny / tylko odczyt";
    if(i->valid==-3)return i->disabled?"Wyłączone / folder pusty":"Folder pusty / tylko odczyt";
    if(!strncmp(i->command,"N/D",3))return "N/D / tylko odczyt";
    if(i->protected_item)return i->disabled?"Wyłączony / chroniony":"Chroniony / tylko odczyt";
    if(i->write_ok)return i->disabled?"Wyłączony":"Włączony";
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
        if(n>=sizeof(name) || name[n] || strlen(name)!=n) {failure(s,ERROR_MORE_DATA);++s->omitted;continue;}
        i=ibx_startup_append(s);if(!i)continue;
        lstrcpyA(i->name,name);wsprintfA(i->location,"%s\\%s",prefix,path);i->disabled=disabled;i->protected_item=protect;
        if(!protect)i->source=hive==HKEY_LOCAL_MACHINE?(disabled?IBX_START_HKLM_DISABLED:IBX_START_HKLM_RUN):(disabled?IBX_START_HKCU_DISABLED:IBX_START_HKCU_RUN);
        i->type=type;i->bytes=bytes;
        if(type!=REG_SZ || !bytes || bytes>sizeof(data) || data[bytes-1] || strlen((char*)data)!=bytes-1)
            lstrcpyA(i->command,"N/D — nieobsługiwany typ lub uszkodzone dane");
        else {lstrcpyA(i->command,(char*)data);i->valid=1;}
    }
    if(index==4096)failure(s,ERROR_MORE_DATA);
    e=RegCloseKey(key);if(e)failure(s,e);
}
void ibx_startup_scan(IbxStartup *s)
{
    static const char *leaf[]={"Run","RunServices","RunOnce","RunServicesOnce","Run-","RunServices-","RunOnce-","RunServicesOnce-"};
    unsigned h,j,k;char path[MAX_PATH],text[1024];UINT n;IbxStartupItem *i;
    if(!s->items)s->items=(IbxStartupItem*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,sizeof(IbxStartupItem)*IBX_STARTUP_MAX);
    s->count=s->omitted=s->errors=0;s->error=0;++s->scans;
    if(!s->items) {failure(s,ERROR_NOT_ENOUGH_MEMORY);return;}
    for(h=0;h<2;++h)for(j=0;j<8;++j)registry(s,h?HKEY_CURRENT_USER:HKEY_LOCAL_MACHINE,h?"HKCU":"HKLM",leaf[j],j>=4,(j%4)!=0);
    ibx_startup_folders(s);
    s->windows_dir[0]=0;n=GetWindowsDirectoryA(path,sizeof(path));
    if(n && n<MAX_PATH-9) {
        lstrcpyA(s->windows_dir,path);
        lstrcatA(path,"\\WIN.INI");
        for(j=0;j<2;++j) {
            n=GetPrivateProfileStringA("windows",j?"run":"load","",text,sizeof(text),path);
            if(n>=sizeof(text)-1) {failure(s,ERROR_MORE_DATA);continue;}if(!n)continue;
            i=ibx_startup_append(s);if(!i)continue;lstrcpyA(i->name,j?"run":"load");lstrcpyA(i->command,text);wsprintfA(i->location,"%s [windows]",path);i->protected_item=1;
        }
    } else failure(s,ERROR_INVALID_DATA);
    ibx_startup_own_read(s);
    for(h=0;h<s->count;++h) {
        i=&s->items[h];i->collision=0;
        if(ibx_startup_own_name(i->name) || (i->source>=IBX_START_HKLM_RUN && i->source<=IBX_START_HKCU_DISABLED && ibx_startup_policy(s,i)))i->protected_item=1;
        for(k=0;k<s->count;++k)if(k!=h && !lstrcmpiA(i->name,s->items[k].name)) {
            unsigned other=i->source==IBX_START_HKLM_RUN?IBX_START_HKLM_DISABLED:i->source==IBX_START_HKLM_DISABLED?IBX_START_HKLM_RUN:i->source==IBX_START_HKCU_RUN?IBX_START_HKCU_DISABLED:i->source==IBX_START_HKCU_DISABLED?IBX_START_HKCU_RUN:0;
            if(other && s->items[k].source==other)i->collision=1;
            if(i->source>=IBX_START_USER_FOLDER && s->items[k].source>=IBX_START_USER_FOLDER && i->valid>0 && s->items[k].valid>0 && lstrcmpiA(i->command,s->items[k].command))i->collision=1;
        }
    }
    for(h=0;h<s->count;++h)s->items[h].write_ok=ibx_startup_reason(s,h,s->items[h].disabled)==NULL;
}
void ibx_startup_close(IbxStartup *s) {if(s->items)LocalFree((HLOCAL)s->items);s->items=NULL;s->count=0;}

void ibx_startup_platform(IbxStartup *s,const OSVERSIONINFOA *os)
{
    s->me_run=os && os->dwPlatformId==VER_PLATFORM_WIN32_WINDOWS && os->dwMajorVersion==4 &&
        os->dwMinorVersion==90 && (os->dwBuildNumber&65535)==3000;
}
const char *ibx_startup_reason(const IbxStartup *s,unsigned index,int enable)
{
    const IbxStartupItem *i;const char *policy;unsigned j,other;char location[160];
    if(!s || !s->items || index>=s->count)return "Brak zaznaczonego, jednoznacznego wpisu";
    i=&s->items[index];
    if(s->errors || s->omitted)return "Skan niepełny lub z błędami — zapis zablokowany";
    if(ibx_startup_own_name(i->name))return "Własny wpis iBX obsługuje wyłącznie osobne menu";
    if(i->source<IBX_START_HKLM_RUN || i->source>IBX_START_HKCU_DISABLED)return "Niepotwierdzone źródło, usługi/Once/INI lub folder — tylko odczyt";
    policy=ibx_startup_policy(s,i);if(policy)return policy;
    if(i->protected_item)return "Chroniony wpis systemowy lub zależny";
    if(!s->me_run)return "Zapis potwierdzony wyłącznie dla Windows ME 4.90.3000";
    wsprintfA(location,"%s\\%s",i->source<=IBX_START_HKLM_DISABLED?"HKLM":"HKCU",(i->source==IBX_START_HKLM_DISABLED || i->source==IBX_START_HKCU_DISABLED)?IBX_STARTUP_DISABLED:IBX_STARTUP_RUN);
    if(strcmp(location,i->location))return "Niespójna pełna lokalizacja źródła";
    if(!i->valid || i->type!=REG_SZ || i->bytes<2 || i->bytes>sizeof(i->command) ||
       i->command[i->bytes-1] || strlen(i->command)!=i->bytes-1)return "Niepełne, za długie lub uszkodzone dane REG_SZ";
    if((i->disabled!=0 && i->disabled!=1) || i->disabled!=(i->source==IBX_START_HKLM_DISABLED || i->source==IBX_START_HKCU_DISABLED))return "Nieznany stan lub niespójna tożsamość wpisu";
    if(enable!=0 && enable!=1)return "Nieznana operacja";
    if(enable!=i->disabled)return "Ta operacja nie odpowiada aktualnemu stanowi wpisu";
    other=(i->source==IBX_START_HKLM_RUN || i->source==IBX_START_HKCU_RUN)?i->source+1:i->source-1;
    for(j=0;j<s->count;++j)if(j!=index && !lstrcmpiA(i->name,s->items[j].name)) {
        if(s->items[j].source==i->source)return "Niejednoznaczna tożsamość nazwy w źródle";
        if(s->items[j].source==other)return "Kolizja: docelowy wpis już istnieje, także z identycznymi danymi";
    }
    return NULL;
}
static HKEY action_hive(const IbxStartupAction *a) {return a->item.source<=IBX_START_HKLM_DISABLED?HKEY_LOCAL_MACHINE:HKEY_CURRENT_USER;}
static const char *source_path(const IbxStartupAction *a) {return a->rename?(a->item.disabled?IBX_STARTUP_DISABLED:IBX_STARTUP_RUN):a->enable?IBX_STARTUP_DISABLED:IBX_STARTUP_RUN;}
static const char *target_path(const IbxStartupAction *a) {return a->rename?source_path(a):a->enable?IBX_STARTUP_RUN:IBX_STARTUP_DISABLED;}
static const char *target_name(const IbxStartupAction *a) {return a->rename?IBX_STARTUP_OWN:a->item.name;}
/* Query exact bytes, then confirm the enumerated spelling and current bytes.
   Every read is bounded; an unrelated oversized/failed enumeration also refuses.
   Win9x supplies no atomic compare-and-swap between these calls. */
static int value_view(HKEY key,const IbxStartupAction *a,const char *wanted,DWORD *error)
{
    BYTE data[1024];char name[256];DWORD n,type,index,names;LONG e;
    *error=0;n=sizeof(data);type=0;
    e=RegQueryValueExA(key,wanted,NULL,&type,data,&n);
    if(e==ERROR_FILE_NOT_FOUND)return IBX_VALUE_ABSENT;
    if(e) {*error=e;return IBX_VALUE_ERROR;}
    if(type!=a->item.type || n!=a->item.bytes || n>sizeof(data) || memcmp(data,a->item.command,n))return IBX_VALUE_OTHER;
    for(index=0;index<4096;++index) {
        names=sizeof(name);n=sizeof(data);type=0;memset(name,0,sizeof(name));
        e=RegEnumValueA(key,index,name,&names,NULL,&type,data,&n);
        if(e==ERROR_NO_MORE_ITEMS)return IBX_VALUE_OTHER;
        if(e) {*error=e;return IBX_VALUE_ERROR;}
        if(names>=sizeof(name) || name[names] || strlen(name)!=names || n>sizeof(data))return IBX_VALUE_OTHER;
        if(!lstrcmpiA(name,wanted))return strcmp(name,wanted) || type!=a->item.type ||
            n!=a->item.bytes || memcmp(data,a->item.command,n)?IBX_VALUE_OTHER:IBX_VALUE_MATCH;
    }
    *error=ERROR_MORE_DATA;return IBX_VALUE_ERROR;
}
static int read_path(const char *path,const IbxStartupAction *a,int target,DWORD *error)
{
    HKEY key;LONG e,closed;int view;
    *error=0;e=RegOpenKeyExA(action_hive(a),path,0,KEY_QUERY_VALUE,&key);
    if(e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND)return IBX_VALUE_ABSENT;
    if(e) {*error=e;return IBX_VALUE_ERROR;}
    view=value_view(key,a,target?target_name(a):a->item.name,error);closed=RegCloseKey(key);
    if(closed) {*error=closed;return IBX_VALUE_ERROR;}
    return view;
}
static void reset_move(IbxStartup *s)
{
    s->move_result=IBX_MOVE_REFUSED;s->move_error=s->rollback_error=s->move_close_error=0;
    s->copy_verified=0;s->source_after=s->target_after=IBX_VALUE_UNKNOWN;
    s->move_before=-1;s->move_rename=0;
    s->move_phase="Sprawdzenie dopuszczenia i tożsamości";s->rollback_phase=NULL;
}
IbxStartupAction *ibx_startup_prepare(IbxStartup *s,unsigned index,int enable)
{
    IbxStartupAction *a;const char *reason;int view;
    reset_move(s);reason=ibx_startup_reason(s,index,enable);
    if(reason) {s->move_phase=reason;return NULL;}
    a=(IbxStartupAction*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,sizeof(*a));
    if(!a) {s->move_phase="Brak bufora operacji";s->move_error=ERROR_NOT_ENOUGH_MEMORY;return NULL;}
    a->owner=s;a->item=s->items[index];a->scan=s->scans;a->index=index;a->enable=enable;s->move_before=a->item.disabled;
    s->move_phase="Ponowny odczyt źródła przed potwierdzeniem";
    view=read_path(source_path(a),a,0,&s->move_error);s->source_after=view;
    if(view!=IBX_VALUE_MATCH) {ibx_startup_action_free(a);return NULL;}
    s->move_phase="Sprawdzenie kolizji przed potwierdzeniem";
    view=read_path(target_path(a),a,1,&s->move_error);s->target_after=view;
    if(view!=IBX_VALUE_ABSENT) {ibx_startup_action_free(a);return NULL;}
    s->move_phase="Oczekiwanie na świadome potwierdzenie";return a;
}
IbxStartupAction *ibx_startup_own_prepare(IbxStartup *s)
{
    IbxStartupAction *a;int view;
    reset_move(s);ibx_startup_own_read(s);
    if(!s->me_run || s->own_state!=3 || s->own_error || !s->own_data_bytes) {s->move_phase="Migracja wymaga jednoznacznego własnego rekordu Run/Run- na ME";s->move_error=s->own_error;return NULL;}
    a=(IbxStartupAction*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,sizeof(*a));if(!a) {s->move_error=ERROR_NOT_ENOUGH_MEMORY;return NULL;}
    a->owner=s;a->scan=s->scans;a->rename=1;a->item.source=s->own_source;a->item.disabled=s->own_source==IBX_START_HKCU_DISABLED || s->own_source==IBX_START_HKLM_DISABLED;
    a->enable=a->item.disabled;a->item.valid=1;a->item.type=REG_SZ;a->item.bytes=s->own_data_bytes;
    s->move_rename=1;s->move_before=a->item.disabled;
    lstrcpyA(a->item.name,s->own_name);memcpy(a->item.command,s->own_existing,s->own_data_bytes);
    wsprintfA(a->item.location,"%s\\%s",a->item.source<=IBX_START_HKLM_DISABLED?"HKLM":"HKCU",source_path(a));
    view=read_path(source_path(a),a,0,&s->move_error);
    if(view!=IBX_VALUE_MATCH || read_path(target_path(a),a,1,&s->move_error)!=IBX_VALUE_ABSENT) {LocalFree((HLOCAL)a);return NULL;}
    s->move_phase="Migracja nazwy gotowa do świadomego potwierdzenia";return a;
}
void ibx_startup_action_free(IbxStartupAction *a) {if(a)LocalFree((HLOCAL)a);}
/* Recovery never removes the last verified original bytes. Only our successful
   copy may be removed, after both current copies match. Missing source can be
   restored only while the verified destination still holds the original data.
   Unreadable/changed records are left in place for manual inspection. */
static void recover_move(IbxStartup *s,const IbxStartupAction *a,HKEY source,HKEY target)
{
    DWORD e=0;LONG code;int sv,tv;
    s->move_result=IBX_MOVE_UNCERTAIN;s->rollback_phase="Odczyt obu kopii przed wycofaniem";
    sv=value_view(source,a,a->item.name,&e);if(e)s->rollback_error=e;
    tv=value_view(target,a,target_name(a),&e);if(e)s->rollback_error=e;
    s->source_after=sv;s->target_after=tv;
    if(sv==IBX_VALUE_MATCH && tv==IBX_VALUE_ABSENT) {s->move_result=IBX_MOVE_ROLLED_BACK;return;}
    if(tv!=IBX_VALUE_MATCH || (sv!=IBX_VALUE_MATCH && sv!=IBX_VALUE_ABSENT))return;
    if(sv==IBX_VALUE_ABSENT) {
        s->rollback_phase="Ponowna kontrola przed odtworzeniem źródła";
        if(value_view(source,a,a->item.name,&e)!=IBX_VALUE_ABSENT || value_view(target,a,target_name(a),&e)!=IBX_VALUE_MATCH) {s->rollback_error=e;return;}
        s->rollback_phase="Odtworzenie własnego niezmienionego źródła";
        s->source_after=IBX_VALUE_UNKNOWN;
        code=RegSetValueExA(source,a->item.name,0,a->item.type,(const BYTE*)a->item.command,a->item.bytes);
        if(code) {s->rollback_error=code;return;}
    }
    s->rollback_phase="Weryfikacja odtworzonego źródła i własnej kopii";
    sv=value_view(source,a,a->item.name,&e);if(e)s->rollback_error=e;
    tv=value_view(target,a,target_name(a),&e);if(e)s->rollback_error=e;
    s->source_after=sv;s->target_after=tv;
    if(sv!=IBX_VALUE_MATCH || tv!=IBX_VALUE_MATCH)return;
    s->rollback_phase="Wycofanie wyłącznie własnej zweryfikowanej kopii";
    s->target_after=IBX_VALUE_UNKNOWN;
    code=RegDeleteValueA(target,target_name(a));
    if(code) {s->rollback_error=code;return;}
    s->rollback_phase="Końcowy odczyt wycofania";
    sv=value_view(source,a,a->item.name,&e);if(e)s->rollback_error=e;
    tv=value_view(target,a,target_name(a),&e);if(e)s->rollback_error=e;
    s->source_after=sv;s->target_after=tv;
    if(sv==IBX_VALUE_MATCH && tv==IBX_VALUE_ABSENT && !s->rollback_error)s->move_result=IBX_MOVE_ROLLED_BACK;
}
int ibx_startup_move(IbxStartup *s,const IbxStartupAction *a)
{
    HKEY source=NULL,target=NULL;DWORD disposition,e=0;LONG code;int sv,tv;
    s->move_result=IBX_MOVE_REFUSED;s->move_error=s->rollback_error=s->move_close_error=0;s->rollback_phase=NULL;
    s->move_phase="Ponowne dopuszczenie operacji po potwierdzeniu";
    if(!a || a->owner!=s || s->scans!=a->scan)return 0;
    if(a->rename) {if(!ibx_startup_own_action_matches(s,a)) {s->move_error=s->own_error;return 0;}}
    else if(a->index>=s->count || ibx_startup_reason(s,a->index,a->enable) || memcmp(&a->item,&s->items[a->index],sizeof(a->item)))return 0;
    s->move_phase="Otwarcie istniejącego źródła do przeniesienia";
    code=RegOpenKeyExA(action_hive(a),source_path(a),0,KEY_QUERY_VALUE|KEY_SET_VALUE,&source);
    if(code) {s->move_error=code;return 0;}
    sv=value_view(source,a,a->item.name,&s->move_error);s->source_after=sv;if(sv!=IBX_VALUE_MATCH)goto done;
    s->move_phase="Otwarcie celu i odmowa kolizji";
    code=RegOpenKeyExA(action_hive(a),target_path(a),0,KEY_QUERY_VALUE|KEY_SET_VALUE,&target);
    if(!a->rename && (code==ERROR_FILE_NOT_FOUND || code==ERROR_PATH_NOT_FOUND))
        code=RegCreateKeyExA(action_hive(a),target_path(a),0,NULL,REG_OPTION_NON_VOLATILE,KEY_QUERY_VALUE|KEY_SET_VALUE,NULL,&target,&disposition);
    if(code) {target=NULL;s->move_error=code;goto done;}
    tv=value_view(target,a,target_name(a),&s->move_error);s->target_after=tv;if(tv!=IBX_VALUE_ABSENT)goto done;
    s->move_phase="Ostatni odczyt źródła i brak kolizji przed kopią";
    sv=value_view(source,a,a->item.name,&s->move_error);s->source_after=sv;if(sv!=IBX_VALUE_MATCH)goto done;
    tv=value_view(target,a,target_name(a),&s->move_error);s->target_after=tv;if(tv!=IBX_VALUE_ABSENT)goto done;
    s->move_phase="Zapis pełnej kopii do przeciwnego klucza";
    s->target_after=IBX_VALUE_UNKNOWN;
    code=RegSetValueExA(target,target_name(a),0,a->item.type,(const BYTE*)a->item.command,a->item.bytes);
    if(code) {s->move_error=code;s->move_result=IBX_MOVE_UNCERTAIN;goto done;}
    s->move_result=IBX_MOVE_UNCERTAIN;s->move_phase="Odczyt i porównanie pełnej kopii";
    tv=value_view(target,a,target_name(a),&s->move_error);s->target_after=tv;if(tv!=IBX_VALUE_MATCH)goto done;
    s->copy_verified=1;s->move_phase="Ostatnia weryfikacja obu kopii przed usunięciem źródła";
    sv=value_view(source,a,a->item.name,&s->move_error);s->source_after=sv;
    if(sv!=IBX_VALUE_MATCH)goto done;
    tv=value_view(target,a,target_name(a),&s->move_error);s->target_after=tv;if(tv!=IBX_VALUE_MATCH)goto done;
    s->move_phase="Usunięcie tylko zweryfikowanej wartości źródłowej";
    s->source_after=IBX_VALUE_UNKNOWN;
    code=RegDeleteValueA(source,a->item.name);
    if(code) {s->move_error=code;recover_move(s,a,source,target);goto done;}
    s->move_phase="Końcowy odczyt fizycznych danych obu kluczy";
    sv=value_view(source,a,a->item.name,&e);if(e)s->move_error=e;
    tv=value_view(target,a,target_name(a),&e);if(e)s->move_error=e;
    s->source_after=sv;s->target_after=tv;
    if(sv==IBX_VALUE_ABSENT && tv==IBX_VALUE_MATCH && !s->move_error) {
        s->move_result=IBX_MOVE_OK;s->move_phase="Przeniesienie potwierdzone pełnym odczytem";
    } else recover_move(s,a,source,target);
done:
    if(target) {code=RegCloseKey(target);if(code)s->move_close_error=code;}
    if(source) {code=RegCloseKey(source);if(code)s->move_close_error=code;}
    if(s->move_close_error) {s->move_result=IBX_MOVE_UNCERTAIN;if(!s->move_error) {s->move_phase="Błąd zamknięcia uchwytu po operacji";s->move_error=s->move_close_error;}}
    return s->move_result==IBX_MOVE_OK;
}
