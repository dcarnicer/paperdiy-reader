# PaperDIY Documentation

**Languages:** [Español](README.md) · **English** · [简体中文](README.zh-CN.md) · [日本語](README.ja.md)

Index of the port's own documentation (the original CrossPoint documentation
remains in `docs/` and `docs/upstream/`).

> The main README, the user guide and the hardware and port notes are translated
> into English, Simplified Chinese and Japanese. The rest of the detailed
> documentation is currently in Spanish.

1. [Research and current state](00-research.md)
2. [Hardware and pins](01-hardware.en.md) — [Español](01-hardware.md) · [简体中文](01-hardware.zh-CN.md) · [日本語](01-hardware.ja.md)
3. [POC and ecosystem analysis](02-current-state.md)
4. [Feature matrix](03-feature-matrix.md)
5. [Architecture](04-architecture.md)
6. [Roadmap](05-roadmap.md)
7. [Port notes and validation](06-porting.en.md) — [Español](06-porting.md) · [简体中文](06-porting.zh-CN.md) · [日本語](06-porting.ja.md)
8. [User guide](07-user-guide.en.md) — [Español](07-user-guide.md) · [简体中文](07-user-guide.zh-CN.md) · [日本語](07-user-guide.ja.md)
9. [Sources](08-sources.md)
10. [Prior art: issue #4005 and PaperDIY PRs](09-prior-art.md)
11. [Maintaining the fork and updating upstream](10-fork-maintenance.md)
12. [Draft comment for issue #4005](11-upstream-note.md)
13. [USB testing](12-serial-testing.md) (Spanish)
14. [M5Launcher](13-m5launcher.en.md) — [Español](13-m5launcher.md)
15. [Deterministic hardware regression](14-device-regression.md) (Spanish)
16. [Waveshare ESP32-S3-ePaper-3.97 (experimental)](15-waveshare-397.md) (Spanish)
17. [Size and performance review (2.1.0-7)](16-revision-tamano-rendimiento.md) (Spanish)

## One-line status

The port **builds, boots and has been validated on a real PaperDIY** (screen,
buttons, SD, battery, Wi-Fi, EPUB reading, OPDS and Calibre wireless).
Auto-sleep and the cover sleep screen were also validated. Long reading ran
250+ page turns without errors or leaks (2026-11-06). KOReader Sync was
validated against a local KOSync server (2026-11-06). Still pending: pairing a
BLE remote, sleep current and a physical visual review of ghosting. Full
`make smoke` (25 steps) passed on the `2.1.0-9` release tree (sync
`ebccd997`, 2026-12-16) on the PaperDIY (run `20261216-151313`); the ws397 was
not re-smoked and its last run is the `2.1.0-8` one. Start with
`06-porting.en.md`.
