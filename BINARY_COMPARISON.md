# Porównanie publicznych wydań / Public release comparison

| Wydanie | Bajty | SHA256 |
|---|---:|---|
| v0.5.0 Preview | 296448 | `ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab` |
| v0.6.1 Preview | 100864 | `e2dafb06e253529d54aece84b9ab6e5f72f48316d21063af569fbc60c749c5cb` |

Różnica: 195584 B / 191 KiB / 65.98% mniej względem v0.5.0. Główna zmiana
rozmiaru to pominięcie zweryfikowanego zerowego ogona BSS, bez kompresji,
zmiany RVA lub obrazu sekcji w pamięci. To nie jest pomiar prywatnego RAM.
v0.6.1 ma ręczne TSC/GPU, ostatni wynik i naprawiony routing Tray/sprzęt;
oba wydania zachowują pełne licencje i zabezpieczenia.

v0.6.1 zatwierdzono funkcjonalnie. Zachowany EXE nie został zmieniony lub
ponownie skompilowany przy publikacji. Źródła Release porównano po
preprocesorze; nie wykonano nowej budowy SOURCE.zip. Późniejsze obserwacje
wydajności i RAM: [RELEASE_STATUS.md](RELEASE_STATUS.md). Historyczne v0.5.0
pozostaje bez zmian.

English: 191 KiB smaller on disk; not a private-RAM claim. The approved EXE
was preserved, with Release preprocessing equivalence checked and no new
application build. [Scope](RELEASE_STATUS.md).
