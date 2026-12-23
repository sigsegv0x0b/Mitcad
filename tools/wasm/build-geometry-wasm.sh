#!/usr/bin/env bash
# Build MitCad's geometry facade (geometry/ + geometry/io + geometry/analysis) for wasm32.
# Needs: patched OCCT (build-occt-wasm.sh) and EMSDK.
# Output: build/wasm/geometry/libmitcad_geometry_wasm.a
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
export EMSDK="${EMSDK:-$HOME/emsdk}"
# shellcheck source=/dev/null
source "$EMSDK/emsdk_env.sh" >/dev/null 2>&1
export PATH="$HOME/.local/bin:$PATH"
BUILD="${MITCAD_WASM_GEOMETRY_BUILD:-$ROOT/build/wasm/geometry}"
OBJ="$BUILD/obj"
JOBS="${MITCAD_WASM_JOBS:-6}"
mkdir -p "$OBJ"

# embedded_fonts.cpp (geometry/CMakeLists.txt, geometry/cmake/embed.cmake)
cmake -DOUTPUT="$OBJ/embedded_fonts.cpp" -DNAMESPACE=mitcad::geometry::fonts \
  -DNAMES=droid_sans,droid_sans_bold \
  -DPATHS="$ROOT/third_party/fonts/droid-sans/DroidSans.ttf,$ROOT/third_party/fonts/droid-sans/DroidSans-Bold.ttf" \
  -P "$ROOT/geometry/cmake/embed.cmake" >/dev/null

cat > "$BUILD/geometry-jobs.txt" <<JOBS
$(for f in "$ROOT"/geometry/src/*.cpp; do echo "$f $OBJ/geom_$(basename "$f" .cpp).o"; done)
$(for f in "$ROOT"/geometry/io/src/*.cpp; do echo "$f $OBJ/io_$(basename "$f" .cpp).o"; done)
$(for f in "$ROOT"/geometry/analysis/src/*.cpp; do echo "$f $OBJ/ana_$(basename "$f" .cpp).o"; done)
$OBJ/embedded_fonts.cpp $OBJ/gen_embedded_fonts.o
JOBS

xargs -P "$JOBS" -L 1 bash "$HERE/compile-geometry-one.sh" < "$BUILD/geometry-jobs.txt"
emar rcs "$BUILD/libmitcad_geometry_wasm.a" "$OBJ"/*.o
echo "Geometry built: $BUILD/libmitcad_geometry_wasm.a"
