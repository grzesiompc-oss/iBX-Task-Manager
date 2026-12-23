#include "swapconfig.h"
#include <string.h>
int ibx_swapconfig_number(const char *p,DWORD *out)
{
    DWORD v=0,d;int found=0;while(*p==' ' || *p=='\t')++p;
    while(*p>='0' && *p<='9') {found=1;d=(DWORD)(*p++-'0');if(v>(0xffffffffUL-d)/10)return 0;v=v*10+d;}
    while(*p==' ' || *p=='\t')++p;
    if(!found || *p || !v || v==0xffffffffUL)return 0;*out=v;return 1;
}
typedef struct {int section,seen,bad,paging;unsigned line,problem_line;char value[64],paging_value[32];} IniCheck;
static void trim(char *p)
{
    size_t n;char *b=p;while(*b==' ' || *b=='\t')++b;if(b!=p)memmove(p,b,strlen(b)+1);
    n=strlen(p);while(n && (p[n-1]==' ' || p[n-1]=='\t' || p[n-1]=='\r'))p[--n]=0;
}
static void ini_line(IniCheck *c,char *p)
{
    char *eq;size_t n;++c->line;trim(p);if(!*p || *p==';')return;
    if(*p=='[') {c->section=!lstrcmpiA(p,"[386Enh]");return;}
    if(!c->section)return;eq=strchr(p,'=');if(!eq)return;
    *eq++=0;trim(p);trim(eq);
    if(!lstrcmpiA(p,"Paging") && *eq) {c->paging|=lstrcmpiA(eq,"on")!=0;c->problem_line=c->line;if(strlen(eq)<sizeof(c->paging_value))lstrcpyA(c->paging_value,eq);} /* Nie zgadujemy semantyki wartosci specjalnych. */
    if(lstrcmpiA(p,"MaxPagingFileSize"))return;
    if(c->seen++) {c->bad=IBX_SC_DUPLICATE;c->problem_line=c->line;return;}
    n=strlen(eq);if(n>=2 && (eq[0]=='\"' || eq[0]=='\'') && eq[n-1]==eq[0]) {memmove(eq,eq+1,n-2);eq[n-2]=0;}
    if(strlen(eq)>=sizeof(c->value)) {c->bad=IBX_SC_VALUE_LONG;c->problem_line=c->line;}else lstrcpyA(c->value,eq);
}
void ibx_swapconfig_read(IbxSwapConfig *s)
{
    UINT n;HANDLE file;char buf[256],line[512];DWORD bytes,total=0,k;BOOL ok=TRUE;unsigned used=0;IniCheck check;
    memset(s,0,sizeof(*s));memset(&check,0,sizeof(check));SetLastError(0);n=GetWindowsDirectoryA(s->path,sizeof(s->path));
    if(!n || n>=MAX_PATH-12) {s->reason=IBX_SC_PATH;s->error=n?ERROR_MORE_DATA:GetLastError();s->api_error=n?0:s->error;return;}lstrcatA(s->path,"\\SYSTEM.INI");
    /* Potwierdzamy czytelnosc i brak klucza. Plik trzymany bez FILE_SHARE_WRITE.
       Brak dostepu do pliku wymiany, brak zapisu INI. */
    SetLastError(0);file=CreateFileA(s->path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(file==INVALID_HANDLE_VALUE) {s->reason=IBX_SC_OPEN;s->api_error=s->error=GetLastError();return;}
    do {
        ok=ReadFile(file,buf,sizeof(buf),&bytes,NULL);if(!ok) {s->reason=IBX_SC_READ;s->api_error=s->error=GetLastError();break;}total+=bytes;
        for(k=0;k<bytes;++k) {
            if(!buf[k]) {check.bad=IBX_SC_NUL;check.problem_line=check.line+1;break;}
            if(buf[k]=='\n') {line[used]=0;ini_line(&check,line);used=0;}
            else if(used<sizeof(line)-1)line[used++]=buf[k];else {check.bad=IBX_SC_LINE;check.problem_line=check.line+1;}
        }
    } while(bytes && total<=65536 && !check.bad);
    if(used) {line[used]=0;ini_line(&check,line);}
    /* Raw API pobieramy takze po odmowie parsera, bez nadawania mu waznosci.
       Pozwala to odroznic puste ustawienie od odrzucenia przed zapytaniem. */
    n=GetPrivateProfileStringA("386Enh","MaxPagingFileSize","{IBX-MISSING}",s->raw,sizeof(s->raw),s->path);
    if(!ok) { /* Zachowaj rzeczywisty kod ReadFile. */ }
    else if(!total || total>65536) {s->reason=IBX_SC_SIZE;s->error=ERROR_INVALID_DATA;}
    else if(check.bad) {s->reason=(unsigned)check.bad;s->error=ERROR_INVALID_DATA;}
    else if(check.paging) {s->reason=IBX_SC_PAGING;s->error=ERROR_INVALID_DATA;}
    else if(n>=sizeof(s->raw)-1) {s->reason=IBX_SC_PROFILE_LONG;s->error=ERROR_MORE_DATA;}
    else if(!check.seen && !strcmp(s->raw,"{IBX-MISSING}")) {s->state=2;s->reason=IBX_SC_AUTO_MISSING;}
    else if(check.seen && !strcmp(s->raw,check.value)) {
        if(ibx_swapconfig_number(s->raw,&s->kib)) {s->state=1;s->reason=IBX_SC_LIMIT;}
        else {s->reason=IBX_SC_INVALID;s->error=ERROR_INVALID_DATA;}
    } else {s->reason=IBX_SC_MISMATCH;s->error=ERROR_INVALID_DATA;}
    if(!CloseHandle(file)) {s->state=0;s->reason=IBX_SC_CLOSE;s->api_error=s->error=GetLastError();}
}
const char *ibx_swapconfig_reason(unsigned r)
{
    static const char *reasons[]={"Nie odczytano","Jawny limit dziesiętny KiB, plik zgodny z API","Potwierdzony brak maksimum; Paging brak/on, plik zgodny z API","Nie ustalono katalogu Windows","Nie otwarto SYSTEM.INI","Błąd ReadFile","Pusty lub za duży plik","NUL w pliku","Za długa linia INI","Powtórzony MaxPagingFileSize","Za długa wartość MaxPagingFileSize","Niepotwierdzona semantyka Paging; brak zgody na klasyfikację","Obcięty wynik API profilu","Niezgodność obecności/treści pliku i API","Nieprawidłowa lub niepotwierdzona wartość specjalna maksimum","Błąd zamknięcia pliku"};
    return r<sizeof(reasons)/sizeof(reasons[0])?reasons[r]:"Nieznana przyczyna";
}

void ibx_swapconfig_text(const IbxSwapConfig *s,char *out)
{
    if(s && s->state==1)wsprintfA(out,"%lu KiB",s->kib);
    else lstrcpyA(out,s && s->state==2?"Automatyczna":"N/D");
}
