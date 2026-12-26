# Odbiór i dalsza walidacja

Odbiór funkcjonalny v0.6.1 jest zatwierdzony przez operatora (21/21 PASS).
Nie jest to nowy warunek publikacji zaakceptowanego artefaktu. Zobacz
[RELEASE_STATUS.md](RELEASE_STATUS.md). Surowe raporty pozostają prywatne.

Stage 9.2: wykonano próby porównawcze wydajności i krótką obserwację globalnego
RAM na fizycznym ME. Wnioski i ograniczenia: [RELEASE_STATUS.md](RELEASE_STATUS.md).
Dalsza walidacja długotrwała oraz bezpośrednie pomiary CPU/RAM procesu pozostają
otwarte. Poniższe czynności opisują rozszerzony protokół, nie warunek wydania.
Powtarzaj porównania w tych samych warunkach, z tym samym niezależnym
zweryfikowanym monitorem: system bez iBX, aktywne okno, Tray 1000/2000/5000/
10000 ms i Wstrzymaj. Co najmniej 3 min rozgrzewki, 10 min obserwacji,
3 powtórzenia z odniesieniem przed/po; zachowaj surowe dane i wahania tła.
Globalny CPUUsage nie jest obciążeniem procesu. Różnice licz w punktach
procentowych, z rozrzutem/niepewnością, bez korekcji wysokich wartości ME.
Prywatny RAM i uchwyty tylko z wiarygodnego źródła; gdy go brak: N/D.
Globalne SYSTEM/USER/GDI nie są zasobami wyłącznie iBX; obserwuj trend i tło.
File size, SizeOfImage i przestrzeń adresowa nie są prywatnym RAM.

Sprawdzenia powtarzalne: oba menu Tray i wszystkie interwały, niezależność
okna, ptaszki/ustawienia, pauza/F5, aktywny TSC przy zmianach Tray, ostatni
wynik po anulowaniu, GPU/N/D, licencje offline, zwykłe działania aplikacji,
procesy/ochrona, Autostart, Tray i wyjście. Zapisuj faktyczny EXE i zakres
identyfikacji, PASS/FAIL/NIE TESTOWANO; nie kończ krytycznych procesów.
Nie zmieniaj BIOS/sterowników/sprzętu do samej kontroli. Win98/SE oceniaj
oddzielnie, gdy dostępne; nie przenoś pełnej zgodności z ME.

English: functional acceptance is complete; comparative performance and
short global-RAM checks have been performed. Extended stability and direct
per-process overhead validation remain open. Missing reliable metrics stay N/D. This protocol
does not impose a new approval gate on the already accepted binary.
