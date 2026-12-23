# iBX Task Manager v0.5.0 Preview

A small native task manager and resource monitor for Windows 9x, with a focus
on Windows ME and the Intel i440BX platform. Authors: **GrzesioMPC & ChatGPT/Codex**.
Release year: 2026. [Polski](README.md). The application UI is Polish.

## Release features

- Application windows: switch, request closing and select their owning process.
- Process list, executable image information and protected termination with
  confirmation and repeated identity checks.
- New task (Ctrl+N); four CPU/RAM/system resource/SWAP panels with history.
- Minimum confirmed Windows uptime and SYSTEM/USER/GDI resource availability.
- Startup entry inventory; explicit management of the application's own HKCU Run entry.
- CPUID, CPU features, recognized cache descriptors and recorded PCI/PnP devices.
- Three tray icons, colors, separate window/tray intervals, pause/F5,
  saved preferences and startup in the tray.
- Help — Licencje: complete MIT/SOWPL texts and corresponding-source details
  embedded in the EXE, available offline even when only the EXE is moved.
  Main title: iBX Task Manager 0.5.0. The accepted About text is unchanged.

Native C, 32-bit x86 Win32 ANSI, Open Watcom, Ring 3 only. No custom driver,
installer, .NET or additional runtime installation is required.

## Running and platform status

Extract the binary package to its own directory and run **IBXTM.EXE**.
This package contains the **approved v0.5.0 Preview / Stage 8.1 release**:
296448 bytes, SHA256 `ceb2ef477c4c7380fd26fb26b376490cd34e127083de2dd96d8ea62ec9ab1fab`.
The operator approved physical Windows ME tests and reported a positive independent
ChatGPT technical audit. See [the acceptance status](RELEASE_STATUS.md).
The operator confirmed using the release corresponding to the supplied manifest.
The photograph confirms the manifest text, not an independent SHA256 calculation on ME.
Keep README.TXT, LICENSE, NOTICE.TXT and WATCOM.TXT beside the executable.
Do not copy or replace Windows libraries or drivers. Settings belong to
the current user; a second instance restores the existing window.
Moving the executable may cause an own-startup conflict. Explicitly disable
that entry using the old copy at its original path before enabling the new
copy. Other startup sources are independent and may cause duplicate launches.

Target: Windows 98 / 98 SE / ME and a Pentium II class processor or newer.
The operator approved the tested v0.5.0 functionality on physical Windows ME,
MSI MS-6163 / i440BX / Intel P6 Coppermine. This is not exhaustive validation.
Full physical validation of Windows 98/98 SE is outstanding.
Stage 8.1 and the artifact identified above are approved by the operator.
This does not extend acceptance to every configuration or full Windows 98/98 SE support.
Windows 7 compatibility mode showed partial operation; **Windows 7 is unsupported**.
CPU, SWAP and the process list failed or showed N/D in that observation.

## Limitations

N/D means unavailable or untrusted data, not zero. CPUUsage is provided by Windows;
SWAP uses VMM counters. Hardware inventory uses CPUID and recorded PnP entries.
Per-process CPU/RAM are unavailable. Other applications' startup entries are read-only.
TSC measurement and the manual GPU query belong to private Developer work;
**Release v0.5.0 does not provide them** and their implementations are absent here.
CPU overhead below 1% and additional RAM below 2 MiB have not been measured.
See [KNOWN_LIMITATIONS.md](KNOWN_LIMITATIONS.md).

## Source, build and licensing

This is a self-contained Release source tree. [BUILD.md](BUILD.md) describes
building on Linux x86_64 with an external Open Watcom installation, which is not
bundled. The package retains the accepted executable with embedded licenses
and the simplified title. Final packaging changed documentation and manifests
only; the application was not recompiled and its validated build inputs were
preserved. See [BINARY_COMPARISON.md](BINARY_COMPARISON.md).

[MIT](LICENSE) covers the original code and materials within GrzesioMPC's rights.
Licensor: Copyright (c) 2026 GrzesioMPC. Application authorship remains
GrzesioMPC & ChatGPT/Codex. Unmodified Open Watcom runtime portions retain
their own license and are excluded from MIT. See [THIRD_PARTY.md](THIRD_PARTY.md).
The operator's README.TXT is preserved byte for byte in Windows-1250 with CRLF.

[RUNTIME_PROVENANCE.md](RUNTIME_PROVENANCE.md) identifies all 19 actual runtime
modules, the pinned source revision, build materials and verification method.
The source notice and full licenses are embedded in an active menu path;
provenance and distribution conditions were assessed separately from that dialog.
**Stage 8.1 is approved; final packages are prepared for manual publication.**
Publication is performed by the operator. Tag: `v0.5.0`; release title:
**iBX Task Manager v0.5.0 Preview**, marked **Pre-release**.
See [the exact publishing list](PUBLISHING.md). Developer feature references
in the existing Help text are intentionally retained until Stage 9; they do
not enable those features in Release.
