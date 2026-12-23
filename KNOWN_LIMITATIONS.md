# Znane ograniczenia / Known limitations

- **Platformy / Platforms:** celem są Win98/98 SE/ME, testowany zakres zatwierdzono
  na fizycznym ME. Pełne pokrycie Win98/98 SE, języków, DPI i motywów pozostaje
  otwarte. Windows 7 compatibility mode is an unsupported partial observation.
- **CPU:** systemowy `KERNEL\CPUUsage` Windows 9x, bez korekty spoczynku lub
  sztucznego skalowania. Tryb ścisły pokazuje N/D. This is a Windows counter,
  not an independent physical CPU measurement. Per-process CPU/RAM are N/D.
- **SWAP:** VMM counters are validated for type, length, semantics and units.
  They describe allocation/use/defective area, not direct reads of WIN386.SWP.
  `MaxPagingFileSize` is a startup-only configuration limit in KiB; it is not
  current usage or file length. `GlobalMemoryStatus` commitment figures are
  separate. The earlier DIR 0 B / VMM 48 MiB observation remains unresolved.
  Metadata recognition currently covers the documented Polish ACP/CP852 descriptions;
  another language or unknown contract can produce N/D. Counter reads are not atomic.
- **Sprzęt / Hardware:** CPUID features do not prove OS support for executing SSE.
  Cache requires a recognized Intel CPUID(2) descriptor; unknown cache is N/D.
  PnP registry entries may be historical. Inventory is cached for the session and
  limited to 96 rows. Board model, SPD, active AGP/IRQ/DMA and RAM clocks are unavailable.
  Release v0.5.0 has no TSC measurement or manual GPU query. GPU/VRAM clocks,
  multiplier and FSB remain N/D; recorded PnP graphics names are separate.
- **Autostart / Startup:** other entries are read-only. No Run-/folder editing,
  automatic migration or permanent deletion is implemented. Only the exact own
  HKCU Run entry can be changed after confirmation, ownership checks and backup
  before removal. Win9x registry operations are not transactions. Enumeration
  compatible with one MSConfig installation does not establish reversible writes.
- **Procesy / Processes:** full DWORD PIDs, path/module identity and one retained
  process handle are required. Uncertain identities and critical processes are
  refused; there is no force override. Executable image size is not process RAM.
- **Czas / Time:** 32-bit GetTickCount wraps. Unobserved multiple wraps cannot be
  reconstructed; displayed Windows uptime is a minimum. Scheduling is not a
  millisecond timing guarantee. N/D and old cached data are distinct from zero.
- **Koszt / Cost:** no quantitative <=1% CPU or <=2 MiB extra RAM result exists.
  Long USER/GDI/handle and stability testing remains incomplete. EXE exceeds the
  soft 256 KiB target. File size and SizeOfImage do not establish RAM overhead.
- **Zakres / Scope:** no Ethernet/disk transfer monitor, clock/voltage controls,
  driver installation or Ctrl+Alt+Del integration. Future plans are not v0.5.0 features.
- **Odbiór / Acceptance:** Stage 8.1 physical Windows ME tests and the release
  identified by the supplied manifest are approved by the operator. This is
  not an independent SHA256 recalculation on ME: the photograph confirms the
  manifest text. Host tests remain distinct from operator physical tests.
  See RELEASE_STATUS.md for the accepted artifact and scope.
- **Pomoc / Help:** references to private Developer features remain in
  “Obsługa i ograniczenia” by operator decision, pending correction in Stage 9.
  These functions are unavailable in Release v0.5.0.
- **Licencje / Licenses:** full original license texts and pinned source details
  are embedded in the EXE. Source provenance and distribution conditions have
  separate documented evidence; a working dialog is not automatic legal clearance.
  Changing the runtime requires reviewing those details before distribution.
