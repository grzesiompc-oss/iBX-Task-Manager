# Kompilacja / Building

Publiczny skrypt buduje wyłącznie Release `IBXTM.EXE`.
Nie wymaga prywatnego projektu, źródeł Developer ani dostępu do sieci podczas budowy.
GUI i napisy zasobów pozostają polskie.

## Narzędzia / Tools

- Linux x86_64, Python 3 oraz powłoka POSIX `sh`.
- Zewnętrzna instalacja Open Watcom C/C++ z `binl64/wcc386`, `wlink`, `wrc`,
  nagłówkami `h`, `h/nt` oraz bibliotekami `lib386`, `lib386/nt` (w tym `clib3r`).
- Opcjonalnie GNU binutils (`objdump`, `sha256sum`) do kontroli wyników.

Pobierz instalator odpowiedni dla hosta i narzędzia Win32 z
[oficjalnych wydań Open Watcom](https://github.com/open-watcom/open-watcom-v2/releases).
Zapoznaj się z jego licencją i zainstaluj poza drzewem źródeł.
[Dokumentacja producenta](https://open-watcom.github.io/open-watcom-v2-wikidocs/c_readme.html).
Nie kopiuj kompilatora, SDK ani bibliotek do repozytorium iBX.
Numer/wariant narzędzi wpływa na wynik: nowsza instalacja nie gwarantuje identycznego EXE.
Rzeczywiste moduły runtime muszą odpowiadać zweryfikowanej informacji o źródłach:
[RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md) i RUNTIME_MODULES.json.
Budowa sprawdza ich kod/dane/symbole/relokacje, z pominięciem tylko metadanych
ścieżek i czasu. Po linkowaniu weryfikuje zestaw 19 modułów. Inny runtime
wymaga ponownego audytu pochodzenia i informacji w EXE; sam hash biblioteki
lub bieżąca strona upstream nie zastępuje przypiętej rewizji.

Download an appropriate host installer and Win32 development components from
the official releases above. Install them separately after reviewing their license.
The current script supports the Linux x86_64 `binl64` tools; it is not a Windows
batch build script. An updated compiler does not guarantee byte-identical output.
The actual runtime modules must match the verified source notice. A changed
runtime or linked module inventory stops the build until provenance and the
embedded notice are reviewed. Matching rebuilt modules may have different
path/time metadata; the check retains their code, data, symbols and relocations.

## Polecenie / Command

W katalogu źródeł / From the source directory:

```sh
IBXTM_WATCOM=/opt/watcom sh build.sh
```

`/opt/watcom` jest przykładem miejsca instalacji. Można użyć również zmiennej
`WATCOM`. Brak wskazanej instalacji kończy pracę z komunikatem; skrypt nie
szuka prywatnych katalogów. Jedyny wariant to Release.

`/opt/watcom` is an example installation path. `WATCOM` is also accepted.
The build fails clearly if no installation is configured; there is no private
project fallback. Setting `IBXTM_VARIANT` to anything other than `Release` is rejected.

Wyniki / Outputs:

- `dist/IBXTM.EXE`: nowo zbudowany plik / rebuilt executable.
- `build/release/`: obiekty, mapa linkera, log i `build.json` z sumami źródeł/narzędzi.
- `build/release/LICDATA.BIN`: generowany zasób z pełnymi licencjami; nie jest
  osobną zależnością uruchomieniową i nie trzeba kopiować go z EXE.

Źródła są UTF-8. Skrypt tworzy kopię ANSI CP1250 dopiero w katalogu budowania.
Flagi: `-bt=nt -mf -3r -os -s -zq -zl -w4 -we`, Win32 4.0, własny punkt
wejścia, statyczne pomocnicze procedury `clib3r`, klasyczne zasoby ikony.
Target pozostaje x86 32-bit / Pentium II / Win32 ANSI / podsystem GUI 4.0.
Znaczniki czasu COFF i katalogów zasobów są zerowane po linkowaniu;
instrukcje i importy nie są wtedy zmieniane.
MIT i oryginalna SOWPL są łączone z polskim wprowadzeniem do zasobu RCDATA 201.
Zakończenia linii w widoku to CRLF, kodowanie CP1250, pełny tekst bez skracania.
Limit 30000 B i końcowy NUL są sprawdzane, aby nie przekroczyć klasycznego EDIT.
Po zmianie licencji lub runtime trzeba ponownie sprawdzić pełną treść i odbiór.

UTF-8 sources are converted to CP1250 only in the build directory. The target
and flags above retain the established Release ABI, startup, icon and safety
checks. COFF/resource directory timestamps are normalized after linking.
Manual TSC and the Windows GPU identity query are Release features. The private report generator and NVCPL implementation are absent.

## To wydanie

Publiczny build ma 21 jednostek C i zachowany mechanizm ręcznego TSC/GPU.
Po linkowaniu tools/pe_layout.py pomija zweryfikowany zerowy ogon BSS,
zachowując RVA/VirtualSize/kod/dane/zasoby i identyczny obraz sekcji. Nie jest
to kompresja lub stub. GUI i pełne licencje pozostają w EXE.

Zaakceptowany EXE jest wskazany w RELEASE_STATUS.md. Przy przygotowaniu
publikacji nie wykonywano rekompilacji lub linkowania. Publiczne źródła
porównano z wejściami zaakceptowanej budowy na poziomie tokenów preprocesora
ścieżki Release. Nie deklaruje się nowej powtarzalnej budowy z SOURCE.zip.
Inny samodzielny rebuild nie dziedziczy odbioru zaakceptowanego artefaktu.
Toolchain, symbole i prywatne raporty nie są dołączone.

The supplied binary is the accepted executable, preserved unchanged. Source
preprocessing equivalence is checked; this publication preparation did not
compile/link a new application or claim a new clean ZIP rebuild. A separate
rebuild does not inherit acceptance of the supplied file. For subsequent physical performance
and global-RAM observations and their limits, see [RELEASE_STATUS.md](RELEASE_STATUS.md).
