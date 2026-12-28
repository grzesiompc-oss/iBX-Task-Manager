#ifndef IBX_STARTUP_H
#define IBX_STARTUP_H
#include <windows.h>
#include "config.h"
#define IBX_STARTUP_MAX 64
#define IBX_STARTUP_RUN "Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define IBX_STARTUP_DISABLED "Software\\Microsoft\\Windows\\CurrentVersion\\Run-"
#define IBX_STARTUP_OWN "iBXTM"
#define IBX_STARTUP_LEGACY "GrzesioMPC_iBXTM"
#define IBX_OWN_COMMAND 280
enum {IBX_START_OTHER,IBX_START_HKLM_RUN,IBX_START_HKLM_DISABLED,IBX_START_HKCU_RUN,IBX_START_HKCU_DISABLED,
      IBX_START_USER_FOLDER,IBX_START_COMMON_FOLDER,IBX_START_USER_DISABLED_FOLDER,IBX_START_COMMON_DISABLED_FOLDER};
enum {IBX_MOVE_NONE,IBX_MOVE_REFUSED,IBX_MOVE_OK,IBX_MOVE_ROLLED_BACK,IBX_MOVE_UNCERTAIN};
enum {IBX_VALUE_UNKNOWN=-1,IBX_VALUE_ABSENT,IBX_VALUE_MATCH,IBX_VALUE_OTHER,IBX_VALUE_ERROR};
typedef struct {
    char name[256],command[1024],location[340];int disabled,protected_item;
    unsigned source;DWORD type,bytes;int valid,write_ok,collision;
} IbxStartupItem;
enum {IBX_OWN_NOT_READ,IBX_OWN_MATCH,IBX_OWN_NO_KEY,IBX_OWN_NO_VALUE,IBX_OWN_CONFLICT,IBX_OWN_TYPE,IBX_OWN_DATA,IBX_OWN_API,IBX_OWN_EXE,IBX_OWN_DISABLED,IBX_OWN_BOTH,IBX_OWN_OTHER_HIVE,IBX_OWN_MIGRATE,IBX_OWN_SOURCE};
typedef struct {
    IbxStartupItem *items;unsigned count,omitted,scans,errors;DWORD error,own_error,op_error;
    unsigned own_reason;
    int own_state,last_ok;char own_command[IBX_OWN_COMMAND];const char *last_phase;
    char own_existing[IBX_OWN_COMMAND],own_name[32];DWORD own_data_bytes;unsigned own_source;int own_has_arg;
    int me_run,move_result,source_after,target_after,copy_verified,move_before,move_rename;
    char windows_dir[MAX_PATH];unsigned folders_unknown;
    DWORD move_error,rollback_error,move_close_error;const char *move_phase,*rollback_phase;
} IbxStartup;
typedef struct {IbxStartup *owner;IbxStartupItem item;unsigned scan,index;int enable,rename;} IbxStartupAction;
IbxStartupItem *ibx_startup_append(IbxStartup *s);
void ibx_startup_folders(IbxStartup *s);
const char *ibx_startup_policy(const IbxStartup *s,const IbxStartupItem *i);
const char *ibx_startup_own_reason(unsigned reason);
void ibx_startup_scan(IbxStartup *s);
void ibx_startup_close(IbxStartup *s);
void ibx_startup_own_read(IbxStartup *s);
int ibx_startup_own_name(const char *name);
int ibx_startup_is_autostart(const IbxStartup *s,int argument);
int ibx_startup_own_action_matches(IbxStartup *s,const IbxStartupAction *a);
IbxStartupAction *ibx_startup_own_prepare(IbxStartup *s);
int ibx_startup_own_set(IbxStartup *s,int enable);
const char *ibx_startup_state(const IbxStartupItem *i);
void ibx_startup_platform(IbxStartup *s,const OSVERSIONINFOA *os);
const char *ibx_startup_reason(const IbxStartup *s,unsigned index,int enable);
IbxStartupAction *ibx_startup_prepare(IbxStartup *s,unsigned index,int enable);
int ibx_startup_move(IbxStartup *s,const IbxStartupAction *a);
void ibx_startup_action_free(IbxStartupAction *a);
const char *ibx_startup_move_result(int result);
#endif
