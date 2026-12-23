# Ręczna publikacja zatwierdzonego Stage 8.1 / Manual publication

Stage 8.1 zatwierdzono po pozytywnym niezależnym audycie technicznym i testach
Windows ME operatora. [Identyfikacja artefaktu i zakres dowodu](RELEASE_STATUS.md).
Nie wykonano publikacji ani inicjalizacji repozytorium. Aplikacji nie kompilować
ponownie do tego wydania; użyć zaakceptowanego EXE z gotowej paczki.

## Repozytorium — dokładny zakres

Z lokalnego katalogu **iBX Task Manager v0.5.0 Preview/source/** przenieś
**całą zawartość jako katalog główny repozytorium**, łącznie z plikami
`.gitattributes` i `.gitignore`. Nie dodawaj dodatkowego poziomu `source/`.
Komplet obejmuje src/, assets/, tools/, licenses/, build.sh, dokumentację,
LICENSE oraz SOURCE_SHA256SUMS. Nie kopiuj katalogu nadrzędnego projektu,
release/, audit/, evidence/, historii releases, toolchainu ani prywatnego Developer.
Pełna lista plików repozytorium jest w SOURCE_SHA256SUMS (bez jego własnej sumy).

Upload the entire contents of the local source/ directory as the repository
root, including .gitattributes and .gitignore. Do not upload the parent project
or put the files under an extra source/ level. The source manifest lists all
payload files; it excludes its own checksum.

## GitHub Releases — dokładnie trzy załączniki

Z katalogu **iBX Task Manager v0.5.0 Preview/** dodaj:

1. **IBXTM_V050_PREVIEW_BINARY.zip** — zatwierdzony Release i wymagane dokumenty.
2. **IBXTM_V050_PREVIEW_SOURCE.zip** — dokładna publiczna kopia źródeł.
3. **SHA256SUMS** — sumy SHA256 obu powyższych archiwów.

The three release assets are the binary ZIP, source ZIP and SHA256SUMS above.
PUBLIC_SHA256SUMS is a complete local staging manifest; it is not a fourth
required release asset. Unpacked release/ is a local mirror of the binary ZIP.

## Ustawienia i kolejność

1. Ręcznie utwórz repozytorium i umieść wyłącznie wskazane źródła. Zachowaj
   istniejące LICENSE i informacje Open Watcom; nie generuj zamienników.
2. Na commicie zawierającym te pliki utwórz tag **v0.5.0**. Przygotuj wydanie
   o dokładnej nazwie **iBX Task Manager v0.5.0 Preview** i oznacz **Pre-release**.
3. Dołącz trzy wymienione pliki, sprawdź ich sumy i opis. Opisz zatwierdzony
   zakres ME oraz ograniczenia Preview, bez deklaracji pełnego Win98/SE,
   wsparcia Win7 lub niezmierzonego narzutu CPU/RAM.
4. Operator publikuje przygotowane wydanie ręcznie. Skrypty projektu nie
   wykonują git push ani działań na koncie GitHub.

Create tag v0.5.0 on the commit containing these exact files, use the release
title above and mark it as a pre-release. Attach the three specified assets.
The operator performs publication manually; no push or account operation is
performed by the project scripts.

[GitHub: managing releases](https://docs.github.com/en/repositories/releasing-projects-on-github/managing-releases-in-a-repository).
