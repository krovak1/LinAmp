# LinAmp

[Stáhnout poslední vydání](https://github.com/krovak1/LinAmp/releases/latest)

LinAmp 1.0 přináší vzhled Graphite, klasické skiny, ekvalizér, hudební knihovnu a podporu Last.fm. Knihovnu otevřeš pomocí Alt+L. Last.fm zapneš v nastavení pluginu Scrobbler.

- Fedora 45 x86_64 používá balíček RPM.
- Ubuntu 24.04 amd64 používá balíček DEB.
- Windows x64 používá nepodepsaný instalátor NSIS pro aktuálního uživatele.

Opraveno ukládání fronty Last.fm po potvrzení dávky a zpracování ignorovaných souborů při skenování knihovny. Balíčky RPM, DEB a EXE nejsou digitálně podepsané. Kontrolní součty instalátorů jsou v SHA256SUMS. Přehrávání na fyzickém zařízení a přihlášení k živému účtu Last.fm nebyly při vydání ověřeny.

## Build

Run `bash tools/package-linux.sh DEB` on Ubuntu, `bash tools/package-linux.sh RPM` in a disposable Fedora build container or `bash tools/package-windows.sh` in MSYS2 UCRT64. See the [release workflow](.github/workflows/release.yml) for dependencies and installation tests.

Based on Qmmp 2.4.3. See AUTHORS, COPYING and COPYING.CC-by-sa_V4 for credits and license terms.
