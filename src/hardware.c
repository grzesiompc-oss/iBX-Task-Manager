#include "hardware.h"
#include "core.h"
#include <string.h>
static void row(IbxHardware *h,const char *name,const char *value,const char *source)
{
    IbxHardwareRow *r;
    if(h->count==IBX_HW_ROWS) { h->truncated=1; return; }
    r=&h->rows[h->count++]; ibx_copy(r->name,name,sizeof(r->name));
    ibx_copy(r->value,value,sizeof(r->value)); ibx_copy(r->source,source,sizeof(r->source));
}
static int query_string(HKEY k,const char *name,char *out,DWORD capacity)
{
    DWORD type=0,size=capacity; LONG result;
    memset(out,0,capacity);
    result=RegQueryValueExA(k,name,NULL,&type,(BYTE*)out,&size);
    return result==ERROR_SUCCESS && type==REG_SZ && size && size<=capacity && out[size-1]==0;
}
static int enum_key(HKEY k,DWORD index,char *out,DWORD cap)
{
    DWORD length=cap; LONG rc=RegEnumKeyExA(k,index,out,&length,NULL,NULL,NULL,NULL);
    if(rc || length>=cap) return 0;
    out[length]=0; return 1;
}
static void clean(char *s)
{
    while(*s) { if((unsigned char)*s<32 || (unsigned char)*s>126) *s='?'; ++s; }
}
static void cache_descriptor(unsigned d,unsigned *li,unsigned *ld,unsigned *l2)
{
    /* Intel AP-485 rev.036, tabela 2-7: tylko jednoznaczne L1/L2, bez L3/TLB. */
    static const unsigned short table[][3]={
        {0x06,1,8},{0x08,1,16},{0x09,1,32},{0x30,1,32},
        {0x0a,2,8},{0x0c,2,16},{0x0d,2,16},{0x2c,2,32},
        {0x60,2,16},{0x66,2,8},{0x67,2,16},{0x68,2,32},
        {0x21,3,256},{0x39,3,128},{0x3a,3,192},{0x3b,3,128},{0x3c,3,256},{0x3d,3,384},{0x3e,3,512},
        {0x41,3,128},{0x42,3,256},{0x43,3,512},{0x44,3,1024},{0x45,3,2048},
        {0x48,3,3072},{0x4e,3,6144},{0x78,3,1024},{0x79,3,128},{0x7a,3,256},{0x7b,3,512},
        {0x7c,3,1024},{0x7d,3,2048},{0x7f,3,512},{0x82,3,256},{0x83,3,512},{0x84,3,1024},
        {0x85,3,2048},{0x86,3,512},{0x87,3,1024}};
    unsigned i,*slot;
    if(d==0xff) { *li=*ld=*l2=IBX_NA;return; }
    for(i=0;i<sizeof(table)/sizeof(table[0]);++i) if(d==table[i][0]) {
        slot=table[i][1]==1?li:table[i][1]==2?ld:l2;
        if(!*slot) *slot=table[i][2];else if(*slot!=table[i][2]) *slot=IBX_NA;
        return;
    }
}
static void cpu(IbxHardware *h)
{
    unsigned r[4],max,signature,features,family,model,ext,i,j,calls,li=0,ld=0,l2=0;
    char vendor[13],brand[49],value[280];
    h->cpuid_ok=ibx_cpu_available();
    if(!h->cpuid_ok || !ibx_cpuid_safe(0,r)) {
        h->cpuid_ok=0;row(h,"CPUID","N/D","Instrukcja niedostepna; proba ID/SEH");
        row(h,"Cache L1 / L2","N/D / N/D","Brak CPUID");
        row(h,"Cechy CPU","N/D","FPU/MMX/SSE/SSE2/3DNow!: brak CPUID");return;
    }
    ++h->cpuid_reads;memcpy(h->raw0,r,sizeof(r));max=r[0];h->max_leaf=max; memcpy(vendor,&r[1],4); memcpy(vendor+4,&r[3],4); memcpy(vendor+8,&r[2],4); vendor[12]=0;clean(vendor);
    ibx_copy(h->vendor,vendor,sizeof(h->vendor));
    row(h,"Producent CPU",vendor,"Odczyt instrukcji CPUID(0)");
    if(max>=1) {
        if(!ibx_cpuid_safe(1,r))return; ++h->cpuid_reads;memcpy(h->raw1,r,sizeof(r));signature=r[0];features=r[3];h->tsc=(features>>4)&1;family=(signature>>8)&15;model=(signature>>4)&15;
        if(family==6 || family==15) model|=((signature>>16)&15)<<4;
        if(family==15) family+=(signature>>20)&255;
        h->family=family;h->model=model;
        wsprintfA(value,"Family %u, model %u, stepping %u; %08lX",family,model,signature&15,(DWORD)signature);
        row(h,"Sygnatura CPU",value,"Odczyt CPUID(1)");
        if(!lstrcmpA(vendor,"GenuineIntel") && family==6) {
            if(model==3 || model==5) row(h,"Rodzina modelu","Intel Pentium II / rodzina P6","Obliczone z CPUID; wariant handlowy niepotwierdzony");
            else if(model==8) row(h,"Rodzina modelu","Intel P6 / Coppermine (model 8)","CPUID; wariant handlowy i wielkość cache odrębne");
            else if(model==7 || model==11) row(h,"Rodzina modelu","Intel Pentium III / rodzina P6","Obliczone z CPUID; wariant handlowy niepotwierdzony");
            else row(h,"Rodzina modelu","Intel P6","Obliczone z sygnatury CPUID");
        }
        wsprintfA(value,"FPU: %s; MMX: %s; SSE: %s; SSE2: %s; TSC: %s",(features&1)?"tak":"nie",(features&(1ul<<23))?"tak":"nie",(features&(1ul<<25))?"tak":"nie",(features&(1ul<<26))?"tak":"nie",h->tsc?"tak":"nie");
        row(h,"Cechy CPU",value,"CPUID: możliwości sprzętu; obsługa SSE przez OS niebadana");
    }
    ext=0;if(ibx_cpuid_safe(0x80000000u,r)) {++h->cpuid_reads;ext=r[0];}
    if(ext<0x80000000u || ext>0x80000100u)ext=0;h->max_ext=ext;
    if(ext>=0x80000001u && ibx_cpuid_safe(0x80000001u,r)) {
        ++h->cpuid_reads;memcpy(h->raw_ext,r,sizeof(r));row(h,"3DNow!",(r[3]&0x80000000u)?"tak":"nie","CPUID(80000001), EDX bit 31");
    } else row(h,"3DNow!","N/D","Brak rozszerzonego liscia cech CPUID");
    if(ext>=0x80000004u && ext<=0x80000100u) {
        for(i=0;i<3;++i) { if(!ibx_cpuid_safe(0x80000002u+i,r))break;++h->cpuid_reads;memcpy(brand+i*16,r,16); }
        if(i==3) {brand[48]=0;clean(brand);ibx_copy(h->brand,brand,sizeof(h->brand));row(h,"Nazwa CPU",brand,"Odczyt rozszerzonego CPUID");}
    }
    if(max>=2 && !lstrcmpA(vendor,"GenuineIntel")) {
        if(!ibx_cpuid_safe(2,r))return;++h->cpuid_reads;calls=r[0]&255;
        if(calls && calls<=8) {
            for(i=0;i<calls;++i) {
                if(i) {if(!ibx_cpuid_safe(2,r))break;++h->cpuid_reads;}
                wsprintfA(value,"%08lX %08lX %08lX %08lX",(DWORD)r[0],(DWORD)r[1],(DWORD)r[2],(DWORD)r[3]);
                row(h,"CPUID(2) EAX EBX ECX EDX",value,"Surowe rejestry kolejnego wywołania; bez dodatkowego odczytu");
                for(j=0;j<16;++j) if(j && !(r[j/4]&0x80000000u)) cache_descriptor((r[j/4]>>((j%4)*8))&255,&li,&ld,&l2);
            }
        }
    }
    if(li && ld && li!=IBX_NA && ld!=IBX_NA) { wsprintfA(value,"I: %u KiB; D: %u KiB",li,ld);row(h,"Cache L1",value,"Obliczone z rozpoznanych deskryptorów CPUID(2)"); }
    else row(h,"Cache L1","N/D","Brak rozpoznanych deskryptorów CPUID(2)");
    if(l2 && l2!=IBX_NA) { wsprintfA(value,"%u KiB",l2);row(h,"Cache L2",value,"Obliczone z rozpoznanych deskryptorów CPUID(2)"); }
    else row(h,"Cache L2","N/D","Brak rozpoznanego deskryptora; nie przyjmujemy 512 KiB domyślnie");

}
static void pci(IbxHardware *h)
{
    HKEY root,device,entry;
    DWORD i,j=0;
    char id[180],name[180],description[256],label[80],path[380];
    int bx=0,piix=0;
    if(RegOpenKeyExA(HKEY_LOCAL_MACHINE,"Enum\\PCI",0,KEY_READ,&root)!=ERROR_SUCCESS) {
        row(h,"PCI PnP","N/D","Brak dostępnej gałęzi HKLM\\Enum\\PCI"); return;
    }
    /* Rejestr może zawierać urządzenia odłączone. Nie nazywamy tego aktywnym PCI. */
    for(i=0;i<256 && h->count+2<=IBX_HW_ROWS-4;++i) {
        if(!enum_key(root,i,id,sizeof(id))) break;
        if(RegOpenKeyExA(root,id,0,KEY_READ,&device)!=ERROR_SUCCESS) continue;
        for(j=0;j<64 && h->count+2<=IBX_HW_ROWS-4;++j) {
            if(!enum_key(device,j,name,sizeof(name))) break;
            if(RegOpenKeyExA(device,name,0,KEY_READ,&entry)!=ERROR_SUCCESS) continue;
            if(!query_string(entry,"DeviceDesc",description,sizeof(description))) ibx_copy(description,id,sizeof(description));
            wsprintfA(label,"PCI PnP %lu.%lu",i,j); row(h,label,description,"System: HKLM Enum/PCI; obecność bieżąca niezweryfikowana");
            wsprintfA(path,"%s\\%s",id,name); row(h,"Identyfikator wpisu",path,"Systemowy zapis PnP; bez odczytu konfiguracji PCI");
            if(!strncmp(id,"VEN_8086&DEV_7190",17) || !strncmp(id,"VEN_8086&DEV_7192",17)) bx=1;
            if(!strncmp(id,"VEN_8086&DEV_711",16)) piix=1;
            RegCloseKey(entry);
        }
        RegCloseKey(device);
    }
    RegCloseKey(root);
    if(i==256 || j==64 || h->count+2>IBX_HW_ROWS-4) h->truncated=1;
    row(h,"Chipset (wpisy PnP)",bx?"Intel 82443BX / zgodne ID":"N/D","Wnioskowanie z zapisanych ID; bieżący chipset niepotwierdzony");
    row(h,"Mostek I/O (wpisy PnP)",piix?"Rodzina PIIX4 AB/EB/MB":"N/D","ID nie potwierdza samodzielnie wariantu ani rewizji PIIX4E");
}
void ibx_hardware_update(IbxHardware *h)
{
    IbxHardwareRow *r;IbxGraphics *g=&h->graphics;const char *v;
    if(!h->ready)return;
    r=&h->rows[h->clock_row];
    if(h->clock.last_valid) {
        wsprintfA(r->value,"ok. %lu MHz (TSC; ostatni zakończony)",h->clock.last_mhz);
        ibx_copy(r->source,h->clock.state==IBX_CLOCK_OK?
            "Ręczny pomiar: >=4 s, krok 1 MHz (nie dokładność); wynik z tej sesji":
            ibx_clock_status(&h->clock),sizeof(r->source));
    } else {
        ibx_copy(r->value,h->clock.state==IBX_CLOCK_PENDING?"Pomiar w toku (ok. 4 s)":"N/D",sizeof(r->value));
        ibx_copy(r->source,ibx_clock_status(&h->clock),sizeof(r->source));
    }
    r=&h->rows[h->graphics_row];
    v=g->model[0]?g->model:"N/D";ibx_copy(r[0].value,v,sizeof(r[0].value));
    ibx_copy(r[1].value,g->vendor[0]?g->vendor:"N/D",sizeof(r[1].value));
    ibx_copy(r[2].value,g->driver[0]?g->driver:"N/D",sizeof(r[2].value));
    if(g->ready)ibx_copy(r[0].source,g->reason,sizeof(r[0].source));
}
void ibx_hardware_read(IbxHardware *h)
{
    if(h->ready)return;
    memset(h,0,sizeof(*h));++h->scans;
    row(h,"--- Procesor ---","","CPUID, cache i zegary");cpu(h);
    h->clock_row=h->count;h->clock.mhz=IBX_NA;
    h->clock.reason=IBX_CLOCK_NO_REQUEST;
    row(h,"Częstotliwość CPU","N/D","Brak pomiaru; rejestr ~MHz nie jest rzeczywistym zegarem");
    row(h,"Mnożnik CPU","N/D","Brak potwierdzonego bezpiecznego zrodla Ring 3");
    row(h,"FSB","N/D","Nie obliczamy bez znanego mnoznika");
    row(h,"--- Płyta główna i chipset ---","","Identyfikacja z systemowego zapisu PnP ponizej");
    row(h,"Model płyty","N/D","Nie utozsamiamy ID chipsetu z modelem plyty");
    row(h,"--- Pamięć ---","","Biezace RAM: zakladka Wydajnosc, wspolny pomiar");
    row(h,"Moduły RAM / taktowanie","N/D / N/D","Brak potwierdzonego bezpiecznego zrodla SPD/PLL");
    row(h,"--- Karta graficzna ---","","Windows API na żądanie; bez zapisu");
    h->graphics_row=h->count;
    row(h,"Model karty","N/D","Odczytaj GPU: ręczny odczyt aktywnego adaptera Windows");
    row(h,"Producent karty","N/D","Identyfikator aktywnego adaptera Windows");
    row(h,"Wersja sterownika","N/D","Systemowy DriverVersion; brak danych to N/D");
    row(h,"VRAM","N/D","Brak potwierdzonego kontraktu odczytu 45.23; nie pamiec GDI");
    row(h,"Magistrala GPU / AGP / GART","N/D / N/D / N/D","ID zapisane w PnP nie dowodzi aktywnego trybu AGP");
    row(h,"GPU MHz (aktualne / nominalne)","N/D / N/D","Brak potwierdzonego udokumentowanego API odczytu");
    row(h,"VRAM MHz (fizyczne / DDR)","N/D / N/D","Brak potwierdzonego API; nie zgadujemy przelicznika DDR");
    row(h,"--- Magistrale i urządzenia ---","","Wpisy systemowe PnP, nie dostep do PCI");
    row(h,"AGP — aktywny tryb","N/D","Brak bezpiecznego, potwierdzonego odczytu aktywnego trybu");
    row(h,"IRQ — przydział / aktywność","N/D / N/D","Nie odczytujemy PCI ani kontrolera przerwan");
    row(h,"IDE DMA — konfiguracja","N/D","Brak jednoznacznego, potwierdzonego zrodla Ring 3");
    row(h,"IDE DMA — aktywność","N/D","Konfiguracja DMA nie dowodzi aktywnego transferu DMA");
    pci(h);
    row(h,"Źródła statyczne","Cache sesji","Ponowne uruchomienie programu odswieza inwentaryzacje");
    if(h->truncated)row(h,"Limit inwentaryzacji","Lista ograniczona","Maks. 96 wierszy; 256 urzadzen x 64 instancje");
    h->ready=1;ibx_hardware_update(h);
}
