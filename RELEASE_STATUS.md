# Status wydania / Release status

**v0.6.1 Preview zatwierdzony funkcjonalnie. Stage 9 i Stage 9.1 zamknięte
funkcjonalnie decyzją operatora: 21/21 PASS, obejmujące oba warianty.**
Ta paczka zawiera wyłącznie publiczny Release. Przygotowano ją do ręcznej
publikacji. Nie wykonano automatycznej publikacji ani Stage 10.

| Zatwierdzony Release | Wartość |
|---|---|
| Plik | IBXTM.EXE |
| Rozmiar | 100864 B / 98.5 KiB |
| SHA256 | `e2dafb06e253529d54aece84b9ab6e5f72f48316d21063af569fbc60c749c5cb` |
| Nazwa wydania | iBX Task Manager v0.6.1 Preview |
| Tag | v0.6.1 |
| GitHub | Pre-release |

Operator zgłosił fizyczny odbiór funkcjonalny na Windows ME. Agregatu 21/21
nie zamienia się w dodatkowy, niewskazany szczegółowy protokół każdego testu.
Nie deklaruje się niezależnego przeliczenia SHA256 EXE na ME na podstawie
samego raportu. Przygotowany plik sprawdzono lokalnie względem powyższej sumy.
Prywatne raporty testowe nie są częścią publicznych artefaktów.

**Zaakceptowanego EXE nie zmieniono ani nie kompilowano ponownie.** Publiczne
źródła są wydzieleniem ścieżki Release ze zweryfikowanych wejść budowy.
21 jednostek C porównano po preprocesorze bez generowania kodu; tokeny są
identyczne. Nowej budowy z publicznego SOURCE.zip nie wykonywano na polecenie
operatora. Wcześniejszy host/ABI/PE i czysta budowa prywatnych źródeł dotyczą
tej samej zaakceptowanej wersji; nie przedstawia się ich jako nowego testu ZIP.

## Uzupełnienie dokumentacji po testach (Stage 9.2)

W porównawczych próbach na fizycznym Windows ME / Intel i440BX nie wykazano jednoznacznego spadku wydajności; nie wyznaczono liczbowego narzutu CPU. Krótki test uruchamiania i zamykania wykazał zmianę globalnego zajęcia RAM rzędu 0,5 MiB. Nie jest to pomiar prywatnej pamięci procesu ani gwarancja dla innych konfiguracji.
W krótkiej sesji nie zaobserwowano narastania zajęcia RAM podczas pracy iBX;
nie wyklucza to wycieków w innych warunkach lub przy dłuższej pracy. Globalny
RAM zależy także od systemu, cache i narzędzia pomiarowego. Dalsza walidacja
stabilności, trendów uchwytów i USER/GDI pozostaje otwarta. Nie deklaruje się
pełnej zgodności Win98/98 SE; Windows XP/Vista/7 pozostają niewspierane.
Aktualizacja dotyczy dokumentacji repozytorium, nie istniejących archiwów
wydania, tagu ani EXE. Surowe raporty pozostają prywatne.

English: the operator approved functional acceptance (21/21 PASS for v0.6.1).
Stage 9/9.1 are functionally closed. Comparative tests on real Windows ME / Intel i440BX hardware did not show a clear performance loss; CPU overhead was not quantified. A short start/exit test showed a change in global physical RAM usage of about 0.5 MiB. This is not a measurement of private process memory or a guarantee for other configurations.
Extended stability and resource-trend validation remain open. The accepted
executable was neither changed nor rebuilt by this documentation update.
Release source preprocessing tokens match the accepted build's Release path;
this is not a new binary rebuild. Publication is manual, as a pre-release.

[Publikacja](PUBLISHING.md), [ograniczenia](KNOWN_LIMITATIONS.md),
[licencje](THIRD_PARTY.md), [źródła runtime](RUNTIME_PROVENANCE.md).
