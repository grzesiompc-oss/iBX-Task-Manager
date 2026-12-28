/* Source/OS/format are separate from conservative record protection.
   No allowlist of applications; no command is executed or expanded. */
#include "startup.h"
#include <string.h>
static unsigned width(const char *p) {return (BYTE)*p>=128 && IsDBCSLeadByte((BYTE)*p)?(p[1]?2:0):1;}
static int blank(char c) {return c==' ' || c=='\t';}
static int word(const char **at,char *out)
{
    const char *p=*at;unsigned used=0,n,j,w;int quote=0;
    while(blank(*p))++p;if(!*p) {*at=p;*out=0;return 0;}
    while(*p && (quote || !blank(*p))) {
        w=width(p);if(!w)return -1;
        if(w==2) {out[used++]=*p++;out[used++]=*p++;continue;}
        n=0;while(*p=='\\') {++n;++p;}
        if(*p=='"') {
            for(j=0;j<n/2;++j)out[used++]='\\';
            if(n&1) {out[used++]='"';++p;}
            else if(quote && p[1]=='"') {out[used++]='"';p+=2;}
            else {quote=!quote;++p;}
        } else {
            for(j=0;j<n;++j)out[used++]='\\';
            if(!*p || (!quote && blank(*p)))break;
            w=width(p);if(!w)return -1;out[used++]=*p++;if(w==2)out[used++]=*p++;
        }
    }
    out[used]=0;*at=p;return quote?-1:1;
}
static int member(const char *name,const char *const *list,unsigned count)
{unsigned j;for(j=0;j<count;++j)if(!lstrcmpiA(name,list[j]))return 1;return 0;}
const char *ibx_startup_policy(const IbxStartup *s,const IbxStartupItem *i)
{
    static const char *const names[]={"ScanRegistry","TaskMonitor","PCHealth","SystemTray","LoadPowerProfile","internat.exe","Hidserv",
        "SchedulingAgent","StateMgr","CriticalUpdate","MSConfigReminder","System","Windows","Winlogon","UserInit","ScanDisk","LoadQM"};
    static const char *const executables[]={"scanregw.exe","scanreg.exe","taskmon.exe","pchschd.exe","systray.exe","internat.exe","hidserv.exe",
        "mstask.exe","statemgr.exe","wininit.exe","win.com","explorer.exe","rundll.exe","rundll32.exe","regedit.exe","msconfig.exe",
        "scandiskw.exe","winmgmt.exe","regsvr32.exe","command.com","cmd.exe","wscript.exe","cscript.exe","mshta.exe"};
    char exe[1024],arg[1024],prefix[MAX_PATH];const char *p,*base,*component;unsigned j,w,n;int parsed;
    if(!memchr(i->name,0,sizeof(i->name)) || !i->name[0])return "Pusta, domyślna lub niepełna nazwa wartości";
    if(!i->valid || i->type!=REG_SZ || i->bytes<2 || i->bytes>sizeof(i->command) || i->command[i->bytes-1] ||
       strlen(i->command)!=i->bytes-1)return "Niepełne, za długie lub uszkodzone dane REG_SZ";
    for(j=0;i->name[j];) {w=width(i->name+j);if(!w || ((BYTE)i->name[j]<32))return "Nieprawidłowa lub niejednoznaczna nazwa ANSI";j+=w;}
    for(j=0;i->command[j];) {w=width(i->command+j);if(!w || ((BYTE)i->command[j]<32 && i->command[j]!='\t'))return "Nieprawidłowe bajty polecenia ANSI";j+=w;}
    if(i->name[0]=='*' || member(i->name,names,sizeof(names)/sizeof(names[0])))return "Chroniona tożsamość wpisu systemowego lub zależnego";
    p=i->command;if(word(&p,exe)!=1 || !exe[0])return "Puste lub niejednoznacznie cytowane polecenie";
    do {parsed=word(&p,arg);if(parsed<0)return "Niezamknięte cudzysłowy argumentów";}while(parsed>0);
    base=component=exe;
    for(j=0;exe[j];) {
        w=width(exe+j);if(!w)return "Nieprawidłowe ANSI polecenia";
        if(w==1) {
            if(exe[j]==':' && j!=1)return "Niejednoznaczna ścieżka programu";
            if((BYTE)exe[j]<32 || exe[j]=='/' || exe[j]=='%' || exe[j]=='~' || exe[j]=='"' || exe[j]=='<' || exe[j]=='>' || exe[j]=='|' || exe[j]=='*' || exe[j]=='?')return "Niejednoznaczne, pośrednie lub nieobsługiwane polecenie";
            if(exe[j]=='\\') {
                n=(unsigned)(exe+j-component);if(!n || component[n-1]==' ' || component[n-1]=='.')return "Niejednoznaczna ścieżka polecenia";
                base=component=exe+j+1;
            }
        }j+=w;
    }
    n=(unsigned)strlen(base);
    if(n<5 || (lstrcmpiA(base+n-4,".exe") && lstrcmpiA(base+n-4,".com")))return "Brak jednoznacznego programu EXE/COM — tylko odczyt";
    if(member(base,executables,sizeof(executables)/sizeof(executables[0])))return "Chronione polecenie systemowe, interpreter lub pośredni loader";
    if(base!=exe) {
        if(!((exe[0]>='A'&&exe[0]<='Z') || (exe[0]>='a'&&exe[0]<='z')) || exe[1]!=':' || exe[2]!='\\')return "Względna lub zdalna ścieżka programu — tylko odczyt";
        if(!s->windows_dir[0])return "Nie ustalono katalogu Windows — tylko odczyt";
        n=(unsigned)strlen(s->windows_dir);if(strlen(exe)>=n && n<MAX_PATH) {
            memcpy(prefix,exe,n);prefix[n]=0;
            if(!lstrcmpiA(prefix,s->windows_dir) && (exe[n]=='\\' || exe[n]==0))return "Program w katalogu systemu Windows — chroniony kontekst";
        }
    } else if(strchr(exe,':'))return "Nieprawidłowa tożsamość programu";
    return NULL;
}
