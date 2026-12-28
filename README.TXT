iBX Task Manager v0.7.0 Preview

 Task Manager dla Windows 98/SE/ME, ze szczególnym uwzglêdnieniem ME
i Intel i440BX. Powsta³ na Linux Mint. Autorzy: GrzesioMPC & ChatGPT/Codex.
GrzesioMPC Made Year 2026. [English](README_EN.md).


- Aplikacje i Procesy: poprawny wybór/PID, prze³¹czanie, Informacje, ochrona i potwierdzenie zakoñczenia.
- Wykresy CPU/RAM/SYSTEM-USER-GDI/SWAP, cztery panele, Ÿród³a i N/D.
- Autostart: zwyk³e Run/Run- obu uli na ME, sort czterech kolumn w obie strony,
  rzeczywista to¿samoœæ po sortowaniu i F5, œwie¿e odczyty/kopia/weryfikacja/rollback.
- W³asne iBXTM, zgodny odczyt i jawna zmiana starej GrzesioMPC_iBXTM bez zmiany
  klucza/stanu/pe³nych danych; nowe œwiadome dodanie HKCU Run z /autostart.
- Trzy natywne dymki i opcja Dymki zasobnika; brak dymków bez ikon/wsparcia.
- Plik — Wymuœ restart... z ostrze¿eniem, domyœlnie NIE i pojedynczym ¿¹daniem API.
- Rêczne TSC/GPU, niezale¿ne interwa³y okna/Tray, pauza i F5, mutex, ustawienia.
  Rêczne zatwierdzone operacje Autostartu podczas pauzy nie wznawiaj¹ jej.
- Natywne Win32 ANSI x86 / Ring 3, statyczny runtime, pe³ne licencje offline.

Rozpakuj BINARY.zip do oddzielnego katalogu i uruchom IBXTM.EXE. Zachowaj
README.TXT, LICENSE, NOTICE.TXT, RUNTIME.TXT i WATCOM.TXT. Bez instalatora,
nowej DLL lub wymaganej aktualizacji systemu. XP/Vista/7 niewspierane.
IBXTM.EXE: **124928 B / 122 KiB**, SHA256
`7e30ab9431bb4be798730ca5fc0757083ea8beea660b196670ba6a1624cd7ae2`. Funkcjonalne wyniki operatora i wyj¹tki:
[RELEASE_STATUS.md](RELEASE_STATUS.md), [TEST_WINDOWS_ME.md](TEST_WINDOWS_ME.md).

Release ma tytu³ nazwa+wersja, bez prywatnej diagnostyki lub narzêdzi Developer.
Publiczne Ÿród³a zawieraj¹ tylko œcie¿kê Release, bez danych operatora/narzêdzi
pomiarowych. [Budowa](BUILD.md), [ograniczenia](KNOWN_LIMITATIONS.md),
[historia](CHANGELOG.md), [rêczna publikacja](PUBLISHING.md).

W³asny kod i materia³y w granicach praw licencjodawcy: [MIT](LICENSE).
19 niemodyfikowanych modu³ów statycznego Open Watcom zachowuje w³aœciw¹
[Sybase Open Watcom Public License 1.0](licenses/OPENWATCOM.TXT).
Pe³ne teksty dostêpne tak¿e offline w Pomoc — Licencje.
[Pochodzenie](RUNTIME_PROVENANCE.md), [komponenty](THIRD_PARTY.md).

Pomiary CPU/RAM dotycz¹ v0.6.1: brak jednoznacznego spadku wydajnoœci,
ok. 0,5 MiB zmiany globalnego zajêcia RAM, nie prywatny RAM procesu lub v0.7.0.
Brak deklaracji zerowego narzutu, pe³nej zgodnoœci Win98/SE lub d³ugiej stabilnoœci.

