#ifndef IBX_CPUGUARD_H
#define IBX_CPUGUARD_H
#include "config.h"
#include <windows.h>
#include <stdint.h>
/* Tylko instrukcje nieuprzywilejowane, zabezpieczone SEH w kompilacji Win32. */
int ibx_cpu_available(void);
void ibx_cpuid(unsigned leaf,unsigned *out);
int ibx_cpuid_safe(unsigned leaf,unsigned *out);
int ibx_tsc_capture(uint64_t *value,DWORD *tick,DWORD *span,DWORD *exception);
#endif
