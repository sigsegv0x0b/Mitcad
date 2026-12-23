#!/usr/bin/env bash
# Build the complete MitCad WebAssembly app from source.
#
# Required:
#   EMSDK            Emscripten SDK with 5.0.5 active
#   MITCAD_OCCT_SRC  unmodified OCCT 8.0.1 source tree
#   QT_WASM_DIR      Qt 6.12 wasm_singlethread (default ~/Qt/6.12.0/wasm_singlethread)
#   QT_HOST_PATH     matching host Qt (default ~/Qt/6.12.0/macos)
# Optional: MITCAD_WASM_JOBS (parallel jobs, default 6)
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
if [ -z "${MITCAD_OCCT_SRC:-}" ]; then
  echo "error: set MITCAD_OCCT_SRC to an unmodified OCCT 8.0.1 source tree" >&2
  exit 1
fi
"$HERE/build-occt-wasm.sh"
"$HERE/build-geometry-wasm.sh"
"$HERE/build-ffi-wasm.sh"
"$HERE/build-app-wasm.sh"
echo
echo "Built $ROOT/build/wasm/app"
echo "Serve it with: python3 tools/wasm/serve.py build/wasm/app 8798"
