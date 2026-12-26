#ifndef IBX_SWAP_H
#define IBX_SWAP_H
#include <windows.h>
#include "core.h"
typedef enum {
    IBX_SW_READY,IBX_SW_META_OPEN,IBX_SW_META_DIFF,IBX_SW_SEMANTIC,
    IBX_SW_META_DESC,IBX_SW_UNIT,IBX_SW_START,IBX_SW_DATA_OPEN,
    IBX_SW_QUERY,IBX_SW_TYPE,IBX_SW_SIZE,IBX_SW_VALID
} IbxSwapReason;
typedef struct {
    unsigned metadata,reason,phase,encoding;
    DWORD error,type,bytes,raw,description_bytes;
    char differentiate[16],description[256];
} IbxSwapDiagnostic;
typedef struct {
    HKEY data;
    unsigned semantic,started,attempted,reads;
    IbxSwap current;
    IbxSwapDiagnostic diagnostic[3];
} IbxSwapSource;
void ibx_swap_info(const IbxSwapSource *s,unsigned index,char *out);
void ibx_swap_init(IbxSwapSource *s);
void ibx_swap_demand(IbxSwapSource *s,int needed);
void ibx_swap_sample(IbxSwapSource *s);
void ibx_swap_close(IbxSwapSource *s);
#endif
