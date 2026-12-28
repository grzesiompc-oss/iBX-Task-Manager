# Fizyczny odbiór / Physical acceptance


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

English scope and exceptions: README_EN.md. Host test details: RELEASE_STATUS.md.
