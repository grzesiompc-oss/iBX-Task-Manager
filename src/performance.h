#ifndef IBX_PERFORMANCE_H
#define IBX_PERFORMANCE_H
#include "measure.h"
#include "swapconfig.h"
typedef struct {
    const IbxSwapConfig *swap_config;IbxMeasure *measure;IbxUptime *uptime;HFONT font;
    DWORD process_count,interval;int cpu_strict;
} IbxPerfView;
void ibx_performance_draw(HWND w,HDC dc,const IbxPerfView *view);
void ibx_performance_free(void);
#endif
