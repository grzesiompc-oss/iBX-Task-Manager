#include "cpuguard.h"
#include <string.h>
#ifdef __WATCOMC__
#include <excpt.h>
static unsigned id_flag(void);
#pragma aux id_flag = \
    "pushfd" "pop eax" "mov ecx,eax" "xor eax,200000h" \
    "push eax" "popfd" "pushfd" "pop eax" "push ecx" "popfd" \
    "xor eax,ecx" "and eax,200000h" modify exact [eax ecx];
#pragma aux ibx_cpuid = \
    "push ebx" "push esi" "mov esi,edi" "xor ecx,ecx" "db 0fh,0a2h" \
    "mov [esi],eax" "mov [esi+4],ebx" "mov [esi+8],ecx" "mov [esi+12],edx" \
    "pop esi" "pop ebx" parm [eax] [edi] modify exact [eax ecx edx];
int ibx_cpu_available(void)
{
    unsigned r[4];int ok=0;
    __try { if(id_flag()) {ibx_cpuid(0,r);ok=1;} }
    __except(GetExceptionCode()==EXCEPTION_ILLEGAL_INSTRUCTION || GetExceptionCode()==EXCEPTION_PRIV_INSTRUCTION || GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {ok=0;}
    return ok;
}
#endif
int ibx_cpuid_safe(unsigned leaf,unsigned *out)
{
    int ok=1;memset(out,0,4*sizeof(*out));
#ifdef __WATCOMC__
    __try {ibx_cpuid(leaf,out);}
    __except(GetExceptionCode()==EXCEPTION_ILLEGAL_INSTRUCTION || GetExceptionCode()==EXCEPTION_PRIV_INSTRUCTION || GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {ok=0;}
#else
    ibx_cpuid(leaf,out);
#endif
    return ok;
}
#ifdef __WATCOMC__
static void tsc_raw(unsigned *out);
/* CPUID przed i po RDTSC: serializacja P6. Zadna instrukcja SSE/RDTSCP. */
#pragma aux tsc_raw = \
    "push ebx" "xor eax,eax" "db 0fh,0a2h" "db 0fh,31h" \
    "mov [edi],eax" "mov [edi+4],edx" "xor eax,eax" "db 0fh,0a2h" \
    "pop ebx" parm [edi] modify exact [eax ecx edx];
#else
/* Dostawca testowy nie wykonuje RDTSC na hoscie. */
extern int ibx_test_tsc(unsigned *out,DWORD *exception);
#endif
int ibx_tsc_capture(uint64_t *value,DWORD *tick,DWORD *span,DWORD *exception)
{
    unsigned r[2]={0,0};DWORD before,after;int ok=0;
    *exception=0;before=GetTickCount();
#ifdef __WATCOMC__
    __try {tsc_raw(r);ok=1;}
    __except(GetExceptionCode()==EXCEPTION_ILLEGAL_INSTRUCTION || GetExceptionCode()==EXCEPTION_PRIV_INSTRUCTION || GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {*exception=GetExceptionCode();ok=0;}
#else
    ok=ibx_test_tsc(r,exception);
#endif
    after=GetTickCount();*span=after-before;*tick=before+*span/2;
    *value=((uint64_t)r[1]<<32)|r[0];return ok;
}
