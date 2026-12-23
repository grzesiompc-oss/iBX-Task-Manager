#ifndef IBX_HARDWARE_H
#define IBX_HARDWARE_H
#include <windows.h>
#include "cpuguard.h"
#define IBX_HW_ROWS 96
typedef struct { char name[80],value[280],source[180]; } IbxHardwareRow;
typedef struct {
    IbxHardwareRow rows[IBX_HW_ROWS]; unsigned count; int ready,truncated;
    unsigned raw0[4],raw1[4],raw_ext[4],max_leaf,max_ext;
    unsigned cpuid_ok,tsc,family,model,cpuid_reads,scans;
    char vendor[13],brand[49];
} IbxHardware;
void ibx_hardware_read(IbxHardware *h);
#endif
