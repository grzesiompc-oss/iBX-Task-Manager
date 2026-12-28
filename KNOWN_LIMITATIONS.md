# Ograniczenia / Known limitations — v0.7.0 Preview

- Windows 98/SE nie mają pełnej walidacji fizycznej. XP/Vista/7 niewspierane.
- Zapis zwykłego Autostartu tylko ME 4.90.3000, poprawny niekrytyczny REG_SZ,
  Run/Run- w tym samym HKCU albo HKLM, świeże odczyty i świadoma zgoda domyślnie NIE.
  Nie gwarantujemy bezpiecznego wyłączenia dowolnej aplikacji lub atomowości Win9x.
- Foldery, RunServices, RunOnce, INI i cudze wpisy Win98/SE tylko odczyt.
  Nie edytuj jednocześnie przez MSConfig. Niepewny stan oznacza STOP.
- 64 rekordy łącznie, nazwa 255 B, REG_SZ 1024 B z końcowym NUL; pełne dane,
  bez obcinania do zapisu. Błąd/limit/kolizja/zmiana tożsamości blokują operację.
- Obie własne nazwy chronione. Nowy iBXTM w HKLM jest chronionym konfliktem
  lokalizacji dla osobnego menu; bez kopii w HKCU i bez wymuszenia dymka autostartu.
  Stara nazwa może być zmieniona tylko jawnie na ME, ten sam EXE/ul/klucz/stan/RAW.
  Bez migracji ścieżki instalacji/wariantu. Stary wpis bez argumentu pozostaje ważny.
- Dymek tylko przy działającej ikonie i potwierdzonym wsparciu powłoki; brak
  wsparcia lub błąd daje ciche pominięcie. Czas zależy od powłoki. /autostart
  plus aktywny zgodny własny wpis to konwencja, nie dowód pochodzenia procesu.
- Restart wymaga ostrzeżenia i zgody; ryzyko utraty danych. Jedno żądanie API
  bez obejść/ponawiania. Sukces żądania nie potwierdza zakończenia restartu.
- N/D nie jest zerem. Prywatny RAM i liczbowy narzut CPU v0.7.0 niezmierzone.
  Historyczne próby v0.6.1: brak jednoznacznego spadku wydajności, ok. 0,5 MiB
  zmiany globalnego zajęcia RAM; nie prywatna pamięć procesu ani pomiar v0.7.0.
- TSC ręcznie i na obsługiwanym CPU, przybliżony zegar TSC, nie moc obliczeniowa.
  GPU na żądanie bez eksperymentalnych providerów. Per-process CPU/RAM N/D.
- ANSI/CP1250 i inne języki/DPI wymagają testów. Jeden timer, bez dodatkowych
  wątków/sterownika, Ring 3, bez VxD/portów/MSR/PLL i zmian sprzętu.

English: Windows 98/SE validation is incomplete; XP/Vista/7 are unsupported.
Only ordinary verified REG_SZ Run/Run- in the same hive on ME can be moved,
after protection checks and explicit default-No consent. Other sources remain
read-only. There is no atomicity or safe-disablement guarantee. Own-name rename
preserves the key/state/type/full RAW and never migrates an installation path.
Balloons depend on a working icon and supported shell. Forced reboot risks
unsaved data; one accepted API request is not proof of completed reboot.
No v0.7.0 CPU-overhead/private-process-RAM measurement or long-term stability
claim. Historical v0.6.1 global-RAM observations do not measure v0.7.0.
