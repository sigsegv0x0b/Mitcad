#!/usr/bin/env bash
# Configure and build the Qt/OCCT MitCad WebAssembly application.
# Needs: Qt 6.12 wasm_singlethread + host Qt, Emscripten, patched OCCT,
# geometry library and core/ffi-wasm built (the other tools/wasm scripts).
# Output: build/wasm/app/{mitcad.html,mitcad.js,mitcad.wasm,qtloader.js,mitcad.svg}
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
export EMSDK="${EMSDK:-$HOME/emsdk}"
# shellcheck source=/dev/null
source "$EMSDK/emsdk_env.sh" >/dev/null 2>&1
export QT_HOST_PATH="${QT_HOST_PATH:-$HOME/Qt/6.12.0/macos}"
export QT_WASM_DIR="${QT_WASM_DIR:-$HOME/Qt/6.12.0/wasm_singlethread}"
export PATH="$HOME/.local/bin:$PATH"
APP_BUILD="${MITCAD_WASM_APP_BUILD:-$ROOT/build/wasm/app}"
JOBS="${MITCAD_WASM_JOBS:-6}"

sh "$QT_WASM_DIR/bin/qt-cmake" -S "$HERE" -B "$APP_BUILD" \
  -DMITCAD_OCCT_WASM_BUILD="${MITCAD_OCCT_WASM_BUILD:-$ROOT/build/wasm/occt}" \
  -DMITCAD_WASM_GEOMETRY_LIB="${MITCAD_WASM_GEOMETRY_LIB:-$ROOT/build/wasm/geometry/libmitcad_geometry_wasm.a}" \
  -DMITCAD_FFI_WASM_TARGET="${MITCAD_FFI_WASM_TARGET:-$ROOT/core/ffi-wasm/target/wasm32-unknown-emscripten/release}"
ninja -C "$APP_BUILD" -j "$JOBS"
echo "App built: $APP_BUILD"
