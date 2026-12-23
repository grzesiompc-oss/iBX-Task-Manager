#include "startup.h"
const char *ibx_startup_own_reason(unsigned r)
{
    static const char *reasons[]={"Nie odczytano","Dokładna własna wartość HKCU Run","Brak klucza HKCU Run","Brak wartości GrzesioMPC_iBXTM w HKCU Run","Konflikt ścieżki lub argumentów","Nieobsługiwany typ wartości","Nieprawidłowe/za długie dane wartości","Błąd API rejestru","Nie ustalono ścieżki bieżącego EXE"};
    return r<sizeof(reasons)/sizeof(reasons[0])?reasons[r]:"Nieznana przyczyna";
}
