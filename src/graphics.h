#ifndef IBX_GRAPHICS_H
#define IBX_GRAPHICS_H
#include "config.h"
#include <windows.h>
typedef struct {
    char model[128],vendor[48],device[128],driver[80],reason[160];
    DWORD scans,error;
    unsigned ready,nvidia;
} IbxGraphics;
void ibx_graphics_read(IbxGraphics *g);
/* Odczyt PE, nigdy LoadLibrary(NVCPL). Maska: GetDataInt=1, GetDisplayInfo=2. */
#endif
