#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bash tools/build-windows.sh
mkdir -p dist
version=$(cat VERSION)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
bin=stage-windows/bin
for file in linamp.exe linamp-cli.exe platforms/qwindows.dll; do test -s "$bin/$file"; done
test -s stage-windows/share/qmmp*/skins/Musle/main.bmp
for plugin in library scrobbler; do test -s stage-windows/lib/linamp-*/General/"$plugin.dll"; done
# The library is loaded dynamically, so windeployqt can miss SQL drivers.
mkdir -p "$bin/sqldrivers"
driver=$(find /ucrt64 -iname qsqlite.dll -print -quit)
cp "$driver" "$bin/sqldrivers/"
cp /ucrt64/bin/*sqlite3*.dll "$bin/"

mkdir -p stage-windows/share/licenses
cp -r /ucrt64/share/licenses/. stage-windows/share/licenses/
# Generate exact file removals. Preserve user-created files on uninstall.
(
  cd stage-windows
  find bin lib share -type f -printf 'Delete "$INSTDIR/%p"\n'
  find bin lib share -depth -type d -printf 'RMDir "$INSTDIR/%p"\n'
) | sed 's|/|\\|g' > remove.nsh
makensis -DVERSION="$version" tools/linamp.nsi
test -s "dist/LinAmp-$version-x64-Setup.exe"
