#ifndef IBX_PRESENTATION_H
#define IBX_PRESENTATION_H
#include <windows.h>
#include "config.h"
const char *ibx_about_text(void);
const char *ibx_help_text(void);
void ibx_header_read(const OSVERSIONINFOA *os,char *out,unsigned capacity);
#endif
