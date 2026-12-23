#!/usr/bin/env bash
# Build the patched OCCT 8.0.1 that MitCad's wasm build links.
#
# Needs: MITCAD_OCCT_SRC = an unmodified OCCT 8.0.1 source tree, and EMSDK.
# Output: build/wasm/occt (headers in include/opencascade, static libs in lin32/clang/lib).
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
export EMSDK="${EMSDK:-$HOME/emsdk}"
# shellcheck source=/dev/null
source "$EMSDK/emsdk_env.sh" >/dev/null 2>&1
export PATH="$HOME/.local/bin:$PATH"

SRC_IN="${MITCAD_OCCT_SRC:?Set MITCAD_OCCT_SRC to an unmodified OCCT 8.0.1 source tree}"
BUILD="${MITCAD_OCCT_WASM_BUILD:-$ROOT/build/wasm/occt}"
SRC="$ROOT/build/wasm/occt-src"
JOBS="${MITCAD_WASM_JOBS:-6}"
SRC_IN="$(cd "$SRC_IN" && pwd)"

mkdir -p "$ROOT/build/wasm"
if [ ! -d "$SRC" ]; then
  echo "Copying OCCT source to $SRC"
  cp -R "$SRC_IN" "$SRC"
fi
if ! grep -q 'ChFi3d_Builder_2a' "$SRC/src/ModelingAlgorithms/TKFillet/ChFi3d/FILES.cmake"; then
  echo "Applying tools/wasm/patches/occt-8.0.1-wasm.patch"
  patch -p1 -d "$SRC" < "$HERE/patches/occt-8.0.1-wasm.patch"
fi

EM="$EMSDK/upstream/emscripten"
FT_INC="$EM/cache/sysroot/include/freetype2"
FT_LIB="$EM/cache/sysroot/lib/wasm32-emscripten/libfreetype.a"

cmake -G Ninja -S "$SRC" -B "$BUILD" \
  -DCMAKE_TOOLCHAIN_FILE="$EM/cmake/Modules/Platform/Emscripten.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="-fexceptions -fwasm-exceptions" \
  -DCMAKE_CXX_FLAGS="-fexceptions -fwasm-exceptions" \
  -DBUILD_LIBRARY_TYPE=Static \
  -DBUILD_MODULE_FoundationClasses=ON \
  -DBUILD_MODULE_ModelingData=ON \
  -DBUILD_MODULE_ModelingAlgorithms=ON \
  -DBUILD_MODULE_Visualization=ON \
  -DBUILD_MODULE_DataExchange=ON \
  -DBUILD_MODULE_ApplicationFramework=ON \
  -DBUILD_MODULE_Draw=OFF \
  -DBUILD_USE_VCPKG=OFF \
  -DBUILD_GTEST=OFF \
  -DBUILD_RELEASE_DISABLE_EXCEPTIONS=OFF \
  -DBUILD_ENABLE_FPE_SIGNAL_HANDLER=OFF \
  -DBUILD_USE_PCH=OFF \
  -DBUILD_YACCLEX=OFF \
  -DBUILD_RESOURCES=OFF \
  -DINSTALL_TEST_CASES=OFF \
  -DEMSCRIPTEN_FORCE_COMPILERS=ON \
  -DUSE_FREETYPE=ON \
  -DUSE_FREEIMAGE=OFF \
  -DUSE_FFMPEG=OFF \
  -DUSE_TBB=OFF \
  -DUSE_VTK=OFF \
  -DUSE_OPENVR=OFF \
  -DUSE_RAPIDJSON=OFF \
  -DUSE_DRACO=OFF \
  -D3RDPARTY_FREETYPE_INCLUDE_DIR_freetype2="$FT_INC" \
  -D3RDPARTY_FREETYPE_INCLUDE_DIR_ft2build="$FT_INC" \
  -DFREETYPE_INCLUDE_DIR_freetype2="$FT_INC" \
  -DFREETYPE_INCLUDE_DIR_ft2build="$FT_INC" \
  -DFREETYPE_LIBRARY_RELEASE="$FT_LIB"

cmake --build "$BUILD" --parallel "$JOBS"
echo "OCCT built: $BUILD"
