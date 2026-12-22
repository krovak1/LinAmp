# LinAmp development preview
Based on Qmmp 2.4.3. GPL notices retained. Glare artwork recolored under CC BY-SA 4.0; original attribution retained. This is not a stable release.

## Build
Fedora: `bash tools/install-fedora-deps.sh`, then `bash tools/build-linux.sh`. The latter stages files in stage-linux; it does not install system-wide. Windows: use MSYS2 UCRT64 with dependencies listed in .github/workflows/build.yml and run `bash tools/build-windows.sh`.

## Changes
Separate application identity, executable and shared library names, plugin directory, green-accent classic skin preview, styled library toolbar, debounced search, SQL indexes, Last.fm HTTPS and transfer timeout. Existing Qmmp library, scrobbling and audio plugins remain the basis.

## Limitations
No compiled binaries or successful runtime tests yet. Last.fm upstream API credentials remain and require authorization or replacement before public distribution. Full Winamp-style multi-pane library, ratings, smart playlists, high-resolution replacement sprites, installer packages, full desktop integration and platform testing remain unfinished. CI is a draft and has not run. Use a separate install prefix; upstream development headers and desktop integration filenames still overlap Qmmp.
