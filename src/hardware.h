#ifndef IBX_HARDWARE_H
#define IBX_HARDWARE_H
#include <windows.h>
#include "cpuguard.h"
#include "clocks.h"
#include "graphics.h"
#define IBX_HW_ROWS 96
typedef struct { char name[80],value[280],source[180]; } IbxHardwareRow;
typedef struct {
    IbxHardwareRow rows[IBX_HW_ROWS]; unsigned count; int ready,truncated;
    IbxClock clock;IbxGraphics graphics;
    unsigned raw0[4],raw1[4],raw_ext[4],max_leaf,max_ext;
    unsigned cpuid_ok,tsc,family,model,cpuid_reads,scans,clock_row,graphics_row;
    char vendor[13],brand[49];
} IbxHardware;
void ibx_hardware_read(IbxHardware *h);
void ibx_hardware_update(IbxHardware *h);
#endif
