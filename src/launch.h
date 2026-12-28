#ifndef IBX_LAUNCH_H
#define IBX_LAUNCH_H
#include <windows.h>
int ibx_instance_begin(HANDLE *mutex,UINT *message);
int ibx_launch_autostart_flag(const char *command);
#endif
