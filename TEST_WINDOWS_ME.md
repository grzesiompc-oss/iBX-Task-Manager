# Protokół i odbiór Windows ME — v0.5.0 Preview

**Stage 8.1 zatwierdzony przez operatora.** Niezależny audyt techniczny
ChatGPT zakończył się pozytywnie. Zaakceptowany IBXTM.EXE: **296448 B**, SHA256:

```text
ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab
```

Operator potwierdził użycie wydania odpowiadającego dostarczonemu manifestowi.
Zdjęcie potwierdza treść manifestu, nie niezależne obliczenie SHA256 na ME.
Nie przypisuje się fotografii silniejszego dowodu. Testy hosta pozostają
osobnym źródłem wyników. [Aktualny status](RELEASE_STATUS.md).

Poniższa lista zachowuje powtarzalny protokół do przyszłych kontroli; nie jest
nowym warunkiem publikacji zatwierdzonego artefaktu ani szczegółowym logiem
wykonania każdego podpunktu. Zachowano wcześniejsze kopie. Nie zmieniaj BIOS,
sterowników, sprzętu, SWAP ani Autostartu do samej kontroli.

1. Rozpakuj wydanie do osobnego katalogu. Zapisz prywatnie system,
   rozdzielczość i dokładną ścieżkę uruchamianego EXE. Ustal SHA256 **tego
   egzemplarza**, np. sprawdzonym narzędziem albo na hoście (`sha256sum IBXTM.EXE`)
   po odczytaniu pliku z rzeczywistej ścieżki testu. Nie zastępuj tego samą
   sumą ZIP lub nieuruchamianej kopii. Po teście sprawdź zachowanie sumy.
2. Zamknij wcześniejszą instancję i uruchom wydanie. Dokładny tytuł:
   **iBX Task Manager 0.5.0**, bez Stage i Release. Nagłówek system | użytkownik,
   ikona i reszta interfejsu mają pozostać bez zmian. O programie ma tę samą
   zaakceptowaną treść, autorów i rok.
3. Otwórz Pomoc — Licencje. Przy 800x600 sprawdź czytelność, polskie znaki,
   zawijanie długich adresów, pionowe przewijanie i zmianę rozmiaru. Pole jest
   tylko do odczytu. Przewiń od początku do końca (także Ctrl+End): widoczne
   pełne MIT, pełna SOWPL 1.0 z EXHIBIT A i ostatnim zdaniem, wszystkie
   copyright, informacja o akceptacji i źródła przypiętej rewizji
   ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b. Nie otwiera się przeglądarka.
4. Zamknij okno przyciskiem Zamknij i X; powtórz kilka razy. Główne okno ma
   odzyskać sterowanie. Opcjonalnie sprawdź Esc i inny rozmiar okna. Sprawdź,
   że Pomoc — O programie oraz Obsługa i ograniczenia nadal działają.
5. Sprawdź działanie bez internetu i bez plików obok EXE: skopiuj wyłącznie
   wydanie do innego katalogu testowego, zamknij wszystkie instancje i uruchom
   tę kopię. Wspólny mutex przy działającej pierwszej kopii przywróciłby jej
   okno zamiast uruchomić nową. Licencje muszą pozostać kompletne. Nie zmieniaj
   własnego wpisu Run; inna ścieżka może pokazać oczekiwany konflikt. W dystrybucji
   nadal zachowujemy zewnętrzne pliki licencyjne, mimo osadzenia ich w EXE.
6. Krótka regresja: Aplikacje, Procesy, Wydajność, Sprzęt i odczyt Autostartu;
   CPU/RAM/SYSTEM/USER/GDI/SWAP według dostępnych źródeł, pauza i F5. Nie
   wywołuj prób sprzętowych ani kończenia procesów krytycznych.
7. Sprawdź zasobnik, minimalizację i przywrócenie, potem poprawne zamknięcie
   programu i usunięcie ikon. Responsywność nie jest pomiarem narzutu CPU/RAM.

Przy powtarzaniu prób zapisz PASS / FAIL / NIE TESTOWANO i identyfikację
faktycznie użytego pliku. Ścieżki i dane użytkownika pozostają prywatne.
Odbioru tego wydania nie przenosi się automatycznie na inny EXE lub platformę.

English: Stage 8.1 and physical Windows ME tests are approved by the operator
following a positive independent technical audit. The operator confirms the
release corresponding to the supplied manifest; the photograph records the
manifest text, not an independent hash calculation on ME. The checklist is
retained for repeatable future checks and is not another approval requirement.
