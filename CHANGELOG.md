# v0.7.0 Preview

Verified ordinary ME HKCU/HKLM Run/Run- management, four-column sorting and
correct record identity, conservative own-name migration to iBXTM, native
optional Tray balloons, explicit /autostart convention and guarded forced
reboot command with warning/default No. Full existing host regression and
additional own-entry classification gate. Read-only sources and all protections
retained; no additional timer/thread. Functional operator results have explicit
exceptions; see TEST_WINDOWS_ME.md. Public Release only. Manual publication pending.

Zmiany i ograniczenia szczegółowo opisano w README.md i KNOWN_LIMITATIONS.md.
Poniżej zachowana historia opublikowanego v0.6.1; jej statusy dotyczą dawnych wersji.

# Historia zmian / Changelog

## v0.6.1 Preview

- Naprawiono kolizję WM_COMMAND między sprzętem a trzema interwałami Tray.
  Tray zachował 170–173, sprzęt przeniesiono na 190–192; centralne ID kontrolek.
- Wszystkie cztery interwały Tray są testowane przez rzeczywisty dispatcher
  obu menu, z pauzą, widocznością, zakładkami, ustawieniami i aktywnym TSC.
- Wspólny komunikat pauzy CPU/GPU i poprawny opis kroku prezentacji 1 MHz.
- Funkcjonalny odbiór operatora: 21/21 PASS; Stage 9/9.1 zamknięte funkcjonalnie.
  Długie próby i CPU/RAM nadal niezweryfikowane. EXE publikowany bez rekompilacji.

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
last-result retention and PE/UI optimizations. Functional approval does not
establish measured CPU/RAM overhead or long-duration compatibility.
