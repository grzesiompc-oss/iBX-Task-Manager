/* Read-only path/resource discovery adapted from own MIT IBXMON v0.1.0.
   No monitor, log, sort buffers or file write/move code is imported. */
#include "startup.h"
#include <shlobj.h>
#include <winver.h>
#include <string.h>
static unsigned width(const char *p) {return (BYTE)*p>=128 && IsDBCSLeadByte((BYTE)*p)?(p[1]?2:0):1;}
static int last_slash(const char *p)
{unsigned j=0,w;int last=-1;while(p[j]) {w=width(p+j);if(!w)return -2;if(w==1&&p[j]=='\\')last=(int)j;j+=w;}return last;}
static int local(const char *p)
{
    char root[4];UINT drive;
    if(strlen(p)<3 || !((p[0]>='A'&&p[0]<='Z') || (p[0]>='a'&&p[0]<='z')) || p[1]!=':' || p[2]!='\\' || last_slash(p)==-2)return 0;
    memcpy(root,p,3);root[3]=0;drive=GetDriveTypeA(root);return drive==2 || drive==3;
}
static int join(char *out,const char *parent,const char *leaf)
{
    unsigned n=(unsigned)strlen(parent),m=(unsigned)strlen(leaf),slash=n&&last_slash(parent)!=(int)n-1;
    if(n+m+slash>=MAX_PATH)return 0;memcpy(out,parent,n);if(slash)out[n++]='\\';memcpy(out+n,leaf,m+1);return 1;
}
static int fallback(HKEY hive,const char *name,char *path)
{
    HKEY key;DWORD type=0,n=MAX_PATH;LONG e,closed;
    e=RegOpenKeyExA(hive,"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders",0,KEY_QUERY_VALUE,&key);if(e)return 0;
    memset(path,0,MAX_PATH);e=RegQueryValueExA(key,name,NULL,&type,(BYTE*)path,&n);closed=RegCloseKey(key);
    return !e && !closed && type==REG_SZ && n>1 && n<=MAX_PATH && !path[n-1] && strlen(path)==n-1;
}
static int component(char *out)
{
    char system[MAX_PATH],path[MAX_PATH];DWORD n,size,j,at;HMODULE module;HRSRC resource;HGLOBAL memory;
    const BYTE *data;VS_FIXEDFILEINFO fixed;int length,ok=0;static const char name[]="VS_VERSION_INFO";
    n=GetSystemDirectoryA(system,sizeof(system));if(!n || n>=sizeof(system) || !local(system) || !join(path,system,"MSCONFIG.EXE"))return 0;
    module=LoadLibraryExA(path,NULL,LOAD_LIBRARY_AS_DATAFILE);if(!module)return 0;
    resource=FindResourceA(module,MAKEINTRESOURCEA(1),RT_VERSION);if(!resource)goto done;
    size=SizeofResource(module,resource);if(size<92 || size>65536)goto done;
    memory=LoadResource(module,resource);if(!memory)goto done;data=(const BYTE*)LockResource(memory);if(!data)goto done;
    if((DWORD)(data[0]|((DWORD)data[1]<<8))>size || (DWORD)(data[0]|((DWORD)data[1]<<8))<92 || (data[2]|((DWORD)data[3]<<8))<sizeof(fixed) || data[4] || data[5])goto done;
    for(j=0;j<sizeof(name);++j)if(data[6+j*2]!=(BYTE)name[j] || data[7+j*2])goto done;
    at=(6+sizeof(name)*2+3)&~3UL;if(at+sizeof(fixed)>size)goto done;memcpy(&fixed,data+at,sizeof(fixed));
    if(fixed.dwSignature!=0xFEEF04BDUL || fixed.dwFileVersionMS!=0x0004005AUL || fixed.dwFileVersionLS!=3000)goto done;
    length=LoadStringA(module,3,out,MAX_PATH);if(length<=0 || length>=MAX_PATH-1)goto done;
    if(!strcmp(out,".") || !strcmp(out,"..") || out[length-1]==' ' || out[length-1]=='.')goto done;
    for(j=0;out[j];) {
        unsigned w=width(out+j);if(!w)goto done;
        if(w==1 && ((BYTE)out[j]<32 || strchr("\\/:*?\"<>|",out[j])))goto done;j+=w;
    }ok=1;
done:if(!FreeLibrary(module))ok=0;return ok;
}
static void issue(IbxStartup *s,DWORD error) {++s->errors;s->error=error?error:ERROR_INVALID_DATA;}
static void placeholder(IbxStartup *s,unsigned role,const char *label,const char *path,int valid)
{
    IbxStartupItem *i=ibx_startup_append(s);if(!i)return;
    i->source=IBX_START_USER_FOLDER+role;i->disabled=role>=2;i->valid=valid;
    lstrcpyA(i->name,valid==-2?"Folder nieobecny":valid==-3?"Folder pusty":"N/D — brak pełnych danych folderu");
    wsprintfA(i->location,"%s: %s",label,path?path:"N/D");lstrcpyA(i->command,path?path:"N/D — nieznana ścieżka lub wersja MSConfig");
}
static void observe(IbxStartup *s,unsigned role,const char *label,const char *path)
{
    char pattern[MAX_PATH],full[MAX_PATH];WIN32_FIND_DATAA data;HANDLE find;DWORD e;unsigned count=0,steps=0,before=s->errors;IbxStartupItem *i;
    if(!join(pattern,path,"*")) {issue(s,ERROR_MORE_DATA);placeholder(s,role,label,path,0);return;}
    SetLastError(0);find=FindFirstFileA(pattern,&data);
    if(find==INVALID_HANDLE_VALUE) {
        e=GetLastError();if(e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND)placeholder(s,role,label,path,e==ERROR_PATH_NOT_FOUND?-2:-3);
        else {issue(s,e);placeholder(s,role,label,path,0);}return;
    }
    do {
        if(++steps>4096) {issue(s,ERROR_MORE_DATA);break;}
        if(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)continue;
        if(!memchr(data.cFileName,0,sizeof(data.cFileName)) || strlen(data.cFileName)>=256 || !join(full,path,data.cFileName)) {issue(s,ERROR_MORE_DATA);++s->omitted;continue;}
        ++count;i=ibx_startup_append(s);if(!i)continue;
        lstrcpyA(i->name,data.cFileName);lstrcpyA(i->command,full);wsprintfA(i->location,"%s: %s",label,path);
        i->source=IBX_START_USER_FOLDER+role;i->disabled=role>=2;i->valid=1;
    }while(FindNextFileA(find,&data));
    e=GetLastError();if(steps<=4096 && e!=ERROR_NO_MORE_FILES)issue(s,e);
    if(!FindClose(find))issue(s,GetLastError());if(!count)placeholder(s,role,label,path,s->errors==before?-3:0);
}
void ibx_startup_folders(IbxStartup *s)
{
    static const char *labels[]={"Autostart użytkownika","Autostart wspólny","Wyłączone użytkownika","Wyłączone wspólne"};
    char active[MAX_PATH],parent[MAX_PATH],disabled[MAX_PATH],name[MAX_PATH];unsigned role;int has_name,last;
    s->folders_unknown=0;has_name=s->me_run && component(name);
    for(role=0;role<2;++role) {
        active[0]=0;
        if((!SHGetSpecialFolderPathA(NULL,active,role?24:7,FALSE) && !fallback(role?HKEY_LOCAL_MACHINE:HKEY_CURRENT_USER,role?"Common Startup":"Startup",active)) || !local(active)) {
            s->folders_unknown|=(1U<<role)|(4U<<role);issue(s,ERROR_INVALID_DATA);
            placeholder(s,role,labels[role],NULL,0);placeholder(s,role+2,labels[role+2],NULL,0);continue;
        }
        observe(s,role,labels[role],active);
        lstrcpyA(parent,active);last=last_slash(parent);
        if(!has_name || last<2 || !parent[last+1])goto unknown;
        if(last==2)parent[3]=0;else parent[last]=0;
        if(!join(disabled,parent,name) || !lstrcmpiA(disabled,active))goto unknown;
        observe(s,role+2,labels[role+2],disabled);continue;
unknown:s->folders_unknown|=4U<<role;issue(s,ERROR_INVALID_DATA);placeholder(s,role+2,labels[role+2],NULL,0);
    }
}
