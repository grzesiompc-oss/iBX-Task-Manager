# Rozmiar pliku / File size comparison

| Wydanie | Bajty | KiB |
|---|---:|---:|
| v0.5.0 Preview | 296448 | 289.5 |
| v0.6.1 Preview | 100864 | 98.5 |
| v0.7.0 Preview | 124928 | 122 |

v0.7.0 jest większy od v0.6.1 o 24064 B / 23.5 KiB, z nowymi funkcjami
Autostartu, dymkami i restartem. Pominięcie zerowej końcówki BSS zachowuje
zweryfikowany obraz sekcji bez pakera. BSS Release 202980 B; nie mierzy
prywatnego RAM procesu. Zaakceptowany EXE pozostaje identyczny ze Stage 10E.

English: disk size and BSS are not process-RAM measurements. New functions
increase file size; prior artifacts remain unchanged.
