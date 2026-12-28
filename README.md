# iBX Task Manager v0.7.0 Preview

Natywny Task Manager dla Windows 98/SE/ME, ze szczególnym uwzględnieniem ME
i Intel i440BX. Powstał na Linux Mint. Autorzy: GrzesioMPC & ChatGPT/Codex.
GrzesioMPC Made Year 2026. [English](README_EN.md).


- Aplikacje i Procesy: poprawny wybór/PID, przełączanie, Informacje, ochrona i potwierdzenie zakończenia.
- Wykresy CPU/RAM/SYSTEM-USER-GDI/SWAP, cztery panele, źródła i N/D.
- Autostart: zwykłe Run/Run- obu uli na ME, sort czterech kolumn w obie strony,
  rzeczywista tożsamość po sortowaniu i F5, świeże odczyty/kopia/weryfikacja/rollback.
- Własne iBXTM, zgodny odczyt i jawna zmiana starej GrzesioMPC_iBXTM bez zmiany
  klucza/stanu/pełnych danych; nowe świadome dodanie HKCU Run z /autostart.
- Trzy natywne dymki i opcja Dymki zasobnika; brak dymków bez ikon/wsparcia.
- Plik — Wymuś restart... z ostrzeżeniem, domyślnie NIE i pojedynczym żądaniem API.
- Ręczne TSC/GPU, niezależne interwały okna/Tray, pauza i F5, mutex, ustawienia.
  Ręczne zatwierdzone operacje Autostartu podczas pauzy nie wznawiają jej.
- Natywne Win32 ANSI x86 / Ring 3, statyczny runtime, pełne licencje offline.

Rozpakuj BINARY.zip do oddzielnego katalogu i uruchom IBXTM.EXE. Zachowaj
README.TXT, LICENSE, NOTICE.TXT, RUNTIME.TXT i WATCOM.TXT. Bez instalatora,
nowej DLL lub wymaganej aktualizacji systemu. XP/Vista/7 niewspierane.
IBXTM.EXE: **124928 B / 122 KiB**, SHA256
`7e30ab9431bb4be798730ca5fc0757083ea8beea660b196670ba6a1624cd7ae2`. Funkcjonalne wyniki operatora i wyjątki:
[RELEASE_STATUS.md](RELEASE_STATUS.md), [TEST_WINDOWS_ME.md](TEST_WINDOWS_ME.md).

Release ma tytuł nazwa+wersja, bez prywatnej diagnostyki lub narzędzi Developer.
Publiczne źródła zawierają tylko ścieżkę Release, bez danych operatora/narzędzi
pomiarowych. [Budowa](BUILD.md), [ograniczenia](KNOWN_LIMITATIONS.md),
[historia](CHANGELOG.md), [ręczna publikacja](PUBLISHING.md).

Własny kod i materiały w granicach praw licencjodawcy: [MIT](LICENSE).
19 niemodyfikowanych modułów statycznego Open Watcom zachowuje właściwą
[Sybase Open Watcom Public License 1.0](licenses/OPENWATCOM.TXT).
Pełne teksty dostępne także offline w Pomoc — Licencje.
[Pochodzenie](RUNTIME_PROVENANCE.md), [komponenty](THIRD_PARTY.md).

Pomiary CPU/RAM dotyczą v0.6.1: brak jednoznacznego spadku wydajności,
ok. 0,5 MiB zmiany globalnego zajęcia RAM, nie prywatny RAM procesu lub v0.7.0.
Brak deklaracji zerowego narzutu, pełnej zgodności Win98/SE lub długiej stabilności.

[Zachowany wcześniejszy screenshot](https://github.com/grzesiompc-oss/iBX-Task-Manager/blob/main/Obraz%20rzeczywisty.bmp)
przedstawia wcześniejsze wydanie; nie zastępuje testu tej wersji.
