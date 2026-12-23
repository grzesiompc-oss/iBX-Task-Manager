#ifndef IBX_MEASURE_H
#define IBX_MEASURE_H
#include <windows.h>
#include "core.h"
#include "swap.h"
#include "scheduler.h"
typedef DWORD (WINAPI *IbxFreeResources)(UINT);
typedef struct {
    HMODULE resource_dll;
    IbxFreeResources resources;
    HKEY cpu_data;
    int cpu_semantic, cpu_started, cpu_attempted, resource_state;
    DWORD resource_error;
    IbxSwapSource swap;
    IbxPoint current,cached;
    uint32_t generation[3];
    DWORD cache_tick[4];unsigned cache_seen;
    MEMORYSTATUS memory;
    IbxHistory history;
    unsigned reads_cpu, reads_memory, reads_resources;
} IbxMeasure;
void ibx_measure_init(IbxMeasure *m);
void ibx_measure_demand(IbxMeasure *m, unsigned demand);
void ibx_measure_sample(IbxMeasure *m, unsigned demand, DWORD tick);
void ibx_measure_collect(IbxMeasure *m,unsigned read_mask,unsigned live_demand,DWORD tick,int record_history);
unsigned ibx_measure_refresh(IbxMeasure *m,const IbxSampleUse *used,unsigned window_demand,unsigned tray_demand,unsigned live_demand,DWORD tick,int force_tray,int record_history);
void ibx_measure_close(IbxMeasure *m);
#endif
