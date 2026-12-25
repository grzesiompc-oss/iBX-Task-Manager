# iBX Task Manager v0.5.0 Preview

Lekkie, natywne narzędzie do zarządzania zadaniami i monitorowania zasobów, zwany jako Menadżer zadań.
Wsparcie dla Windows 9x, ze szczególnym uwzględnieniem Windows ME oraz Intel i440BX.
Autorzy: **GrzesioMPC & ChatGPT/Codex**. Rok wydania: 2026.
[English](README_EN.md).

## Funkcje Release

- Lista aplikacji, przełączanie i zamykanie okien; przejście do procesu właściciela.
- Lista procesów, informacje o pliku EXE i zakończenie po potwierdzeniu,
  weryfikacji tożsamości oraz sprawdzeniu ochrony procesów krytycznych.
- Nowe zadanie (Ctrl+N), cztery panele CPU/RAM/zasoby/SWAP i historia próbek.
- Minimalny potwierdzony czas pracy Windows; zasoby SYSTEM, USER i GDI.
- Przegląd Autostartu; jawne zarządzanie wyłącznie własnym wpisem HKCU Run.
- CPUID, cechy CPU, rozpoznane deskryptory cache i systemowe zapisy PCI/PnP.
- Trzy ikony zasobnika, kolory, osobne interwały okna i zasobnika,
  pauza/F5, zapamiętywanie ustawień i start w zasobniku.
- Pomoc — Licencje: pełne MIT i SOWPL oraz informacje o źródłach w EXE,
  dostępne bez internetu i bez plików zewnętrznych. Tytuł: iBX Task Manager 0.5.0.

Natywne C, Win32 ANSI, x86 32-bit, Open Watcom; wyłącznie Ring 3.
Bez własnego sterownika, instalatora, .NET ani dodatkowego środowiska uruchomieniowego.
Interfejs v0.5.0 jest polski. Dokumentacja angielska nie oznacza tłumaczenia GUI.

## Uruchomienie i zgodność

Rozpakuj paczkę binarną do własnego katalogu i uruchom **IBXTM.EXE**.
Paczka zawiera **zatwierdzone wydanie v0.5.0 Preview / Stage 8.1**:
296448 B, SHA256 `ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab`.
Operator zatwierdził fizyczne testy Windows ME, a niezależny audyt techniczny
ChatGPT zakończył się pozytywnie. [Status i zakres odbioru](RELEASE_STATUS.md).
Operator potwierdził użycie wydania zgodnego z dostarczonym manifestem;
zdjęcie potwierdza treść manifestu, nie niezależne obliczenie SHA256 na ME.
Zachowaj README.TXT, LICENSE, NOTICE.TXT i WATCOM.TXT obok programu.
Nie kopiuj ani nie podmieniaj bibliotek Windows i sterowników.
Ustawienia należą do bieżącego użytkownika; druga instancja przywraca istniejące okno.
Przy przenoszeniu EXE własny autostart może zgłosić konflikt. Wyłącz go jawnie
w starej kopii uruchomionej z pierwotnej ścieżki, a następnie włącz w nowej.
Sprawdź też odrębne źródła Autostartu, aby uniknąć podwójnego uruchamiania.

Cel: Windows 98 / 98 SE / ME, procesor klasy Pentium II lub nowszy.
Operator zatwierdził testowany zakres v0.5.0 na fizycznym Windows ME,
MSI MS-6163 / i440BX / Intel P6 Coppermine. Nie jest to pełna walidacja
wszystkich konfiguracji. Windows 98/98 SE pozostają bez pełnej walidacji fizycznej.
Stage 8.1 i powyższy artefakt zatwierdzono decyzją operatora. Nie rozszerza
to zakresu odbioru na inne konfiguracje lub pełną zgodność Windows 98/98 SE.
Windows 7 w trybie zgodności wykazał częściowe działanie; **nie jest wspierany**.
CPU, SWAP i lista procesów nie działały tam prawidłowo lub wskazywały N/D.

## Granice wydania

N/D oznacza brak wiarygodnych danych, a nie zero. CPUUsage pochodzi z Windows,
SWAP z liczników VMM, a wpisy sprzętu z CPUID i rejestru PnP.
CPU/RAM poszczególnych procesów są niedostępne. Cudzy Autostart jest tylko do odczytu.
Pomiar TSC i ręczny odczyt GPU należą do prywatnego Developer i **nie są
funkcjami Release v0.5.0**. W tej kopii źródeł nie ma ich implementacji.
Nie potwierdzono ilościowego narzutu CPU poniżej 1% ani dodatkowego RAM poniżej 2 MiB.
Szczegóły: [znane ograniczenia](KNOWN_LIMITATIONS.md).

## Źródła, kompilacja i licencje

Ten katalog jest samodzielnym zestawem źródeł publicznego Release.
[BUILD.md](BUILD.md) opisuje zewnętrzny Open Watcom i kompilację na Linux x86_64.
Toolchain nie jest dołączony. Paczka binarna zawiera zaakceptowany EXE z
osadzonymi licencjami i uproszczonym tytułem. Podczas ostatecznego pakowania
nie zmieniano kodu ani EXE i nie uruchamiano kompilacji; zachowano uprzednio
zweryfikowane wejścia budowy. [Porównanie](BINARY_COMPARISON.md).

[MIT](LICENSE) obejmuje własny kod i materiały objęte prawami GrzesioMPC.
Podmiot udzielający licencji: Copyright (c) 2026 GrzesioMPC.
Podpis autorów aplikacji pozostaje GrzesioMPC & ChatGPT/Codex.
Niemodyfikowane składniki biblioteki Open Watcom zachowują własną licencję;
MIT nie obejmuje tych składników. [Informacje zewnętrzne](THIRD_PARTY.md).
Oryginalny README.TXT operatora zachowano bajtowo (Windows-1250, CRLF).

Źródła faktycznych 19 modułów runtime, przypięta rewizja, materiały budowy
i sposób weryfikacji są w [RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md).
Informację o źródłach oraz pełne licencje osadzono w wykonywanej ścieżce menu;
ich realizację i pochodzenie oceniono odrębnie od samego istnienia okna.
**Stage 8.1 zatwierdzony; ostateczne paczki przygotowane do ręcznej publikacji.**
Publikacji dokonuje operator. Tag: `v0.5.0`, nazwa **iBX Task Manager v0.5.0 Preview**,
oznaczenie **Pre-release**. [Dokładna lista plików](PUBLISHING.md).
Wzmianki o funkcjach Developer w „Obsługa i ograniczenia” pozostawiono
decyzją operatora do korekty w Stage 9. Nie włączają one tych funkcji w Release.

## Zrzut ekranu / Screenshot

iBX Task Manager v0.5.0 Preview — Windows ME, Intel i440BX.

![iBX Task Manager](Obraz%20rzeczywisty.bmp)
