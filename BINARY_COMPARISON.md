# Porównanie trzech EXE / Three executable versions

| Wersja / Version | Bajty / Bytes | SHA256 |
|---|---:|---|
| Zatwierdzona baza / approved base | 274432 | `cebc547260dc3f7832e6c9a5accbaf63bb055ea3382c0fec7235a346944da30e` |
| Poprzedni publiczny rebuild / previous public build | 271360 | `53fcf321a66e68f80b0f9b64951b10b9ddd26a557cb4f746493d0cf39c216b1e` |
| Zatwierdzony Preview / approved Preview | 296448 | `ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab` |

Artefakt 296448 B został zatwierdzony przez operatora po testach Windows ME
i pozytywnym niezależnym audycie technicznym. Operator potwierdził wydanie
zgodne z manifestem; zdjęcie potwierdza manifest, nie obliczenie SHA256 na ME.
Obie poprzednie wersje i paczki zachowano. Wersja pozostaje 0.5.0 Preview.
Ostateczne paczki aktualizują tylko dokumenty i sumy, bez ponownej kompilacji.

## Różnice sekcji PE / PE sections

| Sekcja | Baza: raw / virtual | Poprzedni publiczny: raw / virtual | Zatwierdzony Preview: raw / virtual |
|---|---:|---:|---:|
| AUTO | 40960 / 40868 | 40448 / 39972 | 40448 / 40172 |
| DGROUP | 221696 / 221216 | 219136 / 218968 | 219136 / 219032 |
| .idata | 3584 / 3479 | 3584 / 3479 | 3584 / 3577 |
| .reloc | 4096 / 0 | 4096 / 0 | 4096 / 0 |
| .rsrc | 3072 / 2984 | 3072 / 2984 | 28160 / 28120 |

Nowy plik: +25088 B względem poprzednich publicznych źródeł i +22016 B
względem zatwierdzonej bazy. Główna przyczyna: kompletny zasób MIT/SOWPL
z wprowadzeniem (25062 B z NUL), czytnik zasobu, pozycja menu i układ sekcji.
Usunięcie dopisku Stage/Release nie zmienia numeru wersji ani About.
Budżet 256 KiB jest nadal miękkim celem; kompletność licencji ma pierwszeństwo.

17 dawnych modułów OMF zachowuje identyczny kod, dane, symbole i relokacje
po pominięciu tylko metadanych nazw/czasu/zależności. Z dawnych modułów różni
się main (menu, obsługa i tytuł); nowy moduł to licensing. Pomiarów, procesu,
Autostartu, ustawień, odświeżania, ikon i renderera nie zmieniono.

Importy: baza i poprzedni publiczny po 130, zatwierdzony Preview 134. Dodano tylko
KERNEL32.FindResourceA, SizeofResource, LoadResource i LockResource. Bez nowych
DLL. Ikony 16/32/48 są identyczne; dodatkowy zasób RCDATA 201 zawiera pełne
teksty. Wywołanie czytnika z aktywnego polecenia sprawdzono w rzeczywistym
kodzie PE i w hostowym teście rzeczywistych funkcji C. About jest niezmienione.

Local host regression: 163239 core assertions, 47156 startup/scheduler,
52 CPU/header, plus 1467 resource/menu/popup assertions, with ASan/UBSan.
Target ABI, PE/import/instruction/icon checks and seven negative PE cases pass.
The runtime source-notice binding rejects changed runtime code or an unreviewed
linked module, while accepting timestamp-only differences.

**Stage 8.1 Windows ME tests: approved by the operator.** The positive independent
technical audit and the operator's confirmation of the manifest-identified
release are recorded in [RELEASE_STATUS.md](RELEASE_STATUS.md). The photograph
does not establish an independent SHA256 calculation on ME. Historical host
results remain separate; no new application build was performed for final packaging.

Source/license evidence: [RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md).
The approved packages are ready for manual publication by the operator.
