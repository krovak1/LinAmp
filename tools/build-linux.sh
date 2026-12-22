#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/linamp -DCMAKE_INSTALL_LIBDIR=lib -DUSE_LIBRARY=ON -DUSE_SCROBBLER=ON
cmake --build build-linux --parallel "$(nproc)"
DESTDIR="$PWD/stage-linux" cmake --install build-linux
printf 'Staged application: %s\n' "$PWD/stage-linux/opt/linamp/bin/linamp"
