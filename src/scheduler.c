#include "scheduler.h"
void ibx_schedule_config(IbxScheduler *s,uint32_t now,unsigned window_on,unsigned tray_on,uint32_t window_ms,uint32_t tray_ms)
{
    if(window_on && (!s->window_on || s->window_ms!=window_ms))s->last_window=now;
    if(tray_on && (!s->tray_on || s->tray_ms!=tray_ms))s->last_tray=now;
    s->window_on=window_on!=0;s->tray_on=tray_on!=0;s->window_ms=window_ms;s->tray_ms=tray_ms;
}
static int take(uint32_t now,uint32_t *last,uint32_t ms,int forced)
{
    uint32_t elapsed=now-*last;
    if(forced) {*last=now;return 1;}
    if(!ms || elapsed<ms)return 0;
    /* Jedna aktualizacja po opoznieniu, bez petli nadrabiania. */
    *last+=elapsed/ms*ms;return 1;
}
IbxDue ibx_schedule_due(IbxScheduler *s,uint32_t now,unsigned force)
{
    IbxDue due;due.flags=0;due.since_tray=now-s->last_tray;
    if(((force&IBX_DUE_WINDOW) || s->window_on) && take(now,&s->last_window,s->window_ms,force&IBX_DUE_WINDOW)) {due.flags|=IBX_DUE_WINDOW;++s->window_updates;}
    if(((force&IBX_DUE_TRAY) || s->tray_on) && take(now,&s->last_tray,s->tray_ms,force&IBX_DUE_TRAY)) {due.flags|=IBX_DUE_TRAY;++s->tray_updates;}
    return due;
}
uint32_t ibx_schedule_delay(const IbxScheduler *s,uint32_t now)
{
    uint32_t delay=0,age,remaining;
    if(s->window_on && s->window_ms) {age=now-s->last_window;delay=age>=s->window_ms?1:s->window_ms-age;}
    if(s->tray_on && s->tray_ms) {
        age=now-s->last_tray;remaining=age>=s->tray_ms?1:s->tray_ms-age;
        if(!delay || remaining<delay)delay=remaining;
    }
    return delay;
}
unsigned ibx_schedule_missing(unsigned demand,unsigned seen,const uint32_t generation[3],const IbxSampleUse *used,int forced)
{
    static const unsigned bits[]={IBX_CPU,IBX_MEM,IBX_RES};unsigned i,missing=0;
    for(i=0;i<3;++i)if(demand&bits[i]) {
        if(forced || !(seen&(1u<<i)) || ((used->seen&(1u<<i)) && generation[i]==used->generation[i]))missing|=bits[i];
    }
    return missing;
}
void ibx_schedule_consumed(IbxSampleUse *used,unsigned demand,unsigned seen,const uint32_t generation[3])
{
    static const unsigned bits[]={IBX_CPU,IBX_MEM,IBX_RES};unsigned i;
    for(i=0;i<3;++i)if((demand&bits[i]) && (seen&(1u<<i))) {used->generation[i]=generation[i];used->seen|=1u<<i;}
}
