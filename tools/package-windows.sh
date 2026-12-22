#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bash tools/build-windows.sh
# Package the deployed tree, including Qt and third-party DLLs.
mkdir -p dist
cpack --config build-windows/CPackConfig.cmake -G NSIS -B "$PWD/dist" -D CPACK_INSTALL_CMAKE_PROJECTS= -D "CPACK_INSTALLED_DIRECTORIES=$PWD/stage-windows;/"
