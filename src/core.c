#include "core.h"
#include <string.h>
void ibx_copy(char *out, const char *s, size_t cap)
{
    size_t i=0;
    if (!cap) return;
    while (i+1<cap && s[i]) { out[i]=s[i]; ++i; }
    out[i]=0;
}
static unsigned lower(unsigned c) { return c>='A' && c<='Z' ? c+32 : c; }
static int equal(const char *a, const char *b)
{
    while (*a && lower((unsigned char)*a)==lower((unsigned char)*b)) { ++a; ++b; }
    return lower((unsigned char)*a)==lower((unsigned char)*b);
}
static int below(const char *path, const char *dir)
{
    if (!*dir) return 1;
    while (*dir) {
        if (lower((unsigned char)*path++)!=lower((unsigned char)*dir++)) return 0;
    }
    return *path=='\\' || *path==0;
}
uint32_t ibx_percent(uint32_t used, uint32_t total)
{
    if (!total || used>total) return IBX_NA;
    return (uint32_t)(((uint64_t)used*100)/total);
}
uint32_t ibx_counter(int ok, uint32_t type, uint32_t bytes, uint32_t value)
{
    return ok && (type==3 || type==4) && bytes==4 && value<=100 ? value : IBX_NA;
}
int ibx_false(int ok, uint32_t type, uint32_t bytes, const char *v)
{
    return ok && type==1 && bytes==6 && !memcmp(v,"FALSE\0",6);
}
int ibx_interval(const char *text, uint32_t *value)
{
    uint32_t n=0;
    unsigned count=0;
    if (!*text) return 0;
    while (*text) {
        if (*text<'0' || *text>'9' || ++count>5) return 0;
        n=n*10+(unsigned)(*text++-'0');
    }
    if (n<250 || n>10000) return 0;
    *value=n; return 1;
}
unsigned ibx_demand(int visible, unsigned tab, unsigned tray_mask)
{
    unsigned r=0;
    if (tray_mask&1) r|=IBX_CPU;
    if (tray_mask&2) r|=IBX_MEM;
    if (tray_mask&4) r|=IBX_RES;
    if (visible && tab==3) r|=IBX_MEM|IBX_CPU|IBX_RES|IBX_SWAP;
    return r;
}
uint32_t ibx_age(uint32_t now, uint32_t old) { return now-old; }
void ibx_history_add(IbxHistory *h, const IbxPoint *point)
{
    h->point[h->next]=*point;
    h->next=(h->next+1)%IBX_HISTORY;
    if (h->count<IBX_HISTORY) ++h->count;
}
int ibx_same_identity(uint32_t p, uint32_t h, uint32_t m, const char *s,
                      uint32_t p2, uint32_t h2, uint32_t m2, const char *s2)
{
    return p && p==p2 && h && h==h2 && m && m==m2 && *s && equal(s,s2);
}
int ibx_protected_reason(uint32_t pid, uint32_t self, const char *path,
                  const char *win, const char *sys)
{
    const char *name=path;
    const char *s;
    unsigned i;
    static const char *critical[]={"kernel32.dll","kernel32.exe","explorer.exe","mprexe.exe",
        "msgsrv32.exe","mmtask.tsk","wininit.exe","winlogon.exe","system",
        "systray.exe","spool32.exe","rpcss.exe","rundll.exe","rundll32.exe",
        "pstores.exe","taskmon.exe","wmiexe.exe","scanregw.exe","internat.exe",
        "services.exe","csrss.exe","smss.exe","lsass.exe","win386.exe"};
    if(!pid || pid==self)return IBX_PROTECT_PID;
    if(!path[0] || !win[0] || !sys[0])return IBX_PROTECT_PATH;
    /* Nie rozstrzygamy względnych, UNC ani skróconych ścieżek. */
    if (!((path[0]>='A'&&path[0]<='Z')||(path[0]>='a'&&path[0]<='z')) ||
        path[1]!=':' || path[2]!='\\' || strstr(path,"..") || strchr(path,'~') ||
        strchr(path,'/')) return IBX_PROTECT_PATH;
    for (s=path; *s; ++s) if (*s=='\\') name=s+1;
    for (i=0;i<sizeof(critical)/sizeof(critical[0]);++i) if (equal(name,critical[i])) return IBX_PROTECT_CRITICAL;
    s=strrchr(name,'.');
    if(!s || !equal(s,".exe")) return IBX_PROTECT_TYPE;
    if(below(path,sys)) return IBX_PROTECT_SYSTEM;
    if(below(path,win)) return IBX_PROTECT_WINDOWS;
    return IBX_PROTECT_NONE;
}
const char *ibx_protection_text(int r)
{
    static const char *names[]={"Brak chronionej klasy celu","PID 0 lub własny proces iBX","Niepewna lub niepełna ścieżka",
       "Nazwa krytycznego komponentu Windows","Katalog systemowy Windows","Katalog Windows: wymagana dodatkowa klasyfikacja","Plik nie jest aplikacją EXE"};
    return r>=0 && r<7?names[r]:"Nieznana przyczyna ochrony";
}
int ibx_protected(uint32_t pid,uint32_t self,const char *path,const char *win,const char *sys)
{
    return ibx_protected_reason(pid,self,path,win,sys)!=IBX_PROTECT_NONE;
}
unsigned ibx_level(uint32_t value)
{
    return value<=100 ? (unsigned)((value*12+50)/100) : 13;
}
uint32_t ibx_cpu_display(uint32_t raw,int strict)
{
    return !strict && raw<=100 ? raw : IBX_NA;
}
void ibx_uptime_observe(IbxUptime *u,uint32_t tick)
{
    if(u->initialized && tick<u->last) ++u->wraps;
    u->last=tick;u->initialized=1;
}
void ibx_uptime_parts(const IbxUptime *u,uint32_t *days,unsigned *hours,unsigned *minutes,unsigned *seconds)
{
    uint64_t all=(((uint64_t)u->wraps<<32)|u->last)/1000;
    *days=(uint32_t)(all/86400);*hours=(unsigned)((all/3600)%24);
    *minutes=(unsigned)((all/60)%60);*seconds=(unsigned)(all%60);
}
void ibx_swap_compute(IbxSwap *s)
{
    s->valid&=7;s->percent=IBX_NA;s->free_bytes=0;
    if((s->valid&3)!=3 || s->used>s->allocated) return;
    if(s->allocated) { s->percent=ibx_percent(s->used,s->allocated);s->valid|=16; }
    if((s->valid&4) && s->defective<=s->allocated-s->used) {
        s->free_bytes=s->allocated-s->used-s->defective;s->valid|=8;
    }
}
void ibx_panel_layout(int width,int height,IbxRect *p)
{
    int x=width/2,y=height/2;
    p[0].left=4;p[0].top=4;p[0].right=x-3;p[0].bottom=y-3;
    p[1].left=x+3;p[1].top=4;p[1].right=width-4;p[1].bottom=y-3;
    p[2].left=4;p[2].top=y+3;p[2].right=x-3;p[2].bottom=height-4;
    p[3].left=x+3;p[3].top=y+3;p[3].right=width-4;p[3].bottom=height-4;
}
