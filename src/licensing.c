#include "licensing.h"
#include <string.h>

const char *ibx_license_text(HINSTANCE module)
{
    HRSRC resource;
    HGLOBAL loaded;
    DWORD size;
    const char *text;
    resource=FindResourceA(module,MAKEINTRESOURCEA(IBX_LICENSE_RESOURCE),RT_RCDATA);
    if(!resource)return NULL;
    size=SizeofResource(module,resource);
    if(size<2 || size>IBX_LICENSE_TEXT_LIMIT)return NULL;
    loaded=LoadResource(module,resource);
    if(!loaded)return NULL;
    text=(const char*)LockResource(loaded);
    if(!text || text[size-1]!=0 || memchr(text,0,size-1)!=NULL)return NULL;
    /* Win32 resources are module-owned. No allocation, unlock or free is needed. */
    return text;
}
