# Status wydania / Release status

**iBX Task Manager v0.5.0 Preview — Stage 8.1 zatwierdzony.**
Ostateczne paczki przygotowano do ręcznej publikacji przez operatora.
Nie wykonano automatycznej publikacji. Stage 9 nie rozpoczęto.

| Zatwierdzony plik / Approved file | Wartość / Value |
|---|---|
| Nazwa / Name | IBXTM.EXE |
| Rozmiar / Size | 296448 bajtów / bytes |
| SHA256 | `ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab` |
| Wydanie / Release | iBX Task Manager v0.5.0 Preview |
| Tag | v0.5.0 |
| Oznaczenie GitHub / GitHub designation | Pre-release |

Operator zatwierdził fizyczne testy Windows ME. Niezależny audyt techniczny
ChatGPT zakończył się pozytywnie. Operator potwierdził użycie wydania
odpowiadającego dostarczonemu manifestowi. Zdjęcie potwierdza treść manifestu;
**nie jest niezależnym przeliczeniem SHA256 na Windows ME**. Identyfikację
artefaktu oparto na tej decyzji i manifeście; plik przygotowywany do publikacji
sprawdzono lokalnie względem powyższej sumy. Nie deklaruje się wykonania
fizycznych testów przez agenta lub szczegółowego PASS każdej możliwej próby.

Finalizacja po zatwierdzeniu zmieniła wyłącznie dokumentację i manifesty.
**Zaakceptowanego EXE nie zmieniono i nie kompilowano aplikacji ponownie.**
Kod, zasoby i narzędzia budowy odpowiadają uprzednio zweryfikowanemu zestawowi.
Wcześniejszy dowód czystej budowy i wyniki hosta/statyczne są zachowane jako
historia; nowe kontrole końcowe obejmują sumy, zawartość ZIP i dokumentację.

The operator approved physical Windows ME tests and reported a positive
independent ChatGPT technical audit. The operator confirms using the release
corresponding to the supplied manifest. The photograph confirms the manifest
text, **not an independent SHA256 calculation on Windows ME**. The publication
copy was checked locally against the approved hash. The agent did not perform
the physical tests. Finalization changed documentation/manifests only, without
changing or rebuilding the accepted executable.

Zakres pozostaje Preview: brak pełnej fizycznej walidacji Win98/98 SE,
oficjalnego wsparcia Windows 7 i ilościowego potwierdzenia narzutu CPU/RAM.
Wzmianki o funkcjach Developer w oknie „Obsługa i ograniczenia” pozostają
decyzją operatora do korekty w Stage 9. Funkcje te są niedostępne w Release.
Ten odbiór nie oznacza zatwierdzenia przyszłego innego binarium lub platformy.

Preview limitations remain: no exhaustive Windows 98/98 SE validation,
official Windows 7 support or measured CPU/RAM overhead claim. Existing Help
references to Developer features are retained until Stage 9 by operator decision;
these features are unavailable in Release. Acceptance does not cover a different
future executable or another platform.

Publikacja ręczna: [PUBLISHING.md](PUBLISHING.md). Licencje i pochodzenie:
[THIRD_PARTY.md](THIRD_PARTY.md), [RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md).
