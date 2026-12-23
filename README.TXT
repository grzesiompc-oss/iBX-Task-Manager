iBX Task Manager 0.5.0 - Preview
================================
Autor: GrzesioMPC & ChatGPT/Codex
GrzesioMPC Made Year 2026

O PROJEKCIE
-----------
iBX Task Manager to lekki, natywny mened¿er zadañ dla Windows 9x,
ze szczególnym uwzglêdnieniem Windows ME i platformy Intel i440BX.
Interfejs inspirowany jest mened¿erem zadañ Windows 2000.
Program napisano w C, wykorzystuj¹c Win32 ANSI i Open Watcom.
Nie wymaga w³asnego sterownika VxD ani zmian konfiguracji sprzêtu.

FUNKCJE WYDANIA RELEASE
----------------------
- Lista aplikacji, prze³¹czanie i zamykanie okien.
- Lista procesów, informacje i zabezpieczone zakoñczenie procesu.
- Uruchamianie nowych zadañ (Ctrl+N).
- Monitor CPU, RAM, zasobów SYSTEM/USER/GDI i pliku wymiany.
- Czas pracy systemu (minimalny potwierdzony).
- Autostart: przegl¹d wpisów i zarz¹dzanie w³asnym wpisem programu.
- Identyfikacja CPU, cech CPUID, cache i zapisanych urz¹dzeñ PCI/PnP.
- Ikony CPU, RAM i zasobów w zasobniku systemowym.
- Niezale¿ne interwa³y okna i zasobnika, pauza i odœwie¿anie F5.
- Zapamiêtywanie ustawieñ oraz uruchamianie w zasobniku.

WYMAGANIA I ZGODNOŒÆ
-------------------
Docelowo: Windows 98, 98 SE i ME, procesor klasy Pentium II lub nowszy.
Fizyczne testy funkcjonalne: Windows ME, MSI MS-6163, Intel i440BX,
procesor Intel P6 Coppermine i NVIDIA GeForce4 MX 440.
Pe³na zgodnoœæ z Windows 98/98 SE nie zosta³a jeszcze potwierdzona.
Windows 7: zaobserwowano czêœciowe dzia³anie w trybie zgodnoœci;
nie jest to oficjalnie obs³ugiwany system. CPU, SWAP i lista procesów
nie dzia³aj¹ tam prawid³owo. Inne odczyty mog¹ mieæ inn¹ semantykê.

URUCHOMIENIE
------------
Rozpakuj wydanie Release do osobnego katalogu i uruchom IBXTM.EXE.
Nie kopiuj ani nie podmieniaj bibliotek systemowych lub sterowników.
Program zapamiêtuje ustawienia bie¿¹cego u¿ytkownika w rejestrze.
W razie konfliktu w³asnego autostartu wy³¹cz wpis w poprzedniej
wersji uruchomionej z pierwotnej œcie¿ki, nastêpnie w³¹cz w nowej.

OGRANICZENIA WERSJI 0.5.0
------------------------
N/D oznacza brak wiarygodnych danych, a nie wartoœæ zero.
CPUUsage pochodzi z liczników systemowych Windows 9x.
Nie jest niezale¿nym pomiarem fizycznego obci¹¿enia procesora.
Wpisy PCI/PnP nie potwierdzaj¹ bie¿¹cej konfiguracji magistrali.
Pomiar TSC i rêczny odczyt GPU nie s¹ dostêpne w Release 0.5.0.
Taktowania GPU/VRAM, FSB, mno¿nik i aktywne DMA/AGP mog¹ byæ N/D.
Autostart innych aplikacji jest tylko do odczytu.
Nie ma monitorowania transferów dyskowych ani Ethernetu.
Rzeczywisty narzut CPU/RAM nie zosta³ jeszcze iloœciowo potwierdzony.
Wydanie Preview nie oznacza pe³nej walidacji wszystkich konfiguracji.

DALSZY ROZWÓJ
-------------
Optymalizacja Release, pomiar TSC z rozdzielczoœci¹ 1 MHz,
udostêpnienie pomiaru CPU i identyfikacji GPU w Release,
dokoñczenie Autostartu oraz testy zgodnoœci i stabilnoœci.
Dalsze funkcje zale¿¹ od dostêpnoœci bezpiecznych Ÿróde³ danych.

POCHODZENIE I LICENCJE
---------------------
Wersja Developer jest prywatnym œrodowiskiem badawczym projektu.
Informacje o licencji w³asnego kodu nale¿y sprawdziæ w repozytorium.
Program wykorzystuje niemodyfikowane sk³adniki biblioteki Open Watcom.
Portions Copyright (c) 1983-2002 Sybase, Inc. All Rights Reserved.
Open Watcom: https://github.com/open-watcom/open-watcom-v2
Warunki licencji Open Watcom nale¿y do³¹czyæ do dystrybucji.
Projekt niezale¿ny, niepowi¹zany z Microsoft, Intel ani NVIDIA.

Nowoczesna diagnostyka. Klasyczny interfejs. Natywna architektura.
