#include "launch.h"
int ibx_instance_begin(HANDLE *mutex,UINT *message)
{
    DWORD error;HWND previous;
    *mutex=NULL;*message=0;SetLastError(0);
    *mutex=CreateMutexA(NULL,FALSE,"iBX_Task_Manager_GrzesioMPC_Common");error=GetLastError();
    if(!*mutex)return -1;
    *message=RegisterWindowMessageA("iBX_Task_Manager_Restore");
    if(!*message) {CloseHandle(*mutex);*mutex=NULL;return -1;}
    if(error==ERROR_ALREADY_EXISTS) {
        previous=FindWindowA("IBXTM01",NULL);if(previous)PostMessageA(previous,*message,0,0);
        CloseHandle(*mutex);*mutex=NULL;return 0;
    }
    return 1;
}
