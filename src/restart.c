#include "restart.h"
#include <string.h>
int ibx_restart_request(HWND owner)
{
    OSVERSIONINFOA os;DWORD error;char text[220];
    memset(&os,0,sizeof(os));os.dwOSVersionInfoSize=sizeof(os);
    if(!GetVersionExA(&os) || os.dwPlatformId!=VER_PLATFORM_WIN32_WINDOWS || os.dwMajorVersion!=4 ||
       !((os.dwMinorVersion==10 && ((os.dwBuildNumber&65535)==1998 || (os.dwBuildNumber&65535)==2222)) ||
         (os.dwMinorVersion==90 && (os.dwBuildNumber&65535)==3000))) {
        MessageBoxA(owner,"Wymuszony restart jest dostępny wyłącznie na rozpoznanym Windows 98/SE/ME. Nie wysłano żądania.","Restart — brak wsparcia",MB_OK|MB_ICONEXCLAMATION);return 0;
    }
    if(MessageBoxA(owner,"Wymusić restart Windows?\r\n\r\nTo opcja awaryjna: niezapisane dane mogą zostać utracone, aplikacje zostaną przymusowo zamknięte. Najpierw zapisz dane.\r\n\r\nCzy świadomie zatwierdzasz WYMUSZONY RESTART?", "Wymuś restart — ryzyko utraty danych",MB_YESNO|MB_ICONWARNING|MB_DEFBUTTON2)!=IDYES)return 0;
    SetLastError(0);
    if(!ExitWindowsEx(EWX_REBOOT|EWX_FORCE,0)) {
        error=GetLastError();wsprintfA(text,"Nie przyjęto żądania wymuszonego restartu. Kod API: %lu. Nie ponawiam próby.",error);
        MessageBoxA(owner,text,"Restart — błąd API",MB_OK|MB_ICONEXCLAMATION);return 0;
    }
    MessageBoxA(owner,"System przyjął żądanie wymuszonego restartu. To nie jest potwierdzenie jego zakończenia.","Restart — żądanie przyjęte",MB_OK|MB_ICONINFORMATION);return 1;
}
