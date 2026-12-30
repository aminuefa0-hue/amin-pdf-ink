# amin-pdf-ink

A Windows 7 32-bit (x86) fork of [SumatraPDF](https://github.com/sumatrapdfreader/sumatrapdf) (GPLv3),
customized as a PDF Annotator-inspired PDF reader/annotator for a Windows 7 SP1 x86 PC.

## Status — Stage 1 (baseline)

Untouched upstream source plus a single-purpose cloud build:

- Workflow: `.github/workflows/build-win7-x86.yml` (push to `main`, or manual `workflow_dispatch`)
- Config: `SumatraPDF` target, `Release|Win32` (`vs2022\SumatraPDF.sln`, toolset `v143`, `WINVER=_WIN32_WINNT=0x0601`)
- Output: `out/rel32/SumatraPDF.exe` — a single 32-bit PE32 executable — uploaded as the
  `SumatraPDF-Win7-x86` workflow artifact after `.github/scripts/verify-pe32-win7.py`
  checks its PE header (Machine `0x014c`, PE32 magic `0x10b`, OS/subsystem version <= 6.1).

## Upstream

Source synced from [sumatrapdfreader/sumatrapdf](https://github.com/sumatrapdfreader/sumatrapdf)
`master` at commit `2e2621cd0caee666ebb28f44158249409dea2a9d` (2026-12-30).

Licensed under GPLv3 — see `COPYING` — with original credits in `AUTHORS`.
