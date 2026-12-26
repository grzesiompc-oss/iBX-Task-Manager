#include "swap.h"
#include <string.h>
#include "swap_oem.h"
static const char *names[]={"VMM\\cpgSwapfile","VMM\\cpgSwapfileInUse","VMM\\cpgSwapfileDefective"};
static const char *descriptions[]={
    "Rozmiar pliku wymiany w bajtach.",
    "Liczba aktualnie używanych bajtów w pliku wymiany.",
    "Liczba bajtów w pliku wymiany, które są fizycznie uszkodzone na nośniku. Miejsce na plik wymiany jest przydzielane w ramkach 4K; uszkodzenie pojedynczego sektora powoduje, że cała ramka jest zaznaczana jako uszkodzona."};
static int space(unsigned c) { return c==' ' || c=='\t' || c=='\r' || c=='\n'; }
/* Tylko białe znaki / wielkość ASCII; bez usuwania negacji lub zgadywania jednostki. */
static int normalize(const char *text,DWORD bytes,char *out)
{
    DWORD i=0,end,j=0;unsigned c;int gap=0;
    while(i<bytes && text[i]) ++i;
    if(i==bytes) return 0;
    end=i;while(i<bytes) if(text[i++]) return 0;
    i=0;while(i<end && space((unsigned char)text[i])) ++i;
    while(i<end) {
        c=(unsigned char)text[i++];
        if(space(c)) {gap=1;continue;}
        if(gap && j) out[j++]=' ';
        gap=0;out[j++]=(char)(c>='A'&&c<='Z'?c+32:c);
    }
    out[j]=0;return 1;
}
static int documented(unsigned i,const char *text,DWORD bytes)
{
    char actual[512],expected[512];
    if(!normalize(text,bytes,actual)) return 0;
    normalize(descriptions[i],(DWORD)strlen(descriptions[i])+1,expected);
    if(!strcmp(actual,expected)) return 1;
    normalize(descriptions_oem[i],(DWORD)strlen(descriptions_oem[i])+1,expected);
    return !strcmp(actual,expected)?2:0;
}
static int raw(HKEY k,unsigned i,DWORD *v,IbxSwapDiagnostic *d,unsigned phase)
{
    DWORD n=4,type=0;LONG rc=RegQueryValueExA(k,names[i],NULL,&type,(BYTE*)v,&n);
    if(d) {
        d->phase=phase;d->error=(DWORD)rc;d->type=type;d->bytes=n;
        d->reason=rc?IBX_SW_QUERY:(type!=REG_BINARY&&type!=REG_DWORD)?IBX_SW_TYPE:n!=4?IBX_SW_SIZE:IBX_SW_VALID;
    }
    if(rc || n!=4 || (type!=REG_BINARY && type!=REG_DWORD)) return 0;
    if(d) d->raw=*v;
    return 1;
}
void ibx_swap_init(IbxSwapSource *s)
{
    unsigned i,encoding;HKEY k;char path[160],text[512],meta[16],clean[16];DWORD n,type;LONG rc;
    IbxSwapDiagnostic *d;
    memset(s,0,sizeof(*s));s->current.percent=IBX_NA;
    for(i=0;i<3;++i) {
        d=&s->diagnostic[i];d->metadata=IBX_SW_META_OPEN;
        wsprintfA(path,"System\\CurrentControlSet\\Control\\PerfStats\\Enum\\%s",names[i]);
        rc=RegOpenKeyExA(HKEY_LOCAL_MACHINE,path,0,KEY_READ,&k);
        if(rc!=ERROR_SUCCESS) {d->error=(DWORD)rc;d->reason=d->metadata;continue;}
        n=sizeof(meta);type=0;memset(meta,0,sizeof(meta));
        rc=RegQueryValueExA(k,"Differentiate",NULL,&type,(BYTE*)meta,&n);
        ibx_copy(d->differentiate,meta,sizeof(d->differentiate));
        d->metadata=rc?IBX_SW_META_DIFF:IBX_SW_SEMANTIC;d->error=(DWORD)rc;d->type=type;d->bytes=n;
        if(!rc && type==REG_SZ && n && n<=sizeof(meta) && normalize(meta,n,clean) && !strcmp(clean,"false")) {
            n=sizeof(text);type=0;memset(text,0,sizeof(text));
            rc=RegQueryValueExA(k,"Description",NULL,&type,(BYTE*)text,&n);
            ibx_copy(d->description,text,sizeof(d->description));
            d->metadata=rc?IBX_SW_META_DESC:IBX_SW_UNIT;d->error=(DWORD)rc;d->type=type;d->bytes=n;d->description_bytes=n;
            if(!rc && type==REG_SZ && n && n<=sizeof(text) && (encoding=documented(i,text,n))!=0) {s->semantic|=1u<<i;d->metadata=IBX_SW_READY;d->encoding=encoding;}
        }
        d->reason=d->metadata;RegCloseKey(k);
    }
}
void ibx_swap_close(IbxSwapSource *s)
{
    HKEY k;DWORD v;unsigned i;
    if(s->data) RegCloseKey(s->data);
    s->data=NULL;
    if(s->started && RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StopStat",0,KEY_READ,&k)==ERROR_SUCCESS) {
        for(i=0;i<3;++i) if(s->started&(1u<<i)) raw(k,i,&v,NULL,0);
        RegCloseKey(k);
    }
    s->started=0;s->attempted=0;
}
void ibx_swap_demand(IbxSwapSource *s,int needed)
{
    HKEY k;DWORD v;unsigned i;LONG rc;
    if(!needed) {ibx_swap_close(s);return;}
    if(s->attempted) return;
    s->attempted=1;if(!s->semantic) return;
    rc=RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StartStat",0,KEY_READ,&k);
    if(rc) {
        for(i=0;i<3;++i) if(s->semantic&(1u<<i)) {s->diagnostic[i].reason=IBX_SW_START;s->diagnostic[i].phase=1;s->diagnostic[i].error=(DWORD)rc;}
        return;
    }
    for(i=0;i<3;++i) if((s->semantic&(1u<<i)) && raw(k,i,&v,&s->diagnostic[i],1)) s->started|=1u<<i;
    RegCloseKey(k);
    if(s->started) {
        rc=RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StatData",0,KEY_READ,&s->data);
        if(rc) {
            s->data=NULL;
            for(i=0;i<3;++i) if(s->started&(1u<<i)) {s->diagnostic[i].reason=IBX_SW_DATA_OPEN;s->diagnostic[i].error=(DWORD)rc;}
        }
    }
}
void ibx_swap_sample(IbxSwapSource *s)
{
    DWORD v;unsigned i;IbxSwap value;
    memset(&value,0,sizeof(value));
    if(s->data) for(i=0;i<3;++i) if(s->started&(1u<<i)) {
        ++s->reads;
        if(raw(s->data,i,&v,&s->diagnostic[i],2)) {
            if(i==0) value.allocated=v;else if(i==1) value.used=v;else value.defective=v;
            value.valid|=1u<<i;
        }
    }
    ibx_swap_compute(&value);s->current=value;
}
void ibx_swap_info(const IbxSwapSource *s,unsigned i,char *out)
{
    const IbxSwapDiagnostic *d;const char *reason;
    static const char *reasons[]={"metadane poprawne","brak klucza metadanych","błąd Differentiate","semantyka niepotwierdzona",
        "błąd Description","jednostka/opis niepotwierdzone","nie otwarto StartStat","nie otwarto StatData",
        "błąd odczytu wartości","nieobsługiwany typ","nieprawidłowa długość","wartość 4 B poprawna"};
    if(i>=3) {out[0]=0;return;}d=&s->diagnostic[i];reason=d->reason<=IBX_SW_VALID?reasons[d->reason]:"N/D";
    wsprintfA(out,"%s\r\nOstatnia próba: %s\r\nFaza: %s; kod API: %lu\r\nTyp: %lu; bajty: %lu; surowe: %08lX\r\nDifferentiate: %s\r\nDescription (%lu B, kodowanie %u): %s\r\n\r\nMaski metadane/start/ważne: %u/%u/%u\r\nBajty są jednostką tylko przy rozpoznanym opisie.\r\nDiagnostyka używa danych z ostatniej rundy.",names[i],reason,d->phase==0?"metadane":d->phase==1?"StartStat":"StatData",d->error,d->type,d->bytes,d->raw,d->differentiate,d->description_bytes,d->encoding,d->description,s->semantic,s->started,s->current.valid);
}
