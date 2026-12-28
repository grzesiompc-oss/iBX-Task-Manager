#include "startup.h"
const char *ibx_startup_own_reason(unsigned r)
{
    static const char *reasons[]={"Nie odczytano","Dokładna własna wartość HKCU Run","Brak klucza HKCU Run","Brak wartości iBXTM w HKCU Run","Konflikt ścieżki lub argumentów","Nieobsługiwany typ wartości","Nieprawidłowe/za długie dane wartości","Błąd API rejestru","Nie ustalono ścieżki bieżącego EXE","Własny wpis jest w HKCU Run-: użyj MSConfig, bez tworzenia duplikatu","Konflikt obu nazw lub kilku lokalizacji/stanów: sprawdź MSConfig","Własna nazwa jest w HKLM Run/Run-: bez tworzenia kopii w HKCU","Jednoznaczny wpis starszej nazwy — migracja wyłącznie po zgodzie na ME","Nazwa własna w chronionym źródle usług/Once — bez dodawania lub migracji"};
    return r<sizeof(reasons)/sizeof(reasons[0])?reasons[r]:"Nieznana przyczyna";
}
const char *ibx_startup_move_result(int r)
{
    static const char *result[]={"Brak operacji","Odmowa / brak potwierdzonej zmiany","Przeniesienie potwierdzone",
        "Operacja nieudana — wycofanie potwierdzone","Stan niepewny — STOP, sprawdź oba klucze"};
    return r>=0 && r<5?result[r]:"Nieznany wynik";
}
