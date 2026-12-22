#!/usr/bin/env bash
# Run inside the MSYS2 UCRT64 terminal.
set -euo pipefail
cd "$(dirname "$0")/.."
[[ ${MSYSTEM:-} == UCRT64 ]] || { echo 'Use MSYS2 UCRT64'; exit 1; }
cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PWD/stage-windows" -DCMAKE_INSTALL_LIBDIR=lib -DUSE_LIBRARY=ON -DUSE_SCROBBLER=ON
cmake --build build-windows --parallel
cmake --install build-windows
windeployqt6 --release --no-translations stage-windows/bin/linamp.exe
# Copy non-Qt runtime dependencies recursively using MSYS2 ldd.
for round in 1 2 3; do
 while IFS= read -r -d '' binary; do
  while IFS= read -r dep; do
   [[ -f "$dep" ]] && cp -n "$dep" stage-windows/bin/ || true
  done < <(ldd "$binary" | awk '$3 ~ /^\/ucrt64\/bin\// {print $3}')
 done < <(find stage-windows -type f \( -iname '*.dll' -o -iname '*.exe' \) -print0)
done
