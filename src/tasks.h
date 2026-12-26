#ifndef IBX_TASKS_H
#define IBX_TASKS_H
#include <windows.h>
#include <tlhelp32.h>
#include "core.h"
#include "config.h"
#define IBX_MAX_TASKS 256
typedef struct { HWND window; DWORD pid; char title[160]; char class_name[80]; } IbxApp;
typedef struct { PROCESSENTRY32 entry; } IbxProcess;
typedef struct {
    IbxApp apps[IBX_MAX_TASKS];
    IbxProcess processes[IBX_MAX_TASKS];
    unsigned app_count, process_count;
    int app_truncated, process_truncated, process_ok;
    DWORD process_error;
} IbxTasks;
typedef enum {
    IBX_END_OK,IBX_END_CANCELLED,IBX_END_PROTECTED,IBX_END_IDENTITY,
    IBX_END_GONE,IBX_END_OPEN_FAILED,IBX_END_UNAVAILABLE,IBX_END_FAILED
} IbxEndStatus;
typedef struct {
    IbxEndStatus status;DWORD pid,error,heap,module_id;
    const char *phase,*reason;int requested;
    unsigned tested,passed;
} IbxEndResult;
IbxEndStatus ibx_process_inspect(const IbxProcess *selected,IbxEndResult *result);
IbxEndStatus ibx_process_end_checked(HWND owner,const IbxProcess *selected,IbxEndResult *result);
const char *ibx_process_end_title(IbxEndStatus status);
void ibx_process_end_message(const IbxEndResult *result,char *out);
typedef struct { DWORD pid,error;HWND window;const char *phase;int ok;char path[MAX_PATH]; } IbxWindowResult;
int ibx_app_identity_checked(const IbxApp *a,IbxWindowResult *r);
int ibx_process_total(DWORD *count);
int ibx_app_identity(const IbxApp *a,char *path);
int ibx_apps_read(IbxTasks *t, HWND own);
int ibx_process_read(IbxTasks *t);
int ibx_app_action(const IbxApp *app, int close_window);
int ibx_process_end(HWND owner, const IbxProcess *selected, char *error);
int ibx_process_image(const IbxProcess *p, DWORD *bytes);
#endif
