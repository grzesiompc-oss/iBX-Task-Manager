#ifndef IBX_COMMANDS_H
#define IBX_COMMANDS_H
#include "tray_menu.h"
/* One identity per logical action; menu/control/accelerator aliases share it. */
#define NEW 100
#define EXIT 101
#define FORCE_RESTART 102
#define FAST 110
#define NORMAL 111
#define SLOW 112
#define CUSTOM 113
#define PAUSE 114
#define REFRESH 115
#define OPEN 116
#define CPU 120
#define RAM 121
#define RES 122
#define MINTRAY 123
#define COLORCPU 124
#define COLORRAM 125
#define COLOR_RESOURCE 126
#define BALLOONS 127
#define ABOUT 130
#define PRIMARY 140
#define SECONDARY 141
#define STRICT_CPU 142
#define WINDOW_INFO 143
#define USAGE_INFO 156
#define LICENSES 157
#define GO_PROCESS 160
#define STARTTRAY 161
#define OWNSTART 162
#define START_ENABLE 163
#define START_DISABLE 164
#define START_INFO 165
#define START_REFRESH 166
#define CLOCK_REQUEST 190
#define GPU_REQUEST 191

/* Non-command child controls have a separate global custom range. */
#define IBX_CTL_TABS 300
#define IBX_CTL_VIEW0 301
#define IBX_CTL_VIEW1 302
#define IBX_CTL_VIEW2 303
#define IBX_CTL_VIEW3 304
#define IBX_CTL_VIEW4 305
#define IBX_CTL_STATUS 306
#define IBX_CTL_INPUT 310
#define IBX_CTL_READ 311
/* IDOK / IDCANCEL are intentional Win32 dialog-scoped standard IDs. */
#endif
