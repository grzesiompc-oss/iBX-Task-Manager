# Ręczna publikacja v0.6.1 Preview

Wydanie zatwierdzono funkcjonalnie. Użyj gotowego zaakceptowanego EXE;
nie kompiluj go ponownie na potrzeby tej publikacji. Niczego nie opublikowano automatycznie.

1. **Repozytorium:** całą zawartość katalogu
   `iBX Task Manager v0.6.1 Preview/source/` umieść jako katalog główny
   repozytorium, z `.gitattributes` i `.gitignore`, bez dodatkowego poziomu source/.
   SOURCE_SHA256SUMS wymienia komplet (bez własnej sumy).
2. **GitHub Releases:** z `iBX Task Manager v0.6.1 Preview/` dołącz dokładnie
   **BINARY.zip**, **SOURCE.zip** i **SHA256SUMS**. To trzy załączniki.
3. Tag **v0.6.1**, nazwa **iBX Task Manager v0.6.1 Preview**, **Pre-release**.
   Repozytorium: https://github.com/grzesiompc-oss/iBX-Task-Manager
4. Zachowaj istniejący tag/Release/archiwa v0.5.0. Opisz zatwierdzony odbiór
   funkcjonalny oraz zakres obserwacji i ograniczeń z [RELEASE_STATUS.md](RELEASE_STATUS.md).
   Aktualizacja dokumentacji Stage 9.2 nie zastępuje istniejących archiwów.

Nie kopiuj prywatnego projektu, raportów, audytów, Developer, map/surowych EXE,
toolchainu lub historii releases. PUBLIC_SHA256SUMS jest pełnym lokalnym
manifestem zestawu; nie jest czwartym wymaganym załącznikiem. release/ jest
rozpakowanym odpowiednikiem BINARY.zip. Operator publikuje ręcznie.

English: upload the entire source/ contents as repository root, preserving
hidden files. Attach BINARY.zip, SOURCE.zip and SHA256SUMS to tag v0.6.1,
title iBX Task Manager v0.6.1 Preview, marked pre-release. Preserve v0.5.0.
No account action, git push or automatic publication is performed here.
