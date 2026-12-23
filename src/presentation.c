#include "presentation.h"
#include "core.h"
#include <string.h>
const char *ibx_about_text(void)
{
    return "iBX Task Manager " IBX_VERSION "\r\n\r\n"
        "Autor: GrzesioMPC & ChatGPT/Codex\r\n\r\n"
        "Task Manager powstał z myślą o Windows 9x, a zwłaszcza WinME i platformie Intel i440BX do sprawniejszego podglądu zasobów systemowych.\r\n\r\n"
        "GrzesioMPC Made Year 2026";
}
const char *ibx_help_text(void)
{
    return "Aplikacje:\r\n"
        "Lista otwartych okien i folderów. Przełączanie, zamykanie okna po potwierdzeniu oraz Plik — Właściciel zaznaczonego okna. Najpierw zaznacz właściwe okno. Przejdź do procesu wybiera dokładny PID właściciela, po ponownej weryfikacji HWND i klasy.\r\n\r\n"
        "Autostart:\r\n"
        "Lista Run, RunServices, RunOnce, RunServicesOnce, Run- i pokrewnych kluczy HKLM/HKCU, folderów Autostart i WIN.INI load/run. Cudze wpisy są tylko do odczytu, przyciski Włącz/Wyłącz nieaktywne. Źródła usług/Once/INI są chronione. Niepotwierdzony mechanizm MSConfig blokuje zapis. F5 odczytuje listę tylko na tej zakładce; brak monitorowania w tle. Informacje pokazują pełne dane wpisu.\r\n\r\n"
        "Procesy:\r\n"
        "Lista procesów, PID, wątków i priorytetów. Informacje o procesie pokazują dostępne dane obrazu EXE. Zakończenie wymaga potwierdzenia tożsamości i zgody; procesy chronione pozostają zablokowane.\r\n\r\n"
        "Wydajność:\r\n"
        "Cztery panele CPU, RAM, zasobów SYSTEM/USER/GDI i SWAP. Wykresy pokazują historię ostatnich 60 sekund próbek. Maksymalna wielkość SWAP pochodzi z MaxPagingFileSize [386Enh] SYSTEM.INI (KiB), czytanego raz przy starcie. Automatyczna oznacza potwierdzony brak maksimum z Paging=on albo bez Paging. Błąd, nieznane Paging, pusta/nieprawidłowa wartość lub niespójny odczyt to N/D. To limit konfiguracji, nie aktywny rozmiar pliku. Brak ustawienia: Automatyczna; błąd lub nieznana wartość: N/D. Nie zmieniamy konfiguracji wymiany. Czas pracy Windows jest minimalnym potwierdzonym czasem pracy systemu.\r\n\r\n"
        "Sprzęt:\r\n"
        "Dostępne informacje CPUID, pamięci podręcznej i systemowe wpisy PCI/PnP. Wpis rejestru może być historyczny. Program nie zmienia konfiguracji sprzętu.\r\n\r\n"
        "Stage 8: w Developer przyciski Sprzęt zlecają pomiar TSC (~4 s) i jednorazowy odczyt GPU. Zmiana zakładki, pauza, ukrycie i zasilanie anulują pomiar. Wynik to przybliżony zegar TSC, nie gwarantowany zegar rdzenia każdego CPU. Nowe providery Release są nieaktywne. NVCPL nie jest wykonywana; brak potwierdzonego odczytu oznacza N/D.\r\n\r\n"
        "Zasobnik:\r\n"
        "Ikony CPU, RAM i zasobów wybiera się osobno. Kolory, aktywne ikony i minimalizacja są zapamiętywane. Dwuklik ikony przywraca okno. Uruchamiaj w zasobniku jest domyślnie wyłączone; ukrycie wymaga dodanej ikony, inaczej okno pozostaje widoczne. Autostart iBX w Windows zmienia tylko własny wpis HKCU Run/GrzesioMPC_iBXTM po potwierdzeniu, bez kopiowania EXE. Brak tej wartości nie wyklucza startu przez systemowy folder Autostart, HKLM lub inną nazwę. Nie dodawaj drugiego wpisu, gdy program już startuje z Windows. Przeniesiony EXE lub obcy wpis to konflikt, bez automatycznej naprawy. Developer i Release współdzielą blokadę jednej instancji; drugie uruchomienie przywraca istniejące okno, jeśli jest już utworzone. Minimalizacja do zasobnika wymaga działającej ikony.\r\n\r\n"
        "Odświeżanie:\r\n"
        "Szybkie 500 ms, normalne 1000 ms, wolne 4000 ms lub własne 250–10000 ms. Zasobnik — Odświeżanie zasobnika: niezależne 1000/2000/5000/10000 ms, domyślnie 2000 ms. Jedyny timer obsługuje oba terminy, wspólne próbki są używane ponownie. Ukryte zakładki nie są odświeżane dla Tray. Pauza wstrzymuje oba harmonogramy. F5 odświeża także podczas pauzy. Ctrl+N otwiera Nowe zadanie.\r\n\r\n"
        "Ograniczenia:\r\n"
        "N/D oznacza brak wiarygodnych danych, a nie zero. Tryb ścisły CPU zwraca N/D. CPU i RAM poszczególnych procesów oraz aktywne AGP/IRQ/DMA są niedostępne. Zegar TSC Developer jest przybliżeniem; mnożnik, FSB i zegary GPU/VRAM to N/D. Narzut CPU/RAM nie został zmierzony. Win9x ANSI; inne języki i DPI wymagają testów.";
}

void ibx_header_read(const OSVERSIONINFOA *os,char *out,unsigned capacity)
{
    char user[256],text[320];DWORD length=sizeof(user);const char *name="N/D";
    if(os && os->dwPlatformId==VER_PLATFORM_WIN32_WINDOWS && os->dwMajorVersion==4) {
        if(os->dwMinorVersion==90)name="Windows ME";
        else if(os->dwMinorVersion==10)name=(os->dwBuildNumber&65535)>=2222?"Windows 98 SE":"Windows 98";
    }
    memset(user,0,sizeof(user));
    if(!GetUserNameA(user,&length) || !length || length>sizeof(user) || !memchr(user,0,sizeof(user)) || !user[0])ibx_copy(user,"N/D",sizeof(user));
    wsprintfA(text,"%s | %s",name,user);ibx_copy(out,text,capacity);
}
