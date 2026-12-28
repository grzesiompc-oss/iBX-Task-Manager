# Open Watcom runtime: źródła, wersja i warunki / Source provenance

Stan analizy: 23.12.2026. Dotyczy rzeczywiście linkowanych 19 modułów
`lib386/nt/clib3r.lib`, a nie jedynie licencji kompilatora.

## Identyfikacja / Identification

- Open Watcom 2.0 beta, zachowany snapshot z 19.12.2026. Lokalne wcc386,
  wlink, wrc i clib3r są bajtowo identyczne z zachowanym `ow-snapshot.tar.xz`.
- Zidentyfikowana rewizja:
  **ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b**.
- Drzewo źródeł runtime `bld/clib`:
  **e5740d9ec56f6c8b8be662e9090bc3f8c24acd48**.
- [CI Build #2209](https://github.com/open-watcom/open-watcom-v2/actions/runs/50521932258)
  wiąże tę rewizję z budową z 19.12.2026. Linux GCC budował 18:22:52–18:53:39 UTC;
  biblioteka ma czas 18:26:41, a wcc386 18:37:40 w bannerze / 18:37:45 w tar.
  Rekordy czasu rzeczywiście użytych modułów OMF mieszczą się w tym przebiegu.
- Zweryfikowano, że to samo drzewo runtime występuje również w sześciu
  sąsiednich rewizjach obejmujących wszystkie sprawdzone budowy z tego dnia.
  Nie wybrano zmiennego odwołania `master`, `Current-build` lub `Last-CI-build`
  jako identyfikatora źródeł wydania.

Źródła wszystkich 19 modułów pobrano z przypiętej rewizji, odczytano ich
oryginalne warunki i sprawdzono identyfikatory Git blob oraz SHA256.
[RUNTIME_MODULES.json](RUNTIME_MODULES.json) zapisuje pełne przyporządkowanie:
nazwa modułu z linkera, rzeczywista ścieżka źródła, Git blob, SHA256 źródła
i porównywalny odcisk rekordów OMF.

The recorded source is the concrete runtime tree above. Identification uses
the preserved binary snapshot, actual module metadata, upstream build records,
source inventory and unchanged runtime trees across the relevant revisions.
It is not a signed upstream attestation or a claim that the entire compiler
was independently rebuilt byte for byte. Historical CI artifact downloads/logs
were unavailable; the source files and workflow metadata were retrieved.

## Jak uzyskać komplet źródeł / Obtaining corresponding sources

[Pełne drzewo tej rewizji](https://github.com/open-watcom/open-watcom-v2/tree/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b)
jest dostępne na oryginalnych warunkach Open Watcom. Można pobrać
[archiwum przypiętej rewizji](https://github.com/open-watcom/open-watcom-v2/archive/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b.tar.gz)
albo użyć poniższych poleceń poza katalogiem iBX:

```sh
git clone https://github.com/open-watcom/open-watcom-v2.git
cd open-watcom-v2
git checkout --detach ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b
```

Nie wystarczy pobrać samych plików `.c` lub `.asm`. Całe drzewo dostarcza
również nagłówki, pliki `.inc`, generatory, makefiles i materiały budowy.
Runtime znajduje się w `bld/clib` (memory, string, cgsupp, startup), wspólne
materiały w `bld`, `build`, `ci` i głównym katalogu. Recepty przypiętej rewizji:

- [ci/buildx.sh](https://github.com/open-watcom/open-watcom-v2/blob/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b/ci/buildx.sh)
- [bootstrap](https://github.com/open-watcom/open-watcom-v2/blob/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b/.github/actions/boot/action.yml)
- [budowa](https://github.com/open-watcom/open-watcom-v2/blob/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b/.github/actions/build/action.yml)
- [składanie clib3r](https://github.com/open-watcom/open-watcom-v2/blob/ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b/bld/clib/library/winnt.386/libs.mif)

CI używa hostowego GCC, etapu bootstrap i następnie budowy, ze zmiennymi
OWROOT/OWTOOLS/OWBUILD_STAGE oraz `ci/buildx.sh gcc`. Zależności i pełne
wywołania są w wskazanych receptach. Nie wykonywano niezależnej budowy całego
Open Watcom. [Dokumentacja budowy upstream](https://github.com/open-watcom/open-watcom-v2/wiki/Build)
jest dodatkowym objaśnieniem; przypięte recepty pozostają punktem odniesienia.

Download the whole pinned tree, not just individual runtime files. It contains
the relevant sources and build materials; runtime source is under `bld/clib`.
The original source license remains applicable. The complete compiler/SDK is
not redistributed with iBX, and no Open Watcom source has been modified here.

## Powiązanie informacji w EXE z kompilacją / Build binding

Publiczny skrypt porównuje rekordy faktycznej biblioteki ze wszystkimi 19
pozycjami RUNTIME_MODULES.json przed budową, a po linkowaniu sprawdza dokładny
zestaw użytych modułów. Pomija wyłącznie nazwy plików, zależności źródłowe
i znaczniki czasu OMF; zachowuje kod, dane, symbole, relokacje i opcje kompilatora.
Zmiana kodu runtime lub zestawu linkowanych składników zatrzymuje budowę,
zamiast pozostawić nieaktualne informacje o źródłach w nowym EXE.

The check permits matching runtime modules rebuilt with different path/time
metadata. It does not silently accept a changed runtime. If the check fails,
review the actual source revision, copyright, license and embedded notice
before changing the reference. The check itself is not a legal clearance.

## Warunki dystrybucji / Distribution conditions

Pełna [SOWPL 1.0](licenses/OPENWATCOM.TXT) pozostaje niezmieniona w źródłach,
w paczce jako WATCOM.TXT i wewnątrz EXE. W menu Pomoc — Licencje dostępne
są pełne oryginalne teksty MIT/SOWPL, copyright, akceptacja przez używanie,
informacja o dostępności źródeł i konkretna rewizja/ścieżka ich pozyskania.
Tekst jest osadzony jako zasób, wczytywany na żądanie bez internetu.

- 2.1(a/b): zachowane oryginalne informacje i pełna licencja; oryginalne
  copyright sprawdzono w rzeczywistych źródłach modułów.
- 2.1(c): informacja, że użycie Covered Code oznacza akceptację, oraz zakaz
  użycia przy braku akceptacji. Nie dodano click-wrap; informacja jest w EXE
  i dokumentacji.
- 2.2(a/b/c): nie modyfikowano Covered Code ani nie deklaruje się MIT na nim;
  odpowiadające źródła upstream i materiały budowy są wskazane konkretnie.
  Nie ma własnych zmian runtime wymagających oddzielnego udostępnienia.
- 2.2(d): widoczna informacja o źródłach w wykonywalnej ścieżce menu oraz
  dokumentacji; nie jest to wyłącznie nieużywany tekst w źródłach.
- 2.2(e) / 4: własna część iBX jest MIT; Covered Code zachowuje SOWPL i jej
  ochronę Sybase/współtwórców. Nie oferuje się odmiennych gwarancji w ich imieniu.

Oryginalny copyright: Portions Copyright (c) 1983-2002 Sybase, Inc. All Rights
Reserved.; Copyright (c) 2002-2025 The Open Watcom Contributors. All Rights
Reserved.; oraz osobny oryginalny zapis Copyright (c) 2025 The Open Watcom
Contributors. All Rights Reserved. Daty pochodzą ze źródeł runtime, nie z
bannera kompilatora. Wymagane zastrzeżenia są w pełnej SOWPL w EXE i paczce.

## Stage 9 / v0.6.0 — historyczna aktualizacja 25.12.2026

Oba warianty zachowują dokładnie te same 19 modułów i referencje OMF.
Kontrola przed/po linkowaniu przeszła; nie zmieniano Covered Code lub licencji.
Przeniesiono zasób/menu pełnych licencji ze Stage 8.1. Pominięcie zer BSS
dotyczy układu pliku PE i nie zmienia runtime lub obrazu sekcji.
Wcześniejszy pozytywny audyt i zatwierdzenie dotyczyły v0.5.0; Stage 9
pozostaje otwarty do własnego audytu, testów fizycznych i decyzji operatora.
Aktualny stan: docs/KONTYNUACJA_PL.md. Powyższe historyczne ustalenia
pochodzenia i ograniczenia dowodu pozostają bez zmian.

## Stage 9.1 / v0.6.1

Hotfix zmienia ID poleceń, komunikaty i status prób; runtime, jego 19 modułów
i oryginalne licencje pozostają identyczne. Kontrola OMF i listy linkera
przeszła dla obu wariantów. v0.6.0 testowano fizycznie na ME (raport
25.12.2026 19:57:44). Operator zatwierdził później odbiór funkcjonalny
v0.6.1 Developer/Release — 21/21 PASS, polecenie Stage 9.1.git z 26.12.2026.
Stage 9/9.1 zamknięte funkcjonalnie. Długie próby i CPU/RAM niezweryfikowane.
Zaakceptowane EXE zachowano bez zmian i rekompilacji. Publicznego v0.5.0
nie zmieniono. Nowe publiczne źródła/ZIP-y Release przygotowano do ręcznej
publikacji, bez nowej budowy ZIP-a. Stage 10 nierozpoczęty.


## v0.7.0 Preview

The same 19 unmodified runtime modules and original license/source notices are retained. Earlier acceptance statements above are historical; current limits are in RELEASE_STATUS.md.
