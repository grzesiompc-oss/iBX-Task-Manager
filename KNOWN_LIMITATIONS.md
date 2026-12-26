# Ograniczenia / Known limitations

- Odbiór funkcjonalny v0.6.1 zatwierdzono. Próby porównawcze na ME nie wykazały
  jednoznacznego spadku wydajności; liczbowy narzut CPU pozostaje nieustalony.
  Zaobserwowana zmiana globalnego RAM (~0,5 MiB) nie jest prywatną pamięcią
  procesu. Dalsza walidacja długotrwała i trendów zasobów pozostaje otwarta.
  File size / SizeOfImage do not establish private RAM.
  [Zakres obserwacji / Scope](RELEASE_STATUS.md).
- ME nie ustanawia pełnego pokrycia Win98/SE, języków, DPI i motywów.
  Windows XP/Vista/7 is unsupported. N/D means missing/untrusted data, not zero.
- CPUUsage jest globalnym licznikiem Windows, bez korekty spoczynku;
  SYSTEM/USER/GDI również są globalne. CPU/RAM procesów pozostają N/D.
- TSC tylko na żądanie, CPUID/SEH/GetTickCount, 4000–10000 ms. Krok 1 MHz
  nie oznacza takiej dokładności. Ostatni wynik jest historyczny, tylko w sesji.
  Nie wylicza się FSB/mnożnika ani nie koryguje wyniku do BIOS/modelu.
- GPU model/vendor z aktywnego adaptera Windows, cache sesji. Nierozpoznane
  dane to N/D. Bez nowych mechanizmów GPU, zegarów GPU/VRAM, temperatur lub
  benchmarków. No NVIDIA library execution or direct hardware access.
- PnP może być historyczne. Cache CPU wymaga rozpoznanych deskryptorów.
  Brak SPD, aktywnego AGP/IRQ/DMA i modelu płyty z samego ID chipsetu.
- SWAP opisuje liczniki VMM i limit SYSTEM.INI, nie długość WIN386.SWP.
  Nieznany kontrakt/licznik daje N/D; odczyty nie są atomowe.
- Cudzy Autostart tylko do odczytu. Własny wpis Run wymaga kontroli własności,
  zgody i kopii. Brak automatycznej migracji; rejestr Win9x nie jest transakcją.
- Proces wymaga aktualnej tożsamości/PID/uchwytu; krytyczne lub niepewne
  przypadki są odmawiane. Rozmiar obrazu EXE nie jest pamięcią procesu.
- Uptime jest minimum; nieobserwowane wielokrotne obroty DWORD są nieodtwarzalne.
- Ring 3, bez sterownika, portów/PCI/MSR/PLL i zmian BIOS lub parametrów GPU.
  Brak Ethernet/dysku, benchmarku, nowej zakładki lub edycji cudzego Autostartu.
- Źródła są wydzielonym Release; nowej budowy SOURCE.zip nie wykonywano przy
  przygotowaniu publikacji. [Zakres dowodu](RELEASE_STATUS.md).
