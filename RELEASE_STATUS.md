# Status wydania / Release status — v0.7.0 Preview

Funkcjonalny odbiór operatora zgłoszony z ograniczeniami poniżej. Stage 10F:
materiały do niezależnego audytu, bez samodzielnej końcowej akceptacji.
Nie opublikowano automatycznie. Docelowy tag v0.7.0, pre-release.

IBXTM.EXE: **124928 B / 122 KiB**.
SHA256 `7e30ab9431bb4be798730ca5fc0757083ea8beea660b196670ba6a1624cd7ae2`. Zaakceptowany plik Stage 10E zachowany bez zmian.
Publiczny EXE to jego kopia, nie wynik kontrolnej rekompilacji.

Windows ME / fizyczny Intel i440BX. Operator zgłosił Release 25/25 pozycji
formularza PASS, Developer 24/25 PASS; autostartowy dymek Developer NIE TESTOWANO.
To liczniki pozycji formularza, nie pełna walidacja wszystkich podprzypadków.
Zwykły obcy HKCU Run/Run- nie był fizycznie testowany w 10E: obecny wpis własny
jest chroniony. Nie przedstawiamy zbiorczego HKLM/HKCU jako pełnego PASS obu uli.
Własna migracja i konflikty: PASS funkcjonalny według operatora, bez kompletnych
RAW przed/po. Zdjęcie opisane przez operatora dokumentuje odmowę dla konfliktu
ścieżki/argumentów, nie zachowanie bajtów migracji; oryginalnego zdjęcia nie
dostarczono w tym zestawie plików. Prywatne raporty pozostają poza publikacją.

Odtworzono 6 kompletnych pomiarów RegMonitor, 0 błędów. Dwa zwykłe wpisy HKLM,
REG_SZ 18 B i 50 B, przeszły cykle Run/Run- w obu kierunkach z zachowaniem
typu i wszystkich bajtów. Dwa zachowane SNP zgadzają się w całości z odtworzeniem
logu. Snapshoty nie rejestrują sprawcy ani kolejności wywołań API. A jest bazą,
B nie wykazuje zmiany, C rejestruje pierwszą zmianę; dalsze trzy pomiary obejmują
przywrócenie i drugi cykl. To nie dwa osobno oznaczone komplety A/B/C.
Operator potwierdził zebranie REGMON podczas prób Release, a IBXRPT z Developer.
Potwierdził też użycie obu plików z manifestu Stage 10E; nie deklarujemy
niezależnego przeliczenia SHA256 na Windows ME.

Wymuszony restart Windows ME: PASS funkcjonalny według operatora. Nie dowodzi
działania przy zawieszonym jądrze lub powłoce. Nie wykonywano kolejnej próby.
Win98/SE nie otrzymują wniosków z ME. Długotrwała stabilność nadal niepotwierdzona.

Host obu wariantów: 4672222 zgłoszone asercje istniejącej regresji PASS,
z powtórzeniami, oraz 283772 asercje dodatkowej bramki własnego wpisu (304
przypadki na wariant). Łącznie 4955994 zgłoszone asercje. Sanitizery ASan/UBSan,
PE/importy/ABI/SDK/zasoby/licencje/ID/sort/dymki/restart w makietach PASS.
Nie jest to fizyczna walidacja Windows. Zaakceptowanego EXE nie przebudowywano.
Kontrolna budowa publicznego SOURCE.zip odbywa się osobno w izolowanym katalogu;
końcowy wynik i identyfikacja są w prywatnym raporcie Stage 10F.

Wbudowana Pomoc mówi ogólnie o historycznych próbach ME: odnoszą się do v0.6.1.
Nie dopisujemy odbioru do zaakceptowanego EXE. W prywatnym raporcie Developer
pozostał historyczny stały tekst „Stage 10E: fizycznie NIE TESTOWANO”; aktualny
status jest w tej dokumentacji. Release nie zawiera generatora tego raportu.

English: operator functional acceptance is reported with the exceptions below;
form totals do not validate every subcase. Ordinary HKCU startup and Developer
autostart balloon were not physically tested in 10E. Own-name migration/conflict
checks passed functionally without complete RAW before/after evidence. Reboot
passed functionally, not under a hung kernel/shell. Accepted Stage 10E executable
is unchanged; independent final audit remains pending and publication is manual.
