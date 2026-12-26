# Historia zmian / Changelog

## v0.6.1 Preview

- Naprawiono kolizję WM_COMMAND między sprzętem a trzema interwałami Tray.
  Tray zachował 170–173, sprzęt przeniesiono na 190–192; centralne ID kontrolek.
- Wszystkie cztery interwały Tray są testowane przez rzeczywisty dispatcher
  obu menu, z pauzą, widocznością, zakładkami, ustawieniami i aktywnym TSC.
- Wspólny komunikat pauzy CPU/GPU i poprawny opis kroku prezentacji 1 MHz.
- Funkcjonalny odbiór operatora: 21/21 PASS; Stage 9/9.1 zamknięte funkcjonalnie.
  EXE publikowany bez rekompilacji.
- Uzupełnienie dokumentacji (Stage 9.2): próby porównawcze wydajności i krótki
  test globalnego RAM na ME; wnioski w [RELEASE_STATUS.md](RELEASE_STATUS.md).
  Bez zmian EXE, tagu lub archiwów wydania.

## v0.6.0 — baza rozwoju, zastąpiona hotfixem przed publikacją Preview

- Ręczny TSC i odczyt modelu/producenta GPU w Release, zachowanie ostatniego
  wyniku, krok 1 MHz, czytelne stany przycisków i komunikaty.
- Pominięcie zer BSS w PE bez kompresji i bez zmiany obrazu sekcji w pamięci.
- Ograniczenie powtórnej pracy przy odświeżaniu statycznej tabeli Sprzęt.
- Pełne licencje i uproszczony tytuł przeniesione z publicznego Stage 8.1.

## v0.5.0 Preview — opublikowany punkt odniesienia

- Publiczny Release: aplikacje/procesy, monitoring zasobów, Tray, CPUID/PnP,
  odczyt Autostartu i zarządzanie własnym wpisem, pomoc/licencje offline.
- Odbiór ME i publikacja operatora; historyczne pliki i archiwa zachowane.

English: v0.6.1 fixes hardware/tray command collisions, unifies paused CPU/GPU
messages and corrects the 1 MHz description. v0.6.0 introduced manual TSC/GPU,
last-result retention and PE/UI optimizations. Functional approval does not itself
establish measured per-process CPU/RAM overhead or long-duration compatibility.
Stage 9.2 adds documentation of subsequent limited physical observations.
