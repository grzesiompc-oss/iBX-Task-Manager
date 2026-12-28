# iBX Task Manager v0.7.0 Preview

Native Win32 ANSI x86 task and resource manager for Windows 98/SE/ME, focused
on ME and Intel i440BX. Created on Linux Mint. Authors: GrzesioMPC & ChatGPT/Codex.
Copyright (c) 2026 GrzesioMPC. [Polski](README.md). GUI text remains Polish.

## Screenshot

![iBX Task Manager](Obraz%20rzeczywisty.bmp)

*Screenshot from an earlier release.*

Applications/processes with verified selection/PID and protected confirmed
termination; CPU/RAM/system-resource/swap graphs; manual guarded TSC and Windows
GPU query; independent window/Tray intervals, pause/F5, one instance/settings.
Startup adds sorting for all four columns, identity-preserving actions/F5,
verified ordinary ME Run/Run- moves within the same HKCU or HKLM hive, and
explicit own-name migration from GrzesioMPC_iBXTM to iBXTM without changing
path, key, state, type or full data. Fresh own entries use /autostart. Three
optional native balloons need a working icon and supported shell. File menu
adds forced reboot with default No and a strong unsaved-data warning.
Pause permits explicitly confirmed manual startup changes without resuming.

Extract BINARY.zip separately; run IBXTM.EXE and retain all supplied notices.
**124928 bytes / 122 KiB**, SHA256 `7e30ab9431bb4be798730ca5fc0757083ea8beea660b196670ba6a1624cd7ae2`.
The accepted Stage 10E binary is unchanged. Release has no private diagnostics,
vendor experiment provider or private probe tools. No installer/new runtime DLL.

Reported form totals: Release 25/25 PASS, Developer 24/25 PASS with its autostart
balloon untested. These do not cover every subcase: ordinary HKCU startup was
not physically tested in 10E. Own rename/conflicts passed functionally without
complete RAW evidence. RegMonitor shows six complete snapshots, zero errors,
two reversible HKLM REG_SZ cycles with all bytes preserved; no actor/API-order
attribution. Reboot passed functionally according to the operator, not under
a hung kernel or shell. Independent final audit/publication are pending.

Windows 98/SE are not fully validated; XP/Vista/7 are unsupported. Folder,
service/Once/INI startup and foreign startup edits on 98/SE remain read-only.
No atomicity or safe-disablement guarantee. No zero-overhead/long-term stability
claim: historical v0.6.1 trials showed no clear performance loss and about
0.5 MiB global RAM change, not private process RAM or a v0.7.0 measurement.

[Limitations](KNOWN_LIMITATIONS.md), [status](RELEASE_STATUS.md),
[tests](TEST_WINDOWS_ME.md), [build](BUILD.md), [manual publication](PUBLISHING.md).
Own materials: MIT within licensor rights. Open Watcom components retain their
full original license, also embedded offline in Help — Licencje.
[Third-party notices](THIRD_PARTY.md).
