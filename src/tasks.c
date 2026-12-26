#include "tasks.h"
#include <string.h>
typedef struct { IbxTasks *tasks; HWND own; } EnumContext;
static BOOL CALLBACK enum_window(HWND w, LPARAM arg)
{
    EnumContext *context=(EnumContext*)arg;
    IbxTasks *t=context->tasks;
    IbxApp a;
    DWORD pid_check=0;
    if (w==context->own || !IsWindowVisible(w) || GetWindow(w,GW_OWNER) ||
        (GetWindowLongA(w,GWL_EXSTYLE)&WS_EX_TOOLWINDOW)) return TRUE;
    memset(&a,0,sizeof(a));
    if (!GetWindowTextA(w,a.title,sizeof(a.title))) return TRUE;
    if (t->app_count==IBX_MAX_TASKS) { t->app_truncated=1; return TRUE; }
    a.window=w;
    if(!GetWindowThreadProcessId(w,&a.pid) || !a.pid || a.pid==GetCurrentProcessId()) return TRUE;
    if(!GetClassNameA(w,a.class_name,sizeof(a.class_name))) return TRUE;
    if(!GetWindowThreadProcessId(w,&pid_check) || pid_check!=a.pid) return TRUE;
    t->apps[t->app_count++]=a;
    return TRUE;
}
int ibx_apps_read(IbxTasks *t, HWND own)
{
    EnumContext c;
    t->app_count=0; t->app_truncated=0; c.tasks=t; c.own=own;
    return EnumWindows(enum_window,(LPARAM)&c)!=0;
}
int ibx_app_action(const IbxApp *a, int close_window)
{
    DWORD pid=0;
    char cls[80];
    if (!IsWindow(a->window)) return 0;
    GetWindowThreadProcessId(a->window,&pid);
    if (pid!=a->pid || !GetClassNameA(a->window,cls,sizeof(cls)) || lstrcmpA(cls,a->class_name)) return 0;
    if (close_window) return PostMessageA(a->window,WM_CLOSE,0,0)!=0;
    if (IsIconic(a->window)) ShowWindow(a->window,SW_RESTORE);
    return SetForegroundWindow(a->window)!=0;
}
int ibx_process_read(IbxTasks *t)
{
    HANDLE snap;
    PROCESSENTRY32 p;
    BOOL ok;
    DWORD error;
    t->process_count=0; t->process_truncated=0; t->process_ok=0;
    snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if (snap==INVALID_HANDLE_VALUE) { t->process_error=GetLastError(); return 0; }
    memset(&p,0,sizeof(p)); p.dwSize=sizeof(p);
    ok=Process32First(snap,&p);
    while (ok) {
        p.szExeFile[MAX_PATH-1]=0;
        if (t->process_count==IBX_MAX_TASKS) { t->process_truncated=1; break; }
        t->processes[t->process_count++].entry=p;
        p.dwSize=sizeof(p); ok=Process32Next(snap,&p);
    }
    error=GetLastError(); CloseHandle(snap);
    t->process_ok=t->process_truncated || error==ERROR_NO_MORE_FILES;
    t->process_error=t->process_ok ? 0 : error;
    if (!t->process_ok) t->process_count=0;
    return t->process_ok;
}
/* 1: znaleziony, 0: kompletny snapshot bez PID, -1: błąd API. */
static int lookup_checked(DWORD pid,PROCESSENTRY32 *out,DWORD *error)
{
    HANDLE snap;PROCESSENTRY32 p;BOOL ok;DWORD count=0;
    *error=0;SetLastError(0);snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE) { *error=GetLastError();return -1; }
    memset(&p,0,sizeof(p));p.dwSize=sizeof(p);SetLastError(0);ok=Process32First(snap,&p);
    while(ok) {
        p.szExeFile[MAX_PATH-1]=0;
        if(p.th32ProcessID==pid) { *out=p;CloseHandle(snap);return 1; }
        if(++count==65536) { CloseHandle(snap);return -1; }
        p.dwSize=sizeof(p);SetLastError(0);ok=Process32Next(snap,&p);
    }
    *error=GetLastError();CloseHandle(snap);
    if(*error==ERROR_NO_MORE_FILES) { *error=0;return 0; }
    return -1;
}
int ibx_process_total(DWORD *count)
{
    HANDLE snap;PROCESSENTRY32 p;BOOL ok;DWORD n=0,error;
    *count=0;snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE) return 0;
    memset(&p,0,sizeof(p));p.dwSize=sizeof(p);ok=Process32First(snap,&p);
    while(ok) { if(++n==65536) break;p.dwSize=sizeof(p);ok=Process32Next(snap,&p); }
    error=GetLastError();CloseHandle(snap);
    if(n==65536 || error!=ERROR_NO_MORE_FILES) return 0;
    *count=n;return 1;
}
int ibx_app_identity_checked(const IbxApp *a,IbxWindowResult *r)
{
    PROCESSENTRY32 p;DWORD pid=0;char cls[80];int found;
    memset(r,0,sizeof(*r));r->pid=a->pid;r->window=a->window;r->phase="IsWindow";
    if(!IsWindow(a->window)) return 0;
    r->phase="PID / klasa okna";SetLastError(0);
    if(!GetWindowThreadProcessId(a->window,&pid)) {r->error=GetLastError();return 0;}
    if(pid!=a->pid) return 0;
    if(!GetClassNameA(a->window,cls,sizeof(cls))) {r->error=GetLastError();return 0;}
    if(lstrcmpA(cls,a->class_name)) return 0;
    r->phase="snapshot procesu";found=lookup_checked(pid,&p,&r->error);if(found!=1) return 0;
    r->phase="ponowna kontrola okna";SetLastError(0);
    if(!IsWindow(a->window) || !GetWindowThreadProcessId(a->window,&pid) || pid!=a->pid ||
       !GetClassNameA(a->window,cls,sizeof(cls)) || lstrcmpA(cls,a->class_name)) {r->error=GetLastError();return 0;}
    ibx_copy(r->path,p.szExeFile,MAX_PATH);r->ok=1;r->phase="właściciel potwierdzony";return 1;
}
int ibx_app_identity(const IbxApp *a,char *path)
{
    IbxWindowResult r;int ok=ibx_app_identity_checked(a,&r);ibx_copy(path,r.path,MAX_PATH);return ok;
}
/* Tylko lokalne, absolutne ścieżki; nie korzystamy z CWD ani UNC. */
static int normalize(const char *raw,char *out,DWORD *error)
{
    char full[MAX_PATH],input[MAX_PATH];DWORD n;unsigned i;
    *error=0;out[0]=0;
    if(strlen(raw)>=MAX_PATH || !((raw[0]>='A'&&raw[0]<='Z')||(raw[0]>='a'&&raw[0]<='z')) || raw[1]!=':' ||
       (raw[2]!='\\' && raw[2]!='/') || strpbrk(raw+2,":*?\"")) return 0;
    ibx_copy(input,raw,sizeof(input));for(i=0;input[i];++i) if(input[i]=='/') input[i]='\\';
    SetLastError(0);n=GetFullPathNameA(input,sizeof(full),full,NULL);
    if(!n || n>=sizeof(full)) {if(!n)*error=GetLastError();return 0;}
    SetLastError(0);n=GetLongPathNameA(full,out,MAX_PATH);
    if(!n || n>=MAX_PATH) {if(!n)*error=GetLastError();out[0]=0;return 0;}
    if(strchr(out,'~') || strstr(out,"..") || out[1]!=':' || out[2]!='\\') {out[0]=0;return 0;}
    return 1;
}
static IbxEndStatus api_failure(IbxEndResult *r,IbxEndStatus fallback);
static int path_check(IbxEndResult *r,unsigned slot,const char *raw,char *out)
{
    DWORD error;int ok=normalize(raw,out,&error);r->error=error;
    (void)slot;
    if(!ok) {r->status=api_failure(r,IBX_END_IDENTITY);r->reason="Nie udało się potwierdzić pełnej lokalnej ścieżki";}
    return ok;
}
static int check(IbxEndResult *r,unsigned bit,int ok,const char *reason)
{
    r->tested|=1u<<bit;if(ok) r->passed|=1u<<bit;
    else {r->status=IBX_END_IDENTITY;r->reason=reason;}
    return ok;
}
/* Pełny przebieg: jednoznaczny moduł EXE po ID Toolhelp, nie pozycji listy. */
static int main_module(const PROCESSENTRY32 *p,MODULEENTRY32 *out,IbxEndResult *r,int after)
{
    HANDLE snap;MODULEENTRY32 m;BOOL ok;DWORD error;unsigned count=0,matches=0;
    SetLastError(0);snap=CreateToolhelp32Snapshot(TH32CS_SNAPMODULE,p->th32ProcessID);
    if(snap==INVALID_HANDLE_VALUE) {r->error=GetLastError();return 0;}
    memset(&m,0,sizeof(m));m.dwSize=sizeof(m);SetLastError(0);ok=Module32First(snap,&m);
    while(ok) {
        if(!memchr(m.szExePath,0,MAX_PATH)) {CloseHandle(snap);r->reason="Ucięta ścieżka modułu";return 0;}
        if(m.th32ProcessID!=p->th32ProcessID) {CloseHandle(snap);r->reason="Moduł z innym PID";return 0;}
        if(p->th32ModuleID && m.th32ModuleID==p->th32ModuleID) {*out=m;++matches;}
        if(++count==4096) {CloseHandle(snap);r->reason="Limit modułów, snapshot niepełny";return 0;}
        m.dwSize=sizeof(m);SetLastError(0);ok=Module32Next(snap,&m);
    }
    error=GetLastError();CloseHandle(snap);r->error=error==ERROR_NO_MORE_FILES?0:error;
    (void)after;
    if(error!=ERROR_NO_MORE_FILES) {r->reason="Niepełna enumeracja modułów";return 0;}
    return check(r,after?7:2,matches==1 && out->hModule && out->modBaseAddr && out->modBaseSize,"Brak jednoznacznego głównego modułu EXE");
}
int ibx_process_image(const IbxProcess *p,DWORD *bytes)
{
    MODULEENTRY32 m;IbxEndResult r;char a[MAX_PATH],b[MAX_PATH];DWORD e;
    memset(&r,0,sizeof(r));if(!main_module(&p->entry,&m,&r,0) ||
       !normalize(p->entry.szExeFile,a,&e) || !normalize(m.szExePath,b,&e) || lstrcmpiA(a,b))return 0;
    *bytes=m.modBaseSize;return 1;
}
static int same_ids(const PROCESSENTRY32 *a,const PROCESSENTRY32 *b)
{
    return a->th32ProcessID && a->th32ProcessID==b->th32ProcessID && a->th32DefaultHeapID &&
      a->th32DefaultHeapID==b->th32DefaultHeapID && a->th32ModuleID && a->th32ModuleID==b->th32ModuleID;
}
static IbxEndStatus api_failure(IbxEndResult *r,IbxEndStatus fallback)
{
    if(r->error==ERROR_CALL_NOT_IMPLEMENTED || r->error==ERROR_PROC_NOT_FOUND ||
       r->error==ERROR_NOT_SUPPORTED || r->error==ERROR_INVALID_FUNCTION) return IBX_END_UNAVAILABLE;
    return fallback;
}
typedef struct {DWORD pid,error;int found;} AppCheck;
static BOOL CALLBACK notepad_window(HWND w,LPARAM value)
{
    AppCheck *a=(AppCheck*)value;DWORD pid=0;char cls[80];
    if(IsWindow(w) && IsWindowVisible(w) && !GetWindow(w,GW_OWNER) && GetWindowThreadProcessId(w,&pid) && pid==a->pid) {
        SetLastError(0);
        if(!GetClassNameA(w,cls,sizeof(cls)))a->error=GetLastError();
        else if(!lstrcmpiA(cls,"Notepad"))a->found=1;
    }
    return TRUE;
}
static unsigned shortword(const BYTE *p) {return p[0]|((unsigned)p[1]<<8);}
/* Wąski wyjątek: dokładny Notatnik Windows, okno tej klasy, PE32 GUI, nie DLL/SYS. */
static HANDLE notepad_file(DWORD pid,const char *path,const char *win,IbxEndResult *r)
{
    char expected[MAX_PATH];BYTE header[96];DWORD n,offset;HANDLE file;AppCheck a;
    r->reason="Katalog Windows: niepotwierdzona ścieżka standardowego Notatnika";
    if(strlen(win)+13>=MAX_PATH) return NULL;
    lstrcpyA(expected,win);lstrcatA(expected,"\\NOTEPAD.EXE");if(lstrcmpiA(path,expected)) return NULL;
    a.pid=pid;a.error=0;a.found=0;SetLastError(0);
    if(!EnumWindows(notepad_window,(LPARAM)&a)) {r->error=GetLastError();return NULL;}
    if(!a.found) {r->error=a.error;r->reason="Katalog Windows: brak widocznego okna Notepad o zgodnym PID";return NULL;}
    SetLastError(0);file=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(file==INVALID_HANDLE_VALUE) {r->error=GetLastError();r->reason="Katalog Windows: nie otwarto pliku Notatnika do klasyfikacji";return NULL;}
    r->reason="Katalog Windows: błąd lub niepełny nagłówek DOS/PE Notatnika";SetLastError(0);
    if(!ReadFile(file,header,64,&n,NULL)) {r->error=GetLastError();goto fail;}
    if(n!=64 || header[0]!='M' || header[1]!='Z')goto fail;
    offset=(DWORD)header[60]|((DWORD)header[61]<<8)|((DWORD)header[62]<<16)|((DWORD)header[63]<<24);
    if(offset<64 || offset>1048576)goto fail;
    if(SetFilePointer(file,(LONG)offset,NULL,FILE_BEGIN)==0xffffffffUL) {r->error=GetLastError();goto fail;}
    SetLastError(0);if(!ReadFile(file,header,sizeof(header),&n,NULL)) {r->error=GetLastError();goto fail;}
    r->reason="Katalog Windows: plik nie spełnia wymagań PE32/i386 GUI EXE bez flag DLL/SYSTEM";
    if(n!=sizeof(header) || memcmp(header,"PE\0\0",4) || shortword(header+4)!=0x14c || shortword(header+20)<72 ||
       shortword(header+24)!=0x10b || shortword(header+92)!=2 || !(shortword(header+22)&2) ||
       (shortword(header+22)&0x3000)) goto fail;
    return file;
fail:CloseHandle(file);return NULL;
}
static int alive(HANDLE process,IbxEndResult *r)
{
    DWORD value;SetLastError(0);value=WaitForSingleObject(process,0);
    if(value==WAIT_TIMEOUT) return 1;
    if(value==WAIT_OBJECT_0) r->status=IBX_END_GONE;
    else { if(value==WAIT_FAILED) r->error=GetLastError();r->status=api_failure(r,IBX_END_FAILED); }
    return 0;
}
static IbxEndStatus verify_process(HWND owner,const IbxProcess *selected,IbxEndResult *r,int terminate)
{
    HANDLE process=NULL,application=NULL;PROCESSENTRY32 now,after;MODULEENTRY32 mod,mod_after;
    char win[MAX_PATH],sys[MAX_PATH],dir[MAX_PATH],sel[MAX_PATH],pn[MAX_PATH],mn[MAX_PATH],text[760];
    DWORD n,error;int found,protected_path;
    memset(r,0,sizeof(*r));r->pid=selected->entry.th32ProcessID;
    r->heap=(DWORD)selected->entry.th32DefaultHeapID;r->module_id=selected->entry.th32ModuleID;
    r->phase="PID";r->reason="Brak PID lub własny proces iBX";
    if(!r->pid || r->pid==GetCurrentProcessId()) {r->status=IBX_END_PROTECTED;goto finish;}
    r->reason="Nie potwierdzono katalogów Windows/System";
    r->phase="GetWindowsDirectoryA";SetLastError(0);n=GetWindowsDirectoryA(dir,sizeof(dir));
    if(!n || n>=sizeof(dir)) {if(!n)r->error=GetLastError();r->status=api_failure(r,IBX_END_IDENTITY);goto finish;}
    if(!path_check(r,5,dir,win))goto finish;
    r->phase="GetSystemDirectoryA";SetLastError(0);n=GetSystemDirectoryA(dir,sizeof(dir));
    if(!n || n>=sizeof(dir)) {if(!n)r->error=GetLastError();r->status=api_failure(r,IBX_END_IDENTITY);goto finish;}
    if(!path_check(r,6,dir,sys))goto finish;
    r->phase="normalizacja wyboru";if(!path_check(r,0,selected->entry.szExeFile,sel))goto finish;
    r->phase="ochrona wyboru";protected_path=ibx_protected_reason(r->pid,GetCurrentProcessId(),sel,win,sys);
    r->reason=ibx_protection_text(protected_path);
    if(protected_path && protected_path!=IBX_PROTECT_WINDOWS) {r->status=IBX_END_PROTECTED;goto finish;}
    r->phase="OpenProcess";SetLastError(0);
    process=OpenProcess(PROCESS_QUERY_INFORMATION|SYNCHRONIZE|(terminate?PROCESS_TERMINATE:0),FALSE,r->pid);
    if(!process) {
        r->error=GetLastError();r->status=api_failure(r,IBX_END_OPEN_FAILED);
        if(r->status!=IBX_END_UNAVAILABLE && lookup_checked(r->pid,&now,&error)==0)r->status=IBX_END_GONE;
        goto finish;
    }
    r->phase="Wait / przed snapshotem";if(!alive(process,r))goto finish;
    r->phase="Process32 / przed zgodą";found=lookup_checked(r->pid,&now,&r->error);
    if(found!=1) {r->status=found==0?IBX_END_GONE:api_failure(r,IBX_END_FAILED);goto finish;}
    r->phase="ID sterty/modułu / przed";if(!check(r,0,same_ids(&selected->entry,&now),"Zmiana lub brak ID procesu/sterty/modułu"))goto finish;
    r->phase="ścieżka procesu / przed";if(!path_check(r,1,now.szExeFile,pn))goto finish;
    if(!check(r,1,!lstrcmpiA(sel,pn),"Różne pełne ścieżki wyboru i procesu"))goto finish;
    r->phase="główny moduł / przed";
    if(!main_module(&now,&mod,r,0)) {r->status=api_failure(r,IBX_END_IDENTITY);goto finish;}
    r->phase="ścieżka modułu / przed";if(!path_check(r,2,mod.szExePath,mn))goto finish;
    if(!check(r,3,!lstrcmpiA(pn,mn),"Różne pełne ścieżki procesu i głównego modułu"))goto finish;
    r->phase="Wait / po snapshotach";if(!alive(process,r))goto finish;
    if(protected_path==IBX_PROTECT_WINDOWS) {
        r->phase="charakter aplikacji Windows";application=notepad_file(r->pid,pn,win,r);
        if(!application) {r->status=api_failure(r,IBX_END_PROTECTED);goto finish;}
        r->reason="Potwierdzony zwykły Notatnik: pełna tożsamość, okno i PE32 GUI";
    } else r->reason="Potwierdzona tożsamość i brak chronionej klasy celu";
    check(r,4,1,"");
    if(!terminate) {r->status=IBX_END_OK;r->phase="tożsamość potwierdzona; bez operacji";goto finish;}
    wsprintfA(text,"Zakończyć proces?\r\n\r\n%s\r\nPID: %lu (0x%08lX)\r\n\r\nNiezapisane dane mogą zostać utracone.",pn,r->pid,r->pid);
    r->phase="potwierdzenie";
    if(MessageBoxA(owner,text,"iBX — zakończenie procesu",MB_YESNO|MB_ICONWARNING|MB_DEFBUTTON2)!=IDYES) {r->status=IBX_END_CANCELLED;goto finish;}
    r->phase="Wait / po zgodzie";if(!alive(process,r))goto finish;
    r->phase="Process32 / po zgodzie";found=lookup_checked(r->pid,&after,&r->error);
    if(found!=1) {r->status=found==0?IBX_END_GONE:api_failure(r,IBX_END_FAILED);goto finish;}
    r->phase="ID sterty/modułu / po";if(!check(r,5,same_ids(&now,&after),"Zmiana lub brak ID po zgodzie"))goto finish;
    r->phase="ścieżka procesu / po";if(!path_check(r,3,after.szExeFile,sel))goto finish;
    if(!check(r,6,!lstrcmpiA(sel,pn),"Zmiana pełnej ścieżki procesu po zgodzie"))goto finish;
    r->phase="główny moduł / po";
    if(!main_module(&after,&mod_after,r,1)) {r->status=api_failure(r,IBX_END_IDENTITY);goto finish;}
    r->phase="ścieżka modułu / po";if(!path_check(r,4,mod_after.szExePath,mn))goto finish;
    if(!check(r,8,!lstrcmpiA(pn,mn) && mod.hModule==mod_after.hModule && mod.modBaseAddr==mod_after.modBaseAddr &&
       mod.modBaseSize==mod_after.modBaseSize,"Zmiana głównego modułu lub pełnej ścieżki po zgodzie"))goto finish;
    if(application) {
        AppCheck a;a.pid=r->pid;a.error=0;a.found=0;r->phase="okno Notatnika / po zgodzie";SetLastError(0);
        if(!EnumWindows(notepad_window,(LPARAM)&a) || !a.found) {r->error=a.error?a.error:GetLastError();r->status=IBX_END_IDENTITY;goto finish;}
    }
    r->phase="Wait / przed operacją";if(!alive(process,r))goto finish;
    r->phase="TerminateProcess";SetLastError(0);
    if(!TerminateProcess(process,1)) {r->error=GetLastError();r->status=api_failure(r,IBX_END_FAILED);goto finish;}
    r->requested=1;r->status=IBX_END_OK;
finish:
    if(application)CloseHandle(application);if(process)CloseHandle(process);
    return r->status;
}
IbxEndStatus ibx_process_end_checked(HWND owner,const IbxProcess *selected,IbxEndResult *r) {return verify_process(owner,selected,r,1);}
IbxEndStatus ibx_process_inspect(const IbxProcess *selected,IbxEndResult *r) {return verify_process(NULL,selected,r,0);}
const char *ibx_process_end_title(IbxEndStatus status)
{
    switch(status) {
    case IBX_END_OK:return "Potwierdzono";
    case IBX_END_CANCELLED:return "Anulowano";
    case IBX_END_PROTECTED:return "Proces chroniony";
    case IBX_END_IDENTITY:return "Niepotwierdzona tożsamość procesu";
    case IBX_END_GONE:return "Proces już nie istnieje";
    case IBX_END_OPEN_FAILED:return "Nieudane otwarcie uchwytu";
    case IBX_END_UNAVAILABLE:return "Funkcja niedostępna";
    default:return "Błąd wykonania operacji";
    }
}
void ibx_process_end_message(const IbxEndResult *r,char *out)
{
    char code[40];out[0]=0;if(r->status==IBX_END_OK || r->status==IBX_END_CANCELLED) return;
    if(r->error) wsprintfA(code,"%lu",r->error);else lstrcpyA(code,"brak kodu API");
    wsprintfA(out,"%s.\r\nEtap: %s\r\nPID: %lu (0x%08lX)\r\nSterta/moduł: %08lX / %08lX\r\nWin32: %s",ibx_process_end_title(r->status),r->phase,r->pid,r->pid,r->heap,r->module_id,code);
}
int ibx_process_end(HWND owner,const IbxProcess *selected,char *error)
{
    IbxEndResult result;ibx_process_end_checked(owner,selected,&result);
    ibx_process_end_message(&result,error);return result.status==IBX_END_OK;
}
