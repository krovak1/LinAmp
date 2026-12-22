#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bash tools/build-windows.sh
mkdir -p dist
stage="$(cygpath -am "$PWD/stage-windows")"
out="$(cygpath -am "$PWD/dist")"
config="$(cygpath -am "$PWD/build-windows/CPackConfig.cmake")"
# Pass native Windows paths and prevent MSYS2 rewriting CPack's semicolon list.
if ! MSYS2_ARG_CONV_EXCL='*' cpack --config "$config" -G NSIS -B "$out" -D CPACK_INSTALL_CMAKE_PROJECTS= -D "CPACK_INSTALLED_DIRECTORIES=$stage;/" --verbose; then
    find dist -name NSISOutput.log -print -exec cat {} \;
    exit 1
fi
