# iBX Task Manager v0.6.1 Preview

Native C / Open Watcom / 32-bit Win32 ANSI, targeting Windows 98/98 SE/ME
and a Pentium II class CPU. Focus: Windows ME and Intel i440BX. Polish UI.
Authors: **GrzesioMPC & ChatGPT/Codex**. GrzesioMPC Made Year 2026.
[Polski](README.md).

Release provides application/process lists and protected actions, Ctrl+N,
CPU/RAM/system-resource/SWAP panels, history, CPUID/cache/PnP inventory,
read-only startup inventory with explicit own-entry management, three tray
icons, settings, independent refresh rates, pause/F5 and embedded licenses.
Manual CPU/TSC measurement and GPU model/vendor queries are available.
The hotfix separates hardware commands from all four tray refresh commands.

Extract BINARY.zip and run IBXTM.EXE. Keep the supplied notices/licenses.
Accepted file: **100864 bytes**, SHA256 `e2dafb06e253529d54aece84b9ab6e5f72f48316d21063af569fbc60c749c5cb`.
The operator approved functional acceptance, 21/21 PASS. See
[the precise scope](RELEASE_STATUS.md). The accepted EXE was not rebuilt.

TSC display resolution is 1 MHz, not a 1 MHz accuracy claim or a benchmark.
Cancellation/failure retains the clearly historical last successful result
for this session; restart returns N/D. GPU data comes from the active adapter
through Windows API. Unconfirmed data stays N/D; GPU/VRAM clocks, temperature
and benchmarking are unavailable. GPU functionality has not been expanded.

Comparative tests on real Windows ME / Intel i440BX hardware did not show a clear performance loss; CPU overhead was not quantified. A short start/exit test showed a change in global physical RAM usage of about 0.5 MiB. This is not a measurement of private process memory or a guarantee for other configurations.
Extended stability and resource-trend validation remain open.
Global CPU/resource counters are not per-process measurements; file/image
size is not private RAM. Full Windows 98/98 SE coverage is not established;
Windows XP/Vista/7 is unsupported. See [limitations](KNOWN_LIMITATIONS.md).

This is the public Release-only source tree, with no private reports or
private implementation. Its Release preprocessing tokens match the accepted
build inputs; no new application compilation was performed for publication.
[Build instructions](BUILD.md), [MIT](LICENSE), [third-party notices](THIRD_PARTY.md),
[runtime sources](RUNTIME_PROVENANCE.md), [changelog](CHANGELOG.md).
Manual release: tag v0.6.1, title iBX Task Manager v0.6.1 Preview, Pre-release.
See [PUBLISHING.md](PUBLISHING.md). No automatic publication was performed.
