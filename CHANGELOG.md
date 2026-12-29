# Changelog

## 1.3.4 — 2026-12-30

### macOS

- Raise the minimum supported macOS version to 15.0 (Sequoia) and enforce it
  in CMake, `Info.plist`, and the release CI Mach-O minimum-version check.
- Disable and hide Cider on macOS; legacy Cider tokens, pins, and listening
  data are no longer read. Cider remains available on Linux.
- Add a readable foreground accent (`accentText`) and choose `onAccent` by
  actual contrast across Light/Dark themes and system accents.
- Fix RemoteLibrary temporary audio buffers for AVFoundation so
  Jellyfin/Subsonic playback works on macOS.
- Find Node.js and Python installed through Homebrew or user-local bins when
  Spun is launched from Finder.

### Fixed

- Canonicalize YouTube temporary buffer paths on both sides so symlinked
  `TMPDIR` works and escaped symlink buffers are rejected.
- Run the four audio CTest targets with the native Cocoa platform on macOS
  while keeping the other UI tests offscreen.
