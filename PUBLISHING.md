# Ręczna publikacja / Manual publication — v0.7.0 Preview

STOP do niezależnego audytu ChatGPT i końcowej decyzji. Nic nie jest publikowane
automatycznie; brak push, tagów lub zmian konta. Nie przyznajemy sobie akceptacji.

1. Po akceptacji zaktualizować pliki source/ jako katalog główny repozytorium
   https://github.com/grzesiompc-oss/iBX-Task-Manager, bez poziomu source/.
   Zachować ukryte .gitignore/.gitattributes. SOURCE_SHA256SUMS wymienia cały
   payload źródeł z wyjątkiem siebie. Aktualizować wskazane pliki, nie usuwać
   istniejącego Obraz rzeczywisty.bmp; to screenshot wcześniejszego wydania.
2. Operator tworzy tag v0.7.0, tytuł iBX Task Manager v0.7.0 Preview, Pre-release.
   Dołączyć dokładnie BINARY.zip, SOURCE.zip i SHA256SUMS z tego samego zestawu.
3. Opis gotowy w RELEASE_NOTES_V070_PL_EN.md poza ZIP-ami. Wymienić wyjątki
   fizycznych prób, brak pełnej walidacji 98/SE i brak pomiarów narzutu v0.7.0.
4. Zachować wcześniejsze tagi, wydania v0.5.0/v0.6.1 i ich załączniki bez zmian.
   Nigdy nie przesyłać stage10f-private, audytów, map, testów prywatnych,
   fizycznych logów, narzędzi pomiarowych lub toolchainu.

English: only after independent acceptance, update the source/ payload at the
repository root while preserving the existing screenshot. Operator attaches
the three public files to pre-release tag v0.7.0. No automatic account action.
Stage 11 Process Recovery & Responsiveness only after publication is closed;
no implementation or SendMessageTimeout in this work.
