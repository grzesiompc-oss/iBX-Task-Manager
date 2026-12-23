#include "measure.h"
#include <string.h>
static const char counter_name[]="KERNEL\\CPUUsage";
static int counter_read(HKEY k, DWORD *value)
{
    DWORD size=sizeof(*value),type=0;
    LONG rc=RegQueryValueExA(k,counter_name,NULL,&type,(BYTE*)value,&size);
    return rc==ERROR_SUCCESS && size==4 && (type==REG_BINARY || type==REG_DWORD);
}
static void cpu_stop(IbxMeasure *m)
{
    HKEY k;
    DWORD value;
    if (m->cpu_data) RegCloseKey(m->cpu_data);
    m->cpu_data=NULL;
    if (m->cpu_started && RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StopStat",0,KEY_READ,&k)==ERROR_SUCCESS) {
        counter_read(k,&value); RegCloseKey(k);
    }
    m->cpu_started=0; m->cpu_attempted=0;
}
void ibx_measure_init(IbxMeasure *m)
{
    char path[MAX_PATH+16];
    UINT n;
    HKEY k;
    char value[16];
    DWORD type=0,size=sizeof(value);
    LONG rc;
    memset(m,0,sizeof(*m));
    memset(&m->current,0xff,sizeof(m->current));memset(&m->cached,0xff,sizeof(m->cached));
    ibx_swap_init(&m->swap);
    m->resource_state=1;
    n=GetSystemDirectoryA(path,MAX_PATH);
    if (n && n<MAX_PATH) {
        lstrcatA(path,"\\RSRC32.DLL");
        m->resource_dll=LoadLibraryA(path);
        if (m->resource_dll) {
            m->resource_state=2;
            m->resources=(IbxFreeResources)GetProcAddress(m->resource_dll,"_MyGetFreeSystemResources32@4");
            if (m->resources) m->resource_state=3;
            else { m->resource_error=GetLastError(); FreeLibrary(m->resource_dll); m->resource_dll=NULL; }
        } else m->resource_error=GetLastError();
    }
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "System\\CurrentControlSet\\Control\\PerfStats\\Enum\\KERNEL\\CPUUsage",0,KEY_READ,&k)==ERROR_SUCCESS) {
        rc=RegQueryValueExA(k,"Differentiate",NULL,&type,(BYTE*)value,&size);
        m->cpu_semantic=ibx_false(rc==ERROR_SUCCESS,type,size,value);
        RegCloseKey(k);
    }
}
void ibx_measure_demand(IbxMeasure *m, unsigned demand)
{
    HKEY k;
    DWORD value;
    ibx_swap_demand(&m->swap,(demand&IBX_SWAP)!=0);
    if (!(demand&IBX_CPU)) { cpu_stop(m); return; }
    if (m->cpu_attempted) return;
    m->cpu_attempted=1;
    if (!m->cpu_semantic) return;
    if (RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StartStat",0,KEY_READ,&k)!=ERROR_SUCCESS) return;
    m->cpu_started=counter_read(k,&value);
    RegCloseKey(k);
    if (m->cpu_started && RegOpenKeyExA(HKEY_DYN_DATA,"PerfStats\\StatData",0,KEY_READ,&m->cpu_data)!=ERROR_SUCCESS)
        m->cpu_data=NULL;
}
void ibx_measure_sample(IbxMeasure *m, unsigned demand, DWORD tick)
{
    ibx_measure_collect(m,demand,demand,tick,1);
}
void ibx_measure_collect(IbxMeasure *m,unsigned demand,unsigned live_demand,DWORD tick,int record_history)
{
    DWORD v;
    IbxPoint p;
    memset(&p,0xff,sizeof(p)); p.tick=tick;
    ibx_measure_demand(m,live_demand);
    if (demand&IBX_MEM) {
        ++m->reads_memory;
        memset(&m->memory,0,sizeof(m->memory)); m->memory.dwLength=sizeof(m->memory);
        GlobalMemoryStatus(&m->memory);
        if (m->memory.dwAvailPhys<=m->memory.dwTotalPhys)
            p.ram=ibx_percent(m->memory.dwTotalPhys-m->memory.dwAvailPhys,m->memory.dwTotalPhys);
        if (m->memory.dwAvailVirtual<=m->memory.dwTotalVirtual)
            p.virt=ibx_percent(m->memory.dwTotalVirtual-m->memory.dwAvailVirtual,m->memory.dwTotalVirtual);
    }
    if ((demand&IBX_CPU) && m->cpu_data) {
        ++m->reads_cpu;
        if (counter_read(m->cpu_data,&v)) p.cpu_raw=ibx_counter(1,REG_DWORD,4,v);
    }
    if ((demand&IBX_RES) && m->resources) {
        ++m->reads_resources;
        p.sys=ibx_counter(1,REG_DWORD,4,m->resources(0));
        p.gdi=ibx_counter(1,REG_DWORD,4,m->resources(1));
        p.user=ibx_counter(1,REG_DWORD,4,m->resources(2));
    }
    if(demand&IBX_SWAP) ibx_swap_sample(&m->swap);
    if(demand&IBX_CPU) {++m->generation[0];m->cached.cpu_raw=p.cpu_raw;m->cache_tick[0]=tick;m->cache_seen|=1;}
    if(demand&IBX_MEM) {++m->generation[1];m->cached.ram=p.ram;m->cached.virt=p.virt;m->cache_tick[1]=tick;m->cache_seen|=2;}
    if(demand&IBX_RES) {++m->generation[2];m->cached.sys=p.sys;m->cached.user=p.user;m->cached.gdi=p.gdi;m->cache_tick[2]=tick;m->cache_seen|=4;}
    if(demand&IBX_SWAP) {m->cache_tick[3]=tick;m->cache_seen|=8;}
    m->current=p;
    if (demand && record_history) ibx_history_add(&m->history,&p);
}
unsigned ibx_measure_refresh(IbxMeasure *m,const IbxSampleUse *used,unsigned window_demand,unsigned tray_demand,unsigned live_demand,DWORD tick,int force_tray,int record_history)
{
    unsigned read_mask=window_demand|ibx_schedule_missing(tray_demand,m->cache_seen,m->generation,used,force_tray);
    if(read_mask)ibx_measure_collect(m,read_mask,live_demand|read_mask,tick,record_history);
    return read_mask;
}
void ibx_measure_close(IbxMeasure *m)
{
    cpu_stop(m);
    ibx_swap_close(&m->swap);
    if (m->resource_dll) FreeLibrary(m->resource_dll);
    m->resource_dll=NULL; m->resources=NULL;
}
