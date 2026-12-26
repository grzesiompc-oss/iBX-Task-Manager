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

Długotrwałe próby, narzut CPU/RAM, trend uchwytów i USER/GDI pozostają
**niezweryfikowane**. Cele <=1 punkt procentowy CPU i <=2 MiB prywatnej pamięci
nie są wykazanymi wynikami. Rozmiar EXE nie jest zużyciem RAM. Nie deklaruje
się pełnej zgodności Win98/98 SE; Windows 7 pozostaje niewspierany.

English: the operator approved functional acceptance (21/21 PASS for v0.6.1).
Stage 9/9.1 are functionally closed; long-duration tests and CPU/RAM overhead
remain unverified. The accepted executable was neither changed nor rebuilt.
Release source preprocessing tokens match the accepted build's Release path;
this is not a new binary rebuild. Publication is manual, as a pre-release.

[Publikacja](PUBLISHING.md), [ograniczenia](KNOWN_LIMITATIONS.md),
[licencje](THIRD_PARTY.md), [źródła runtime](RUNTIME_PROVENANCE.md).
