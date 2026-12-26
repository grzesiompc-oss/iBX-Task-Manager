# iBX Task Manager v0.6.1 Preview

Lekkie, natywne narzędzie do zarządzania zadaniami i monitorowania zasobów
Windows 9x, ze szczególnym uwzględnieniem Windows ME i platformy Intel i440BX.
Autorzy: **GrzesioMPC & ChatGPT/Codex**. GrzesioMPC Made Year 2026.
[English](README_EN.md).

## Zrzut ekranu / Screenshot

![iBX Task Manager](Obraz%20rzeczywisty.bmp)

*Zrzut z wcześniejszego wydania / Screenshot from an earlier release.*

## Funkcje Release

- Aplikacje: przełączanie, zamykanie okna po potwierdzeniu i przejście do PID właściciela.
- Procesy: lista, informacje o obrazie EXE i chronione zakończenie po kontroli tożsamości.
- Nowe zadanie Ctrl+N, cztery panele CPU/RAM/zasobów/SWAP i wykresy historii.
- Minimalny potwierdzony czas pracy Windows; zasoby SYSTEM, USER, GDI.
- Inwentaryzacja Autostartu; jawne zarządzanie wyłącznie własnym wpisem HKCU Run.
- CPUID, cache, wpisy PCI/PnP; ręczne **Zmierz CPU (~4 s)** i **Odczytaj GPU**.
- Trzy ikony Tray, kolory, osobne interwały okna i Tray, pauza/F5, ustawienia.
- Pełne licencje MIT/Open Watcom w Pomoc — Licencje, również offline z samym EXE.

Stage 9.1 naprawia kolizję poleceń sprzętu z interwałami Tray. Wszystkie cztery
interwały 1000/2000/5000/10000 ms są odrębne od interwału okna. CPU/GPU podczas
pauzy pokazują wspólny komunikat; pauza nie wyłącza się samoczynnie.
[Historia zmian](CHANGELOG.md).

## Uruchomienie i status

Rozpakuj BINARY.zip do osobnego katalogu i uruchom **IBXTM.EXE**.
Zachowaj zewnętrzne README.TXT, LICENSE, NOTICE.TXT, RUNTIME.TXT i WATCOM.TXT.
Plik: **100864 B / 98.5 KiB**, SHA256
`e2dafb06e253529d54aece84b9ab6e5f72f48316d21063af569fbc60c749c5cb`. **Odbiór funkcjonalny zatwierdzony przez operatora, 21/21 PASS**.
[Zakres odbioru](RELEASE_STATUS.md).

Windows 98/98 SE/ME, procesor klasy Pentium II lub nowszy, Win32 ANSI/Ring 3.
Bez instalatora, sterownika lub dodatkowego środowiska. UI jest polskie.
Testy ME nie oznaczają pełnej walidacji Win98/SE; Windows XP/Vista/7 niewspierany.
Druga instancja przywraca istniejące okno. Przeniesienie EXE może ujawnić
konflikt własnego Autostartu; brak automatycznej migracji lub naprawy wpisów.
Nie kopiuj bibliotek systemowych/NVIDIA do katalogu programu.

## Pomiary i granice

TSC jest ręcznym przybliżeniem, nie benchmarkiem lub uniwersalnym zegarem
rdzenia. Krok prezentacji 1 MHz nie jest gwarancją dokładności 1 MHz. Nie
stosuje się korekcji do BIOS/modelu. Anulowanie/błąd zachowuje ostatni poprawny
wynik z sesji, jawnie oznaczony jako historyczny; restart daje N/D.
GPU: aktywny główny adapter z Windows API, model i rozpoznany producent;
brak potwierdzonych danych pozostaje N/D. Nie rozszerzono funkcjonalności GPU.
Zegary GPU/VRAM, temperatura i benchmark nie są zaimplementowane.

CPUUsage i SYSTEM/USER/GDI są globalnymi licznikami Windows. RAM/CPU procesów
są N/D. SWAP to liczniki VMM i limit konfiguracji, nie długość WIN386.SWP.
### Wydajność i pamięć

W porównawczych próbach na fizycznym Windows ME / Intel i440BX nie wykazano jednoznacznego spadku wydajności; nie wyznaczono liczbowego narzutu CPU. Krótki test uruchamiania i zamykania wykazał zmianę globalnego zajęcia RAM rzędu 0,5 MiB. Nie jest to pomiar prywatnej pamięci procesu ani gwarancja dla innych konfiguracji.
Dalsza walidacja długotrwała pozostaje otwarta. Mniejszy EXE nie dowodzi
mniejszego prywatnego RAM. [Pełne ograniczenia](KNOWN_LIMITATIONS.md).

## Źródła i licencje

Ten katalog zawiera wyłącznie publiczne źródła Release. [BUILD.md](BUILD.md)
opisuje zewnętrzny Open Watcom. Zachowano zaakceptowany EXE bez rekompilacji;
publiczną ścieżkę Release porównano po preprocesorze. Nie przeprowadzano
nowej budowy z SOURCE.zip. [Status](RELEASE_STATUS.md).

Własne materiały w zakresie praw GrzesioMPC: [MIT](LICENSE). Niemodyfikowane
komponenty clib3r zachowują SOWPL 1.0; nie są objęte MIT. [THIRD_PARTY.md](THIRD_PARTY.md),
[RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md). Runtime i licencje nie zmieniły się.
Tag **v0.6.1**, nazwa **iBX Task Manager v0.6.1 Preview**, **Pre-release**.
Publikacja ręczna: [PUBLISHING.md](PUBLISHING.md). Historyczny v0.5.0 zachowano.
