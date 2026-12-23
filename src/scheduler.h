#ifndef IBX_SCHEDULER_H
#define IBX_SCHEDULER_H
#include "core.h"
#define IBX_DUE_WINDOW 1
#define IBX_DUE_TRAY 2
typedef struct {
    uint32_t window_ms,tray_ms,last_window,last_tray,window_updates,tray_updates;
    unsigned window_on,tray_on;
} IbxScheduler;
typedef struct {uint32_t generation[3];unsigned seen;} IbxSampleUse;
/* since_tray opisuje faze terminu, nigdy swiezosc cache. */
typedef struct {unsigned flags;uint32_t since_tray;} IbxDue;
void ibx_schedule_config(IbxScheduler *s,uint32_t now,unsigned window_on,unsigned tray_on,uint32_t window_ms,uint32_t tray_ms);
IbxDue ibx_schedule_due(IbxScheduler *s,uint32_t now,unsigned force);
uint32_t ibx_schedule_delay(const IbxScheduler *s,uint32_t now);
unsigned ibx_schedule_missing(unsigned demand,unsigned seen,const uint32_t generation[3],const IbxSampleUse *used,int forced);
void ibx_schedule_consumed(IbxSampleUse *used,unsigned demand,unsigned seen,const uint32_t generation[3]);
#endif
