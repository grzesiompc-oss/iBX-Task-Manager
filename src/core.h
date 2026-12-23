#ifndef IBX_CORE_H
#define IBX_CORE_H
#include <stdint.h>
#include <stddef.h>
#define IBX_NA UINT32_C(0xffffffff)
#define IBX_HISTORY 240
#define IBX_MEM 1
#define IBX_CPU 2
#define IBX_RES 4
#define IBX_SWAP 8
typedef struct { uint32_t last,wraps; int initialized; } IbxUptime;
typedef struct { uint32_t allocated,used,defective,free_bytes,percent; unsigned valid; } IbxSwap;
typedef struct { int left,top,right,bottom; } IbxRect;
void ibx_uptime_observe(IbxUptime *u,uint32_t tick);
void ibx_uptime_parts(const IbxUptime *u,uint32_t *days,unsigned *hours,unsigned *minutes,unsigned *seconds);
void ibx_swap_compute(IbxSwap *s);
uint32_t ibx_cpu_display(uint32_t raw,int strict);
void ibx_panel_layout(int width,int height,IbxRect *panels);
typedef struct {
    uint32_t tick, cpu_raw, ram, virt, sys, user, gdi;
} IbxPoint;
typedef struct {
    IbxPoint point[IBX_HISTORY];
    unsigned next, count;
} IbxHistory;
uint32_t ibx_percent(uint32_t used, uint32_t total);
uint32_t ibx_counter(int ok, uint32_t type, uint32_t bytes, uint32_t value);
int ibx_false(int ok, uint32_t type, uint32_t bytes, const char *value);
int ibx_interval(const char *text, uint32_t *value);
unsigned ibx_demand(int visible, unsigned tab, unsigned tray_mask);
void ibx_history_add(IbxHistory *h, const IbxPoint *point);
uint32_t ibx_age(uint32_t now, uint32_t old);
int ibx_same_identity(uint32_t pid1, uint32_t heap1, uint32_t mod1, const char *path1,
                      uint32_t pid2, uint32_t heap2, uint32_t mod2, const char *path2);
enum { IBX_PROTECT_NONE,IBX_PROTECT_PID,IBX_PROTECT_PATH,IBX_PROTECT_CRITICAL,IBX_PROTECT_SYSTEM,IBX_PROTECT_WINDOWS,IBX_PROTECT_TYPE };
int ibx_protected_reason(uint32_t pid,uint32_t self,const char *path,const char *windows_dir,const char *system_dir);
const char *ibx_protection_text(int reason);
int ibx_protected(uint32_t pid, uint32_t self, const char *path,
                  const char *windows_dir, const char *system_dir);
unsigned ibx_level(uint32_t value);
void ibx_copy(char *out, const char *s, size_t cap);
#endif
