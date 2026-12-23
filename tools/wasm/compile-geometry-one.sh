#!/usr/bin/env bash
# Compile one geometry source for wasm32. Called by build-geometry-wasm.sh.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
export EMSDK="${EMSDK:-$HOME/emsdk}"
# shellcheck source=/dev/null
source "$EMSDK/emsdk_env.sh" >/dev/null 2>&1
OCCT_BUILD="${MITCAD_OCCT_WASM_BUILD:-$ROOT/build/wasm/occt}"
EM="$EMSDK/upstream/emscripten"
src="$1"
obj="$2"
mkdir -p "$(dirname "$obj")"
em++ -std=c++17 -O2 -fexceptions -fwasm-exceptions -DHAVE_FREETYPE -DMITCAD_VERSION=\"0.95.0\" \
  -I"$ROOT/geometry/include" -I"$ROOT/geometry/io/include" -I"$ROOT/geometry/analysis/include" \
  -I"$OCCT_BUILD/include/opencascade" -I"$EM/cache/sysroot/include/freetype2" \
  -c "$src" -o "$obj"
