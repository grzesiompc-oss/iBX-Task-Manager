#ifndef IBX_CLOCKS_H
#define IBX_CLOCKS_H
#include "config.h"
#include <windows.h>
#include <stdint.h>
/* GETTICKCOUNT: zegar systemowy, nie QPC. Okno 4 s; maks. opoznienie 10 s. */
#define IBX_CLOCK_WINDOW 4000UL
#define IBX_CLOCK_LIMIT 10000UL
enum {IBX_CLOCK_IDLE,IBX_CLOCK_PENDING,IBX_CLOCK_OK,IBX_CLOCK_REJECTED};
enum {IBX_CLOCK_NO_REQUEST,IBX_CLOCK_POLICY,IBX_CLOCK_CPUID,IBX_CLOCK_TSC,IBX_CLOCK_CONTEXT,IBX_CLOCK_EXCEPTION,
 IBX_CLOCK_BRACKET,IBX_CLOCK_TIME,IBX_CLOCK_ORDER,IBX_CLOCK_RANGE,IBX_CLOCK_CANCEL,IBX_CLOCK_SUCCESS,IBX_CLOCK_WAIT};
enum {IBX_CANCEL_OTHER,IBX_CANCEL_TAB,IBX_CANCEL_HIDDEN,IBX_CANCEL_PAUSE,IBX_CANCEL_POWER,IBX_CANCEL_TIMER,IBX_CANCEL_CONTEXT};
typedef struct {
    uint64_t first,delta;
    DWORD start,elapsed,mhz,exception,span,reads,requests,rejected;
    DWORD last_mhz;
    unsigned last_valid,cancel_source;
    unsigned state,reason;
} IbxClock;
void ibx_clock_start(IbxClock *c,int cpuid,int tsc,int active);
int ibx_clock_step(IbxClock *c,DWORD now,int active);
void ibx_clock_cancel(IbxClock *c);
void ibx_clock_cancel_reason(IbxClock *c,unsigned source);
DWORD ibx_clock_delay(const IbxClock *c,DWORD now);
const char *ibx_clock_reason(unsigned reason);
const char *ibx_clock_status(const IbxClock *c);
#endif
