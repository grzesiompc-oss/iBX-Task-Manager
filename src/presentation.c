#include "presentation.h"
#include "core.h"
#include <string.h>
const char *ibx_about_text(void)
{
    return "iBX Task Manager " IBX_VERSION "\r\n\r\n"
        "Autor: GrzesioMPC & ChatGPT/Codex\r\n\r\n"
        "Task Manager powstał na Linux Mint z myślą o Windows 9x, a zwłaszcza WinME i platformie Intel i440BX do sprawniejszego podglądu zasobów systemowych.\r\n\r\n"
        "GrzesioMPC Made Year 2026";
}
const char *ibx_help_text(void)
{
    return "Aplikacje:\r\n"
        "Lista otwartych okien i folderów. Przełączanie, zamykanie okna po potwierdzeniu oraz Plik — Właściciel zaznaczonego okna. Najpierw zaznacz właściwe okno. Przejdź do procesu wybiera dokładny PID właściciela, po ponownej weryfikacji HWND i klasy.\r\n\r\n"
        "Autostart:\r\n"
        "Run/Run- w HKCU i HKLM: na Windows ME 4.90.3000 Włącz/Wyłącz przenosi pojedynczy zwykły, poprawny REG_SZ w obrębie tego samego ula. Nazwa aplikacji nie wymaga whitelisty. Znane wpisy i polecenia systemowe, interpretery/pośrednie loadery, niejednoznaczne dane i ścieżki pozostają chronione. Nie oznacza to automatycznej oceny bezpieczeństwa nieznanej aplikacji: użytkownik podejmuje decyzję z domyślnym Nie. Limit: 64 rekordy łącznie, nazwa 255 B i polecenie 1023 B ANSI. Niepełny skan, błąd, kolizja lub zmiana tożsamości blokują zapis. Kopia pełnych bajtów i weryfikacja obu kopii poprzedza usunięcie tylko wartości źródła. Pusty klucz pozostaje; nie usuwamy kluczy. Stan niepewny oznacza STOP, bez automatycznych napraw. Nie edytuj równolegle z MSConfig. Win9x nie zapewnia atomowości lub trwałości po utracie zasilania.\r\n\r\n"
        "Foldery użytkownika/wspólne i ich wyłączone odpowiedniki: odczyt faktycznych ścieżek z systemu; na ME lokalizowana nazwa z zasobu oryginalnego MSConfig 4.90.0.3000, bez wykonywania kodu. Nieznana wersja/ścieżka to N/D. Skróty nie są przenoszone, tworzone, usuwane ani wykonywane. Usługi, Once, INI, DOS, VxD i niepotwierdzone źródła tylko do odczytu. Windows 98/SE: bez transportu cudzych wpisów; własny wpis iBX pozostaje w osobnym menu. F5 odczytuje listę tylko w Autostarcie, bez monitorowania w tle. Zmiana dotyczy następnego logowania/startu, bez kończenia procesu lub restartu.\r\n\r\n"
        "Startup support (English): ME 4.90.3000 only, generic REG_SZ Run/Run- in the same HKCU/HKLM hive. Full identity/data and user confirmation, default No. Unknown ordinary names need no allowlist; safe application disablement is not guaranteed. System/protected/ambiguous entries, collisions, incomplete reads, services/Once/INI and all folder moves are blocked. Win98/SE foreign entries remain read-only. Source deletion follows full copy verification; uncertain result means STOP, no repair. No atomic compare-and-swap or power-loss guarantee.\r\n\r\n"
        "Nagłówki czterech kolumn Autostartu sortują w obie strony bez skanu rejestru; wybór jest przypisany do pełnego rekordu, nie numeru wiersza. F5 zachowuje go tylko przy jednoznacznej tożsamości. Pauza wstrzymuje pomiary okresowe; świadoma ręczna zmiana i F5 są dozwolone bez wznowienia pauzy.\r\n\r\n"
        "Dymki zasobnika: opcja domyślnie włączona, powiadomienie tylko na działającej ikonie i powłoce z potwierdzonym wsparciem. Start i skuteczna minimalizacja dają jeden dymek; brak wsparcia lub błąd pomijamy bez okna. Bez powtórek na timerze. Plik — Wymuś restart jest opcją awaryjną z domyślnym NIE i ryzykiem utraty niezapisanych danych. Jedno żądanie API, bez gwarancji zakończenia restartu.\r\n\r\n"
        "English: startup column sorting preserves record identity; pause permits manual validated actions. Own name iBXTM, explicit verified legacy rename on ME only; never auto-migrate. Balloons require supported Shell and a working icon, optional. Forced restart is an emergency action with default No and possible data loss.\r\n\r\n"
        "Procesy:\r\n"
        "Lista procesów, PID, wątków i priorytetów. Informacje o procesie pokazują dostępne dane obrazu EXE. Zakończenie wymaga potwierdzenia tożsamości i zgody; procesy chronione pozostają zablokowane.\r\n\r\n"
        "Wydajność:\r\n"
        "Cztery panele CPU, RAM, zasobów SYSTEM/USER/GDI i SWAP. Wykresy pokazują historię ostatnich 60 sekund próbek. Maksymalna wielkość SWAP pochodzi z MaxPagingFileSize [386Enh] SYSTEM.INI (KiB), czytanego raz przy starcie. Automatyczna oznacza potwierdzony brak maksimum z Paging=on albo bez Paging. Błąd, nieznane Paging, pusta/nieprawidłowa wartość lub niespójny odczyt to N/D. To limit konfiguracji, nie aktywny rozmiar pliku. Brak ustawienia: Automatyczna; błąd lub nieznana wartość: N/D. Nie zmieniamy konfiguracji wymiany. Czas pracy Windows jest minimalnym potwierdzonym czasem pracy systemu.\r\n\r\n"
        "Sprzęt:\r\n"
        "Dostępne informacje CPUID, pamięci podręcznej i systemowe wpisy PCI/PnP. Wpis rejestru może być historyczny. Program nie zmienia konfiguracji sprzętu.\r\n\r\n"
        "Zmierz CPU (~4 s) zleca ręczny pomiar TSC przy widocznej zakładce Sprzęt i wyłączonej pauzie. Pomiar nie uruchamia się automatycznie. Zmiana zakładki, pauza, ukrycie i zasilanie anulują bieżącą próbę, zachowując ostatni zakończony wynik z tej sesji. Krok prezentacji 1 MHz nie oznacza dokładności do 1 MHz. Wynik jest przybliżeniem zegara TSC, nie miarą mocy obliczeniowej ani gwarantowanym zegarem rdzenia każdego CPU. Nie zapisujemy go w ustawieniach. Odczytaj GPU jednorazowo odczytuje model i producenta aktywnego adaptera przez Windows API; brak wiarygodnych danych to N/D. Bez pomiarów zegarów lub obciążania GPU.\r\n\r\n"
        "Zasobnik:\r\n"
        "Ikony CPU, RAM i zasobów wybiera się osobno. Kolory, aktywne ikony i minimalizacja są zapamiętywane. Dwuklik ikony przywraca okno. Uruchamiaj w zasobniku jest domyślnie wyłączone; ukrycie wymaga dodanej ikony, inaczej okno pozostaje widoczne. Autostart aplikacji używa nazwy iBXTM w HKCU Run. Starsza nazwa GrzesioMPC_iBXTM jest rozpoznawana i chroniona. Menu proponuje świadomą migrację wyłącznie nazwy na ME po pełnej weryfikacji; ul, Run/Run-, dane i stan pozostają bez zmian. Nowe dodanie używa /autostart; samo uruchomienie z tym argumentem wymaga też pasującego aktywnego własnego wpisu, aby wyświetlić powitanie autostartu. To konwencja, nie dowód pochodzenia procesu. Brak tej wartości nie wyklucza startu przez systemowy folder Autostart, HKLM lub inną nazwę. Nie dodawaj drugiego wpisu, gdy program już startuje z Windows. Obie nazwy/obie kopie lub inna instalacja oznaczają konflikt: sprawdź MSConfig, bez nadpisania i automatycznej migracji. Wyłączony wpis nie jest włączany zmianą nazwy. Przeniesiony EXE lub obcy wpis to konflikt, bez automatycznej naprawy. Oba warianty współdzielą blokadę jednej instancji; drugie uruchomienie przywraca istniejące okno, jeśli jest już utworzone. Minimalizacja do zasobnika wymaga działającej ikony.\r\n\r\n"
        "Odświeżanie:\r\n"
        "Szybkie 500 ms, normalne 1000 ms, wolne 4000 ms lub własne 250–10000 ms. Zasobnik — Odświeżanie zasobnika: niezależne 1000/2000/5000/10000 ms, domyślnie 2000 ms. Jedyny timer obsługuje oba terminy, wspólne próbki są używane ponownie. Ukryte zakładki nie są odświeżane dla Tray. Pauza wstrzymuje oba harmonogramy. F5 odświeża także podczas pauzy. Ctrl+N otwiera Nowe zadanie.\r\n\r\n"
        "Licencje:\r\n"
        "Pomoc — Licencje zawiera pełne MIT i Open Watcom oraz informacje o źródłach komponentów. Tekst jest dostępny bez internetu i bez plików obok EXE.\r\n\r\n"
        "Ograniczenia:\r\n"
        "N/D oznacza brak wiarygodnych danych, a nie zero. Tryb ścisły CPU zwraca N/D. CPU i RAM poszczególnych procesów oraz aktywne AGP/IRQ/DMA są niedostępne. Zegar TSC jest przybliżeniem; mnożnik, FSB i zegary GPU/VRAM to N/D. Historyczne próby na Windows ME nie wykazały jednoznacznego spadku wydajności. Zaobserwowana zmiana globalnego zajęcia pamięci RAM wynosi około 0,5 MiB. Rzeczywiste wartości zależą od konfiguracji systemu. To nie jest pomiar prywatnego RAM procesu; liczbowy narzut CPU nie został ustalony. Win9x ANSI; inne języki i DPI wymagają testów.";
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
