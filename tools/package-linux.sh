#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
case "${1:-}" in
  DEB) arch=amd64; lib=lib;;
  RPM) arch=x86_64; lib=lib64;;
  *) exit 2;;
esac
format=$1
version=$(cat VERSION)
build=build-$format
cmake -S . -B "$build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_INCLUDEDIR=include/linamp -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_INSTALL_LIBDIR="$lib" -DUSE_LIBRARY=ON -DUSE_SCROBBLER=ON
cmake --build "$build" --parallel "$(nproc)"
mkdir -p dist
cpack --config "$build/CPackConfig.cmake" -G "$format" -B "$PWD/dist" -D "CPACK_PACKAGE_FILE_NAME=LinAmp-$version-$arch" -D CPACK_PACKAGING_INSTALL_PREFIX=/usr -D CPACK_RPM_RELOCATION_PATHS= -D CPACK_RPM_PACKAGE_RELOCATABLE=OFF
pkg="dist/LinAmp-$version-$arch.${format,,}"
test -s "$pkg"
if [[ $format == DEB ]]; then
  dpkg-deb -x "$pkg" check-root
  root="$PWD/check-root/usr"
else
  rpm -K --nosignature "$pkg"
  mkdir -p check-root
  bsdtar -xf "$pkg" -C check-root
  root="$PWD/check-root/usr"
fi
test -s "$root/share/kio/servicemenus/linamp-actions.desktop"
test -s "$root"/share/qmmp*/skins/Musle/main.bmp
for plugin in library scrobbler; do test -s "$root/$lib"/linamp-*/General/lib"$plugin".so; done
LD_LIBRARY_PATH="$root/$lib" QT_QPA_PLATFORM=offscreen "$root/bin/linamp" --version | grep -F "$version"
