# Pochodzenie i komponenty zewnętrzne / Third-party notices

MIT (`LICENSE`) dotyczy własnego kodu i materiałów projektu w zakresie praw
GrzesioMPC. Podpis autorów aplikacji: GrzesioMPC & ChatGPT/Codex. Nie oznacza
to udzielenia MIT na cudzy kod lub systemowe biblioteki.

The MIT license covers the project's original code and materials within the
licensor's rights. Third-party components retain their own terms.

## Open Watcom

Portions Copyright (c) 1983-2002 Sybase, Inc. All Rights Reserved.
Copyright (c) 2002-2025 The Open Watcom Contributors. All Rights Reserved.
Copyright (c) 2025      The Open Watcom Contributors. All Rights Reserved.

Actual unmodified `clib3r` runtime modules retain **Sybase Open Watcom Public
License version 1.0**, reproduced unchanged in
[licenses/OPENWATCOM.TXT](licenses/OPENWATCOM.TXT), in the binary package as
WATCOM.TXT and inside the EXE via Pomoc — Licencje. They are excluded from MIT.
Full original English MIT/SOWPL texts, copyright and source availability are
readable without internet access or accompanying files. The portable package
still retains all external license documents.

Corresponding runtime source revision:
**ca0afcc5daf04a89941ec9ceaaf3eff631f88d7b**; runtime tree
**e5740d9ec56f6c8b8be662e9090bc3f8c24acd48**.
[Verified source and build-material path](RUNTIME_PROVENANCE.md) and
[all 19 actual modules](RUNTIME_MODULES.json) document the exact source files,
Git blobs, fingerprints, upstream build records and limitations of the evidence.
Obtain the complete pinned upstream tree, including headers/generators/build
files, rather than a current unverified repository front page.

Any use, reproduction, modification or distribution of the Open Watcom Covered
Code constitutes acceptance of its license. If you do not accept all its
terms and conditions, do not use that Covered Code in any manner.
Covered Code retains its original terms, copyright, warranty and liability
protection. No different warranty is offered on behalf of Sybase or contributors.
No runtime exception is assumed and no Covered Code was modified here.

Poprzednią blokadę informacji o źródłach zaadresowano pełnym zasobem,
aktywnym menu i udokumentowanym ustaleniem pochodzenia/runtime. Ocenę
sekcji 2.1, 2.2 i 4 opisuje RUNTIME_PROVENANCE.md; nie oparto jej wyłącznie
na istnieniu okna. Operator zatwierdził Stage 8.1 po pozytywnym niezależnym
audycie technicznym i testach Windows ME. Ostateczne paczki są przygotowane
do publikacji ręcznej; licencji komponentów nie zmieniono.

The source-notice issue was addressed through embedded text, an active menu
and documented runtime/source provenance, with distribution conditions
assessed separately. Stage 8.1 is approved following the positive independent
technical audit and operator Windows ME tests. Final packages are prepared
for manual publication; third-party license terms remain unchanged.

## Windows i zasoby / Windows and assets

Windows API import libraries are build inputs, not redistributed DLLs or
implementations of Windows. Microsoft/NVIDIA DLLs, drivers and SDK headers
are not included. RSRC32.DLL is an optional system component and is not bundled.
No Microsoft source or third-party application source was copied into this tree.

The CRT monitor icon (`assets/IBXTM.ICO`) is an original project asset derived
from an image generated for this project, converted to classic 16-color DIB
icons at 16/32/48 pixels with AND masks. No third-party reference image was used.
It is included under MIT to the extent of the operator's rights; no exclusive
rights to AI-generated material or third-party trademarks are asserted.

Niezależny projekt; brak powiązania lub rekomendacji Microsoft, Intel, NVIDIA
lub autorów Open Watcom. Product names remain their owners' names/trademarks.
