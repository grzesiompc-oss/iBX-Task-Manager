#ifndef IBX_LICENSING_H
#define IBX_LICENSING_H
#include <windows.h>
#define IBX_LICENSE_RESOURCE 201
#define IBX_LICENSE_TEXT_LIMIT 30000UL
/* Resource data belongs to the loaded module; callers must not free it. */
const char *ibx_license_text(HINSTANCE module);
#endif
