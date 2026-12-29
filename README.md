<h1 align="center">Spun</h1>

<p align="center">A music player for Linux and macOS with CD, vinyl, cassette and recorder views.</p>

<p align="center">
  <img src="assets/screenshots/spun-vinyl.png" alt="Spun in vinyl mode with a gold tonearm and the Cider queue alongside it" width="1000">
</p>

<p align="center">
  <a href="https://buymeacoffee.com/E_Gurl">
    <img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Support Spun on Buy Me a Coffee" width="217" height="60">
  </a>
  <br>
  <sub>Optional support for Spun's development.</sub>
</p>

<p align="center">
  <a href="#install">Install</a> ·
  <a href="#start-listening">Get started</a> ·
  <a href="#inside-the-player">Features</a> ·
  <a href="#troubleshooting-and-privacy">Help</a> ·
  <a href="#development">Development</a> ·
  <a href="#known-limitations">Known limitations</a> ·
  <a href="#license">License</a>
</p>

Play local music, browse YouTube Music anonymously, connect to Jellyfin, Navidrome or Subsonic, or, on Linux, control Apple Music through Cider. Spun puts your album artwork on a spinning CD, vinyl record, cassette or TP-7-inspired recorder, with an interface inspired by Material Design 3. Optional 3D players add physical depth and lighting that follows Noctalia's wallpaper palette.

Linux is the primary platform. The macOS port targets Apple Silicon running macOS 15 (Sequoia) or newer; an Intel build is not provided. This checkout has been built and tested on Apple Silicon with Homebrew Qt 6.12.0.

### macOS port status

Linux is the primary development platform and the one the project is built around. The macOS port shares the same C++/QML source and targets Apple Silicon with macOS 15 or newer. This checkout was built and packaged with Homebrew Qt 6.12.0.

**Works the same as Linux:**

- Local library, YouTube (anonymous), Jellyfin / Navidrome / Subsonic sources, queue and queue cleanup, library browser, QuickJump, settings and preferences.
- The standalone `.app` bundle ships all Qt frameworks, QML modules, YouTube helper/setup files and demo audio, plus an ad-hoc signature. Release builds also create a compressed `.dmg` ready to attach to GitHub Releases. No Qt / TagLib / Homebrew required on the user's machine.
- All five 3D players (CD, vinyl, cassette, recorder, TX-6 mixer), palette follow-through, scaling, motion checks, capture-and-compare self-tests that do not require a real audio device.
- Standalone file-open, drag-and-drop, file dialogs, theming, font handling.

**Added specifically for macOS:**

- Native application menu bar (Spun, File, View, Playback, Window, Help) with standard macOS key equivalents (Cmd+Q, Cmd+H, Cmd+W, Cmd+O, Cmd+L, Cmd+\\, Cmd+Shift+S, Cmd+Shift+R, Cmd+←/→, Cmd+,, Cmd+M for Minimize, Cmd+Opt+M for Spun's Mini Mode).
- Native **Now Playing** support: macOS shows the active track, artist, album, cover, duration and playback state in its media controls. System play, pause, previous, next and seek commands control the source selected in Spun.
- System accent colour from `[NSColor controlAccentColor]`, live-updated via `AppleColorPreferencesChangedNotification` with a 5 s polling fallback for ad-hoc-signed bundles where the notification is dropped.
- Jellyfin and Subsonic credentials stored in the macOS login Keychain.
- Single-instance forwarding via a `QLocalServer` named after the bundle identifier: a second launch from Finder (with or without files) routes the URLs into the running instance and exits, instead of opening another window.
- FileOpen events from Finder / Dock, captured by a `QGuiApplication` subclass and drained into `Player::addUrls` once Player is alive.
- Custom rpath rewriting in `scripts/sign-macos-bundle.sh`: Homebrew Qt's original `LC_LOAD_DYLIB` paths are rewritten to `@executable_path/../Frameworks/...` so dyld only loads the bundled frameworks, not the developer's Homebrew copy.

**Limited or missing compared to Linux (in priority order):**

- **No per-change macOS CI or test run.** The [macOS release workflow](.github/workflows/macos-release.yml) builds and packages releases from numeric tags; regular changes still need manual validation on an Apple Silicon Mac. The same code passes `ctest` on Linux.
- **No Developer ID signing or Apple notarisation by default.** The ad-hoc signature keeps the app bundle integrity-checkable but does not identify the developer to Gatekeeper. On first launch, approve Spun in System Settings → Privacy & Security → Open Anyway. See [First launch on macOS](#first-launch-on-macos).
- **No Homebrew formula or cask.** Install from the GitHub release disk image.
- **Cider (Apple Music) is disabled on macOS.** Cider playback uses Linux's D-Bus media-player interface; the Cider source, its preferences and Cider-only queue, saved-queue, bookmark and session-recovery tools are hidden until a native macOS backend exists.
- **No Intel build.** Apple Silicon only; x86_64 Macs are not supported.
- **Some headless ctest cases need a real audio output device.** Playback-position checks in `spun-youtube`, `spun-immersive-media-ui`, `spun-playback-and-ui`, and `spun-remote-library` run with the native Cocoa QPA on macOS (the offscreen platform has no macOS multimedia backend) and may still fail when QtMultimedia has no active output. All other UI tests run offscreen. The Keychain integration tests require native macOS Keychain access. `spun-desktop-media` is excluded from the macOS CTest run because it requires D-Bus.
- **`Class X is implemented in both` warnings** on developer machines that have Homebrew's `qt` formula installed alongside the running `Spun.app`. The shipped bundle itself is clean — see [Build on macOS](#build-on-macos) for the diagnostics.

**Source-available · PolyForm Noncommercial 1.0.0.** Personal and other permitted noncommercial use is free. This is not an OSI-approved open-source license. [Read the license details](#license).

## Install

### macOS

Spun ships in a compressed disk image (`.dmg`) containing a standalone ad-hoc-signed `.app` and an Applications shortcut. The app includes its Qt frameworks. The ad-hoc signature does not provide a Developer ID or notarization, so Gatekeeper requires a one-time user approval on first launch.

**Manual install:**

1. Download `Spun-x.y.z-macos-arm64.dmg` for the current version from the [latest GitHub release](https://github.com/yappologistic/Spun/releases/latest).
2. Open the disk image and drag `Spun.app` to the Applications shortcut.
3. Eject the mounted disk image.
4. Launch Spun. If Gatekeeper blocks it, use the approval steps in [First launch on macOS](#first-launch-on-macos).

There is no Homebrew formula or cask yet — install from the release disk image.

#### macOS Now Playing

While Spun is playing, macOS can show the current track and cover in the system
Now Playing controls. Use those controls or the keyboard media keys to play or
pause, skip tracks, and seek when the selected source supports seeking. Commands
follow Spun's active source, including Local, YouTube, Jellyfin and Subsonic.

#### Build on macOS

Apple Silicon only, macOS 15 (Sequoia) or newer. This section is only for working on Spun itself or building from source. End users download the prebuilt `.app` from the release page above.

Build dependencies are installed with Homebrew:

```bash
brew install qt cmake ninja pkg-config taglib
```

Then, from a fresh clone:

```bash
./scripts/build-macos.sh -DBUILD_TESTING=OFF
```

The script wires `CMAKE_PREFIX_PATH` to Homebrew's Qt, configures a Release build, and produces `build/Spun.app` plus `build/dist/Spun-<bundle-version>-macos-arm64.dmg`. Release configuration fails if Qt's `macdeployqt`, Xcode Command Line Tools (`codesign`, `install_name_tool`, `otool`), or the built-in `hdiutil` / `ditto` packaging tools are missing. The `.app` is ad-hoc signed without an Apple Developer account. YouTube support files and demo audio are embedded in the app; the optional helper runtime is installed under the user's application-support directory.

For release builds, set the numeric version explicitly so the bundle metadata matches the release tag and archive:

```bash
./scripts/build-macos.sh -DBUILD_TESTING=OFF -DSPUN_RELEASE_VERSION=1.3.4
```

Pushing a numeric `X.Y.Z` tag (for example `1.3.4`) runs the
`macOS Release` GitHub Actions workflow. It builds the Apple Silicon disk
image and creates the matching GitHub Release with notes from the matching
`## X.Y.Z` section of [`CHANGELOG.md`](CHANGELOG.md), or replaces the DMG asset
if that release already exists. If that section is missing, the workflow falls
back to GitHub's generated notes.

Without this option, development builds use the nearest numeric tag as the short version and append the commit distance to `CFBundleVersion`.

Developer ID signing, Hardened Runtime and notarization are optional. To enable them later, configure with `-DSPUN_MACOS_CODESIGN_IDENTITY="Developer ID Application: …" -DSPUN_MACOS_HARDENED_RUNTIME=ON -DSPUN_MACOS_NOTARIZE=ON`; configure a `notarytool` Keychain profile first, then set `SPUN_NOTARY_KEYCHAIN_PROFILE` when running the build. These options are off by default and are not needed to create the ad-hoc-signed app and disk image.

For a multi-configuration generator, build the package target explicitly:

```bash
cmake --build build --config Release --target spun-dmg
```

If you also want the diagnostic companion:

```bash
cmake -S . -B build -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --target spun-diagnostics --parallel 4
```

To launch the resulting bundle directly (bypassing LaunchServices):

```bash
./build/Spun.app/Contents/MacOS/Spun
```

If your Qt is installed outside Homebrew (the official Qt installer, a CI image, etc.), point `scripts/build-macos.sh` at it so the sign script can find any missing transitive framework or dylib:

```bash
SPUN_QT_PREFIX=/path/to/Qt/6.x.y/macos ./scripts/build-macos.sh -DBUILD_TESTING=OFF
```

**`Class X is implemented in both` warnings during development.** `scripts/sign-macos-bundle.sh` rewrites every `/opt/homebrew/...` reference in the bundle (both `LC_LOAD_DYLIB` on the dependents and `LC_ID_DYLIB` on the copied frameworks) to `@executable_path/../Frameworks/...`, then walks every binary with `otool -L` and aborts the build with the full list of offenders if any Homebrew reference survives. Verify the result yourself with:

```sh
find build/Spun.app -type f -exec otool -L {} \; | grep '/opt/homebrew' || echo "Bundle is clean."
```

The shipped `.app` is therefore always clean. The duplicate-class warning can still appear on a *developer* machine that has Homebrew's `qt` formula installed, because dyld is locating the second copy via a path that is not `LC_LOAD_DYLIB`. The exact mechanism is **not yet established**. The most likely candidates are:

- A `qt.conf` file pointing at the Homebrew prefix (`Contents/Resources/qt.conf` inside the bundle);
- An inherited environment variable (`DYLD_FALLBACK_FRAMEWORK_PATH`, `QT_PLUGIN_PATH`, `QML_IMPORT_PATH`);
- The process started through the developer's Homebrew-launchd context.

Pinpoint the loader path that brings in the second copy with:

```sh
DYLD_PRINT_LIBRARIES=1 ./build/Spun.app/Contents/MacOS/Spun 2>&1 | head -40
# Look for "/opt/homebrew" or "/usr/local" in the dylibs Spun pulls in.
```

If the duplicate still appears after the build is clean, please file an issue with the `DYLD_PRINT_LIBRARIES` output attached.

#### First launch on macOS

Because the `.app` is ad-hoc-signed and not notarised, Gatekeeper does not identify its publisher and blocks the first launch. After trying to open Spun:

1. Open **System Settings → Privacy & Security**.
2. In the Security section, choose **Open Anyway** for Spun.
3. Confirm the prompt. macOS remembers this approval for later launches.

This user approval is the supported path for this distribution model. The build does not remove the download quarantine attribute or change Gatekeeper settings.

The bundle is self-contained: it does not need Homebrew Qt, TagLib or any other dependency installed on the user's machine.

### Linux

<details>
<summary><b>Build dependencies for Arch and CachyOS</b></summary>

```bash
sudo pacman -S --needed base-devel git cmake ninja python qt6-base qt6-declarative qt6-multimedia qt6-svg qt6-wayland taglib qt6-quick3d
```
</details>

<details>
<summary><b>Build dependencies for Fedora</b></summary>

```bash
sudo dnf install gcc-c++ git cmake ninja-build pkgconf-pkg-config python3 qt6-qtbase-devel qt6-qtdeclarative-devel qt6-qtmultimedia-devel qt6-qtsvg-devel qt6-qtwayland taglib-devel qt6-qtquick3d-devel
```
</details>

Spun builds from source; there is no packaged installer yet. You can do so using these commands:
```bash
git clone https://github.com/yappologistic/Spun.git
cd Spun
./scripts/build.sh -DBUILD_TESTING=OFF
./scripts/install-launcher.sh
```

Spun includes 3D when Qt Quick 3D is available. To build without it, add `-DSPUN_ENABLE_3D=OFF` to the build command.

Open **Spun** from your application menu, or run `./scripts/run.sh` from its folder. The launcher points to that folder. If you move it, run `./scripts/install-launcher.sh` again.

<details>
<summary>Ubuntu 22.04 and 24.04</summary>

The default repositories do not provide the required Qt 6.8+ and TagLib 2.0+. Install a newer Qt SDK with Quick Controls, Multimedia, SVG, and optionally Quick 3D, and build TagLib 2.x using its [upstream instructions](https://github.com/taglib/taglib/blob/master/INSTALL.md).

```bash
sudo apt install build-essential git cmake ninja-build pkg-config python3 libutfcpp-dev zlib1g-dev libgl1-mesa-dev libxkbcommon-dev libxcb-cursor0
```

`libutfcpp-dev` supplies TagLib's UTF-8 dependency. `libxcb-cursor0` is required by Qt's X11 platform plugin. Point CMake at the newer Qt installation rather than the distribution's older Qt:

```bash
./scripts/build.sh -DBUILD_TESTING=OFF -DCMAKE_PREFIX_PATH=/path/to/Qt/gcc_64
```

If TagLib was installed into a custom prefix, add its `lib/pkgconfig` directory to `PKG_CONFIG_PATH` before building. `pkg-config --modversion taglib` must report 2.0 or newer.

</details>

<details>
<summary>Building on another Linux distribution</summary>

You need a C++20 compiler, CMake 3.22+, Ninja, pkg-config, Python 3, Qt 6.8+ with Quick Controls, Multimedia, SVG and development files, and TagLib 2.0+ development files. Qt Quick 3D is optional. Package names differ between distributions. Spun is developed on CachyOS with Hyprland and Noctalia; desktop integration can vary elsewhere.

</details>

<details>
<summary>Nix and NixOS</summary>

With Nix flakes enabled, run from the cloned source folder:

```bash
NIXPKGS_ALLOW_UNFREE=1 nix run --impure .
# Build without launching:
NIXPKGS_ALLOW_UNFREE=1 nix build --impure .
# Development tools:
nix develop
```

The license is noncommercial, so Nix requires an explicit unfree-package opt-in. The flake supports x86_64 and aarch64 Linux. Wayland and X11 plugins are included; no display backend is forced.

</details>

## Start listening

**Local music:** choose **Local**, then **+** to add tracks, or drop files and folders onto Spun. **More → Add music folder** includes artist and album subfolders. Imports show progress, skip songs already in the queue and can be cancelled without adding a partial import. Directory symlinks inside the folder are not followed. Your music files are not copied or modified. **More → Play demo** plays the included original soundcheck.

**Apple Music through Cider (Linux only):** open Cider, sign in there, then choose **Cider** in Spun. Cider playback uses Linux's D-Bus media-player interface; on macOS the Cider source and its preferences are hidden until a native backend exists. Cider handles authentication and streaming and must remain running. Apple Music playback requires the appropriate access through Cider.

For search, browsing and the full queue:

1. Enable Cider's local API.
2. Open Spun's **Queue** and choose **Connect to Cider**.
3. Approve Spun in Cider. Spun remembers the connection.

For older Cider versions, choose **Use an app token** instead. Create one in Cider's **Settings → Connectivity → Manage External Application Access**, allow playback, queue, library and audio access, then paste it into Spun.

Spun connects to the local API on port 10767. Basic playback controls use Linux's media-player interface, so working playback alone does not confirm API access. Available actions depend on your Cider version and permissions.

## Inside the player

### CD, vinyl, cassette and TP-7

Choose a medium in **More → Preferences**. All four share playback controls, album details, lyrics and Mini mode.

- **CD:** a DM15 R2R-inspired aluminum player with a glass lid, live display, transport buttons, shuffle and repeat selectors, and a volume knob. Stop pauses and returns to the start; the lid latch pauses before opening. In 3D, drag the housing to rotate it and double-click to reset. Gentle rotation and the optional **500 RPM** setting affect the visual speed only.
- **Vinyl:** a record with grooves and Relaxed, 33⅓ or 45 RPM rotation. Drag the needle to seek and play. The 3D turntable has a hinged dust cover, working speed buttons and a cue lever that lifts or lowers the needle to pause or play. Drag its housing to rotate it; double-click to reset the angle. Optional effects include crackle, hiss and groove skips.
- **Cassette:** Clear, Smoke and Cream tapes in a CP13-inspired portable player, with moving reels and optional transport sounds. The top buttons play or pause, seek backward or forward ten seconds, and stop playback. Press Stop again to open the door. Drag the side knob to adjust volume. In 3D, the clear panels reveal the transport, flywheel and belt; drag the housing to rotate it and double-click to reset. Reels turn counterclockwise during forward playback and reverse while rewinding.
- **TP-7:** a metal recorder with a draggable wheel, track display and working transport, rocker and volume controls. In 3D, drag the body to rotate it horizontally or tilt it vertically; double-click to reset the angle. The lower keys are Previous, Play/Pause and Next. The rocker seeks ten seconds, and the knob controls volume. The side keys open album details, the queue and the player menu. This is a playback appearance, without microphone recording.
- **Player bodies:** **Show player body** adds a turntable, portable cassette player or CD tray with a clear lid. Album changes exchange the medium with a brief sleeve or case animation. Tracks on the same album keep it in place, and playback starts immediately.
- **3D:** enable **3D player** for modeled discs, reels, cases and tonearm parts, with metallic surfaces and lighting tinted by Noctalia's current palette. Playback controls stay in their familiar positions. Mini mode remains compact, and reverse-side details stay flat for reading.
- **Seeking:** use the disc rim, vinyl needle or optional horizontal progress bar. Their previews stay in sync. Hold **Shift** for finer adjustments and **Esc** to cancel a drag.
- **Albums as records:** enable **Play albums as records** in Vinyl preferences to give each album track a groove band. A needle drop selects the song and position. Local mode uses loaded album tracks in track-number order; Cider (on Linux) starts the album and verifies the track before seeking. Missing durations or unavailable tracks fall back to single-song seeking. The circular and horizontal bars share the album timeline, so either can select a track and position.
- **Reverse view:** press **F** for album details and tracks. In 2D, the disc and cassette also support double-clicking to flip. Press **Y** for lyrics when available. Local lyrics can come from matching `.lrc` or `.txt` files or embedded metadata. **View artwork** opens the full cover.
- **Mini mode:** a compact player with controls below the medium and an optional always-on-top setting. Hover or focus Next to preview the upcoming song when known.

### TX-6 mixer

In the TP-7 view, toggle **TX–6** beside the player. It works in 2D and 3D, with a modeled USB-C cable between the devices.

- Channel 1 carries Local, YouTube, Jellyfin or Subsonic TP-7 audio. Right-click channels 2–6 to load additional local files; all channels follow TP-7 playback and seeking.
- The knob rows adjust high, mid and low EQ. Drag a fader or click its track to set the level. Press a channel key to mute; Shift-click to solo, or press the mixer's Shift button first.
- The master knob controls player volume. FX I adds stereo delay; FX II enables compression. Hide or power off the mixer to bypass it.
- The paired 3D view expands to make controls easier to reach. Buttons press inward and spring back on release.

Mixing happens inside Spun. External USB hardware, recording, MIDI, synth mode and separate aux/cue outputs are not supported. With Cider (Linux), only master volume works because Cider plays its own audio. Additional tracks use private temporary audio caches, removed on unload or normal exit, with a 512 MiB limit per track (about 23 minutes).

### YouTube Music

Choose **YouTube** in the source bar. Search songs, albums, artists and playlists,
paste a YouTube or YouTube Music link, or use **Discover music**. Open an album or
playlist to browse its songs; its menu offers **Play all**. Song menus provide
queueing, radio, favorites, local playlists, album/artist navigation and link copying.
Radio opens a suggested queue that you can play or edit.

No Google login, account synchronization or browser cookies are used. Favorites,
playlists, listening history and queue references stay on this device, separately
from the Local queue. Playlist names and contents can be edited in the browser;
history can be cleared from its menu. All four 2D/3D players, Mini, media keys,
seeking, lyrics (when available) and the TX-6 audio route use the same native
transport. Starting a song does not change the Local or Cider (Linux) queue.

YouTube support is optional and installs itself from the app. Open the YouTube
panel and choose **Set up YouTube support**; it reports progress and says what
is missing if Python 3 (with venv/pip) or Node.js is not present. The app
contains the helper and setup files; on macOS it extracts them to the user's
application-support directory, so setup does not need a source checkout. On
macOS, Spun also looks for Node.js and Python in `~/bin`, `~/.local/bin`,
`/opt/homebrew/bin` and `/usr/local/bin`, so Homebrew and user-local installs
are found even when launched from Finder; runtimes from nvm, conda or other
custom paths may need their directory added to `PATH` or symlinked into one of
those locations. The same setup can still be run from a source checkout in a
terminal:

```sh
./scripts/setup-youtube.sh
```

A Python interpreter that already carries `ytmusicapi` and `yt-dlp` is used as
is, with no download. Otherwise the helper runtime is isolated in
`runtime/youtube` in a source checkout or the app-support directory for a
packaged macOS app; it adds no browser engine and starts no background server.
Local playback (and Cider on Linux) does not need it. The Nix package does not currently
bundle the optional Python runtime; use the environment overrides below with a
separately managed runtime.

Audio is temporarily buffered before playback, with a 64 MiB limit per song and
at most one next-song buffer. Buffers are removed when replaced or on normal exit;
they are not an offline music library. Track starts depend on the network and may
pause briefly. This unofficial integration depends on `ytmusicapi` and `yt-dlp`;
YouTube changes can require dependency updates. Account-only or otherwise
restricted songs may not play anonymously. There is no guarantee of gapless
playback or parity with the official service.

Local YouTube data is in `youtube/library.json` beside Spun's settings file.
`--config /path/to/settings.ini` also isolates that library. `SPUN_YOUTUBE_PYTHON`
and `SPUN_YOUTUBE_HELPER` can point to a separately managed runtime and helper.

### Connect to Jellyfin

Choose **Jellyfin**, then **Connect**. Enter your server URL (including its base path, if configured), username and password. Use HTTPS for remote servers. **Remember connection** stores the access token in the desktop keyring through `secret-tool`; passwords are never saved. Without a working keyring, sign in each time.

Browse and search albums, artists, songs and playlists. Item menus provide favorites, queueing and playlist editing, including reordering and removal. Playlist permissions come from the server. Library actions include recently played songs, genres, refresh and server settings. Settings let you select a music library, choose original quality or 128/192/320 kbps, and turn playback reporting off.

Jellyfin uses the same transport, queue, desktop media controls, timed lyrics and 2D/3D players as local music, including TX-6. Queues are saved separately for each server account and restore paused. Artwork and audio are fetched with authenticated requests; tokens are not embedded in shared links or saved queue entries.

Playback currently buffers one song to a temporary file before it starts, with a 512 MiB limit per song. Transcoding requires permission on your server. Collections are limited to 20,000 entries. This integration is for music; video, offline downloads and server administration are not included.

### Connect to Navidrome or Subsonic

Choose **Subsonic**, then **Connect**. Enter the server root URL (including any base path, without `/rest`), username and password. Use HTTPS for remote servers. **Remember connection** stores the password in the desktop keyring through `secret-tool`; without a working keyring, sign in each time. Requests use salted token authentication.

Albums, artists, songs, genres, search, favorites, playlists, artwork and lyrics use the same library UI and native 2D/3D players as Jellyfin, including TX-6 and desktop media controls. Each account has a separate queue that restores paused. Settings offer music-folder selection, original audio or 128/192/320 kbps transcoding, and optional now-playing/listening reports. Timed lyrics use OpenSubsonic when available, with a legacy lyrics fallback. Only playlist owners can edit; stale playlist orders must be refreshed before removing or moving tracks.

The same 512 MiB temporary audio buffer and 20,000-entry collection limits apply. This is a music integration, using Subsonic 1.16.1 and supported OpenSubsonic extensions. Server capabilities and permissions determine available transcoding and lyrics; original Subsonic servers may require Premium. Listening reports count elapsed playback, not seeks; the protocol has no pause/stop session endpoint.

### Browse through Cider (Linux only)

Cider browsing is available on Linux and hidden on macOS until a native backend exists. On Linux, use the top-left search button to browse songs, albums, playlists and artists without leaving Spun.

- Search Apple Music, browse your library or recently played tracks, and filter songs inside albums and playlists.
- Choose **Recently added** in Songs or Albums for newest-first browsing. Spun remembers your sorting choice.
- Open **For You** on the empty Search page for personalized albums, playlists and stations. Recommendations load when requested, with a manual Refresh option.
- Explore artist top songs, albums and similar artists. Filter discographies by full albums, singles and EPs, or live albums.
- Pin artists, collections and stations. **Releases** shows the latest available release from each pinned artist when you open it.
- Play stations, start song radio when available, or paste an Apple Music song, album, playlist or station link into Search.
- Use song menus to favorite, save to your library, copy a public song link or adjust song recommendations where Cider supports the action. Writing to Apple Music playlists is not currently supported.

### Queue and listening tools

Saved queues, browsing pins, bookmarks and session recovery are Cider-only features and are hidden on macOS, where Cider is unavailable. Local queue search, selection, cleanup and Quick jump still work on macOS.

- **Queue:** view artwork, search, reorder and remove tracks. The header estimates remaining listening time. Scrolling away keeps your place; **Current song** returns to playback.
- **Multiple tracks:** Ctrl-click individual tracks or Shift-click a range. Use the selection menu to queue or move them. Drag artwork sideways to reveal Queue and drop at a position among upcoming tracks.
- **Queue from here:** append a song and the rest of its album, playlist or saved queue in collection order, including tracks hidden by search. Spun loads remaining pages first; navigating away cancels loading.
- **Cleanup and Undo:** review duplicate removal or clearing upcoming songs before confirming. Removing a queued song offers a brief Undo when the queue has not changed. The current song and playback history are protected during cleanup.
- **Saved queues:** save the current and upcoming tracks as a local snapshot. Rename it, reorder or remove songs, append more tracks, and undo the last edit. Snapshots contain track references, not downloaded audio or Apple Music playlists.
- **Already queued:** a check beside browsing results marks current or upcoming songs. You can still add intentional repeats.
- **Quick jump:** press **Ctrl+K** to find queue tracks, pins, saved queues and listening bookmarks. Selecting a queue track plays it. It also works in Mini mode.
- **Bookmarks:** choose **Bookmark this moment** from the current Cider song's menu. Open it in Quick jump to resume at that position.
- **Session recovery:** optionally enable **Remember Cider session** in Preferences. After a crash or an empty queue, choose **Recover session…** from Queue or Quick jump. Recovery asks for confirmation and only restores into an empty Cider queue. Turning the preference off removes the checkpoint.

On Linux, Cider changes refresh the visible queue and relevant details. Temporary connection failures preserve browsing results and offer reconnection when needed. Batch operations stop and report partial progress when Cider cannot confirm a change; uncertain playback actions are not retried automatically.

### Preferences and desktop integration

Choose your font, interface size, background blur, animations and media appearance in **More → Preferences**. Spun follows Noctalia's colors and reduced-motion setting when available. Reduced motion also skips loading sequences and perspective tilt.

Spun's desktop media entry follows the selected Local, Cider (Linux), YouTube, Jellyfin or Subsonic source, including artwork, playback state, volume and seeking. Cider may also expose its own entry on Linux. Hyprland integration depends on the compositor's supported interfaces.

**Audio settings** contains crossfade and, on Linux where supported by Cider, Automix and listening modes. **Audio quality** in the current song's menu (Linux Cider) shows what Cider reports and labels device output separately.

### Fonts

Spun uses your system font by default. Choose any installed family in **Preferences → Font**. Fonts are not bundled or downloaded automatically.

For the intended appearance, we recommend [Google Sans Flex](https://github.com/googlefonts/googlesans-flex/releases). Install the TTF with your desktop's font installer, reopen Spun and select it in Preferences. The font has its own [SIL Open Font License](https://github.com/googlefonts/googlesans-flex/blob/main/OFL.txt).

<details>
<summary><strong>Keyboard shortcuts</strong></summary>

Immersive mode hides controls after inactivity; move the pointer or use the keyboard to reveal them. Press Y for lyrics or Escape to leave.

| Action | Shortcut |
| --- | --- |
| Play / pause | Space |
| Previous / next track | Ctrl + Left / Right |
| Seek backward / forward | Left / Right |
| Add files / folder | Ctrl + O / Ctrl + Shift + O |
| Queue | Ctrl + L |
| Browse music | Ctrl + B |
| Search the current panel | Ctrl + F |
| Quick jump | Ctrl + K |
| Select browser / upcoming queue tracks | Ctrl + A (track list focused) |
| Toggle focused browser track | Space (track list focused) |
| Select tracks / range | Ctrl-click / Shift-click |
| Mini mode | Ctrl + M |
| Immersive mode | Ctrl + I |
| Flip medium / switch lyrics | F / Y |
| Mute | M |
| Keyboard help | F1 |
| Back / dismiss | Escape |
| Quit | Ctrl + Q |

</details>

## Update or remove

**macOS:** download the latest `Spun-x.y.z-macos-arm64.dmg` from the [releases page](https://github.com/yappologistic/Spun/releases/latest), quit Spun, and replace `/Applications/Spun.app` with the copy from the mounted image.

**Linux:** open a terminal in your Spun folder:

```bash
git pull --ff-only
./scripts/build.sh -DBUILD_TESTING=OFF
```

To remove the application-menu entry on Linux:

```bash
rm "${XDG_DATA_HOME:-$HOME/.local/share}/applications/spun.desktop"
```

You can then delete the Spun source folder. Your music stays where it was. Preferences remain in `~/.config/spun/` (Linux) or `~/Library/Application Support/com.yappologistic.spun/` (macOS) unless you remove them separately. On macOS, dragging `Spun.app` to the Trash also works.

## Troubleshooting and privacy

- **Cider plays, but search or the queue fails (Linux):** check that its local API is enabled and Spun's token has the required permissions. Playback and API connections are separate.
- **Qt cannot load the `xcb` platform plugin on Ubuntu:** install `libxcb-cursor0`. If it still fails, run with `QT_DEBUG_PLUGINS=1` to identify other missing libraries.
- **3D is unavailable:** install Qt Quick 3D and rebuild. Qt's software scenegraph backend does not support the 3D view; the regular player remains available.
- **A font is missing:** install it, reopen Spun and select it again. An unavailable saved font falls back to the system font.
- **An audio file will not play:** supported formats depend on the codecs available to Qt Multimedia on your distribution.
- **Gatekeeper blocks Spun on first launch:** this is expected for the ad-hoc-signed, non-notarised build. Approve it through **System Settings → Privacy & Security → Open Anyway** as described in [First launch on macOS](#first-launch-on-macos). If macOS reports the app is damaged, verify the download and its signature instead of removing quarantine.
- **`objc[...] Class X is implemented in both` warnings on macOS:** appears when Homebrew's `qt` formula is installed and dyld is locating the second framework copy via a path that is not `LC_LOAD_DYLIB` (cause not fully understood — see [Build on macOS](#build-on-macos) for the diagnostics). The bundle's own binaries are clean — `sign-macos-bundle.sh` rewrites every `/opt/homebrew` reference and fails the build if any survive. Verify with `find build/Spun.app/Contents -type f -perm +111 -exec otool -L {} \; | grep '/opt/homebrew'` (no output = clean); if the bundle is clean but the warning still appears, file an issue with the output of `DYLD_PRINT_LIBRARIES=1 ./build/Spun.app/Contents/MacOS/Spun`.

Spun does not ask for your Apple Music password. On Linux, the Cider token is stored with owner-only file permissions in `~/.config/spun/cider-connection.json`. Cider is disabled on macOS, so Spun neither stores nor reads Cider credentials or Cider pins/listening data there. Preferences and local listening data stay in the platform's application configuration directory. Artwork and music metadata may be fetched during playback and browsing. Do not include tokens, private configuration, listening history or personal logs in issue reports.

## Development

<details>
<summary>Build, test and benchmark</summary>

Build the diagnostic companion and run the registered tests:

**Linux:**

```bash
./scripts/build.sh -DBUILD_TESTING=ON
ctest --test-dir build --output-on-failure
```

**macOS:**

```bash
./scripts/build-macos.sh -DBUILD_TESTING=ON
ctest --test-dir build --output-on-failure -E 'spun-desktop-media'
```

The `-E 'spun-desktop-media'` exclusion is required because that test brings up a private D-Bus session, which Linux's `mpris` integration needs and macOS does not provide. The four audio tests (`spun-youtube`, `spun-playback-and-ui`, `spun-remote-library`, `spun-immersive-media-ui`) use the native Cocoa QPA on macOS because the offscreen platform has no macOS multimedia backend; all other UI tests remain offscreen.

Tests use temporary preferences and synthetic local API fixtures. Audio checks need a working user audio session (the four audio tests use native Cocoa rather than offscreen on macOS), and API fixtures need permission to listen on loopback. Desktop-control tests use a private D-Bus session (Linux only). Diagnostics are separate from the normal player.

The registered YouTube test uses local fixtures and needs no network or provider runtime. Run `python3 tests/test_youtube.py` for helper parsing checks. After setting up the optional runtime, `./build/spun --test-youtube-live` checks anonymous browsing, playback, seeking and artwork against the live service with temporary settings. `./scripts/preview-youtube.sh` opens a separate local preview profile with Cider and desktop media registration disabled.

For focused player, artwork, lighting, geometry and media checks:

```bash
./scripts/test-3d.sh
```

The default uses offscreen CPU rendering through Mesa and requires an available X display for its OpenGL context. It does not create visible windows. It checks CD, cassette, recorder, turntable and TX-6 controls, mixer audio processing, physical rotation, seeking, rendered artwork and palette changes without exercising the full native window lifecycle.

Jellyfin protocol tests run with CTest. For real-server integration checks, install a Jellyfin server binary and FFmpeg, then run:

```bash
python3 scripts/test-jellyfin-server.py --server-binary /path/to/jellyfin \
  --test-binary build/spun-diagnostics --output /tmp/spun-jellyfin-test
```

This creates a private, disposable server with generated FLAC, MP3 and Opus music, two libraries and test accounts. It tests authentication, browsing, pagination, playlists, favorites, playback, seeking, lyrics, artwork, reporting and source isolation, then stops the server. Add `--renderer 3d` for software-rendered 3D checks, or `--renderer native` in a separate Wayland test session. Test output contains temporary credentials and must not be committed or shared. Jellyfin 10.11 and 12 are tested; other server versions and plugins may behave differently.

For Navidrome integration checks, use a Navidrome server binary with the same disposable fixture workflow:

```bash
python3 scripts/test-subsonic-server.py --server-binary /path/to/navidrome \
  --test-binary ./build/spun --output /tmp/spun-subsonic-test
```

The fixture generates 105 tracks and owner/reader accounts, tests the full music workflow, and stops the server afterward. `--renderer native` belongs in a separate Wayland test session. Protocol tests cover classic Subsonic responses, OpenSubsonic extensions, authentication, permissions, cancellation and stale playlist edits. Keep fixture output private; it contains temporary test credentials.

For the complete 3D interaction and Cider-fixture suites, run `SPUN_TEST_RENDERER=native ./scripts/test-3d.sh` in a separate Wayland or X11 test session. This includes projected seeking, tonearm gestures, lid transitions, scaling and mode combinations. Set `SPUN_TEST_SCREEN` to the dedicated output name and `SPUN_TEST_OUTPUT` to a local capture directory. Missing 3D rendering fails the checks instead of silently skipping them.

For large imports, run `QT_QPA_PLATFORM=offscreen QT_QPA_PLATFORMTHEME= ./build/spun-import-test --stress`. This creates 20,000 temporary sparse WAV files representing 625 GiB of audio without allocating that much disk space, then removes them.

On Linux, `--inspect-cider` and `--inspect-library` inspect a live Cider connection without changing playback. The opt-in `--verify-cider-writes` changes playback, queue and audio settings and leaves song radio playing after restoring its temporary edits. Use a privately paired test profile with `--config /path/to/test/settings.ini`; never share its connection file or captured library data.

Run `python3 scripts/benchmark.py --output /tmp/spun-performance` for isolated performance comparisons. Offscreen results are not whole-desktop GPU measurements. `python3 scripts/make-demo.py` regenerates the original soundcheck after building and additionally requires FFmpeg.

Use `python3 scripts/benchmark.py --three-d --media cd vinyl cassette tp7 tx6 --scenes idle playing --output /tmp/spun-3d-performance` to measure all five 3D assets. On supported Qt versions the report also includes draw calls, mesh and texture memory. Materials use small generated maps, a wallpaper-tinted studio probe and one 1024px shadow map; there are no downloaded texture packs. Render targets account for UI scaling and are capped at 1536px per side.

`./build/spun --test-performance` measures mode-switch presentation latency and process memory with isolated, muted fixtures. Add `SPUN_PERF_PACING=1` in a native display session to measure animation updates and presented frames against that screen's refresh rate. `SPUN_PERF_MEDIA=cd,tx6` restricts the views, and `--capture-dir /tmp/spun-frames` saves the rendered results. Refresh-rate measurements require a visible, exposed window; offscreen frame counts do not measure display cadence.

Motion uses Qt's frame clock and elapsed time. Hardware rendering on Wayland defaults to a threaded, vsync-driven render loop; `QSG_RENDER_LOOP` can override it. Actual frame rate depends on the scene and hardware. The CTest motion check verifies timing at simulated 60, 120, 165 and 240 Hz; it does not test physical displays at those rates.

`SPUN_TEST_REVERSE_ONLY=1 ./build/spun --test-media-ui --capture-dir /tmp/spun-reverse` checks the rendered album reverse against both light and dark theme palettes, including text contrast and keyboard focus. It uses an isolated profile and does not change the desktop theme.

</details>

Before submitting substantial code contributions, open an issue to discuss scope and contributor licensing. A patch does not transfer its copyright; future commercial distribution needs appropriate rights to contributed code and compliance with third-party licenses.

## Known limitations

- **macOS port is Apple Silicon only.** No Intel build is shipped; x86_64 macs are not supported. The macOS-specific gaps (Cider disabled, no Developer ID / notarization by default) are summarised in [macOS port status](#macos-port-status).
- **Linux runtime dependencies.** Qt 6.8+ and TagLib 2.0+ must be installed before building; see [Install → Linux](#linux).
- **Some ctest cases depend on platform features.** The real-audio parts of `spun-playback-and-ui`, the `spun-youtube` streamed-buffer checks, `spun-immersive-media-ui` and the `player->position() > 100` checks in `spun-remote-library` require a working audio output (PulseAudio / PipeWire on Linux, CoreAudio on macOS); on macOS those four tests use the native Cocoa QPA because the offscreen platform has no multimedia backend. The `keyringSaveRestoreAndForget` checks in `spun-jellyfin-protocol` / `spun-subsonic-protocol` use `secret-tool` (Linux only) and are skipped on macOS. `spun-desktop-media` is excluded from the macOS CTest run by design.

## License

Spun's original code and assets use the [PolyForm Noncommercial License 1.0.0](LICENSE), with [required notices and third-party credits](NOTICE).

The license permits noncommercial use, specified personal uses, modification and redistribution under its terms. It also permits use by certain charitable, educational, public research, public safety, health, environmental and government institutions, regardless of funding. It is broader than personal use only. Uses outside its permissions require a separate license from the relevant rights holder. The full license controls.

The author may offer separate commercial terms for code they own in the future. No paid edition is offered here.

Material Symbols Rounded icons retain their [Apache 2.0 license](licenses/MaterialSymbols-LICENSE.txt). Qt, TagLib and optional fonts retain their respective licenses. Spun is an independent project and is not endorsed by Google, Apple, Cider or Noctalia.
