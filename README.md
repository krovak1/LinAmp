# LinAmp

[Stáhnout poslední vydání](https://github.com/krovak1/LinAmp/releases/latest)

LinAmp 1.5.0

- Nové motivy Midnight a Mušle inspirované Strážcem; přepnutí v nabídce Nástroje vyžaduje restart.
- Modernizované ovládání, playlisty, obaly alb a spektrální analyzátor.
- Chytré playlisty, úpravy hudební knihovny, česká a chorvatská rádia a ruční kontrola aktualizací.
- Zachované klasické skiny a podpora Last.fm.

Instalátory: Fedora 45 RPM, Ubuntu 24.04 DEB, Windows x64 EXE. Balíčky nejsou digitálně podepsané; SHA256SUMS obsahuje kontrolní součty. Praktické testy přehrávání a vzhledu na všech platformách nebyly nezávisle ověřeny.

## Build

Run `bash tools/package-linux.sh DEB` on Ubuntu, `bash tools/package-linux.sh RPM` in a disposable Fedora build container or `bash tools/package-windows.sh` in MSYS2 UCRT64. See the [release workflow](.github/workflows/release.yml) for dependencies and installation tests.

Based on Qmmp 2.4.3. See AUTHORS, COPYING and COPYING.CC-by-sa_V4 for credits and license terms.
