#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
case "${1:-}" in DEB|RPM) format=$1;; *) echo 'Usage: package-linux.sh DEB|RPM'; exit 2;; esac
cmake -S . -B "build-$format" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_INSTALL_LIBDIR=lib -DUSE_LIBRARY=ON -DUSE_SCROBBLER=ON
cmake --build "build-$format" --parallel "$(nproc)"
mkdir -p dist
cpack --config "build-$format/CPackConfig.cmake" -G "$format" -B "$PWD/dist"
