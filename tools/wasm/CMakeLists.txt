cmake_minimum_required(VERSION 3.21)
project(mitcadapp LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets Svg Network PrintSupport)
qt_standard_project_setup()
add_compile_options(-fwasm-exceptions)

set(REPO "${CMAKE_CURRENT_LIST_DIR}/../..")
get_filename_component(REPO "${REPO}" ABSOLUTE)
set(APP "${REPO}/app")

# Paths of the wasm dependency builds. The scripts in tools/wasm/ fill these defaults.
set(MITCAD_OCCT_WASM_BUILD "${REPO}/build/wasm/occt" CACHE PATH
    "Patched wasm32 OCCT build directory (include/opencascade, lin32/clang/lib)")
set(MITCAD_WASM_GEOMETRY_LIB "${REPO}/build/wasm/geometry/libmitcad_geometry_wasm.a" CACHE FILEPATH
    "wasm32 MitCad geometry static library")
set(MITCAD_FFI_WASM_TARGET "${REPO}/core/ffi-wasm/target/wasm32-unknown-emscripten/release" CACHE PATH
    "wasm32 release directory of core/ffi-wasm")

set(OCCT_INC "${MITCAD_OCCT_WASM_BUILD}/include/opencascade")
set(OCCT_LIB "${MITCAD_OCCT_WASM_BUILD}/lin32/clang/lib")
set(FFI "${MITCAD_FFI_WASM_TARGET}")
file(GLOB GEN_DIRS "${FFI}/build/mitcad-ffi-wasm-*/out/cxxbridge/include")
if(NOT GEN_DIRS)
  message(FATAL_ERROR "No cxxbridge headers in ${FFI}: build core/ffi-wasm first (tools/wasm/build-ffi-wasm.sh)")
endif()
list(GET GEN_DIRS 0 GEN_INC)
file(GLOB OCCT_LIBS "${OCCT_LIB}/libTK*.a")
if(NOT OCCT_LIBS)
  message(FATAL_ERROR "No OCCT libraries in ${OCCT_LIB}: build patched OCCT first (tools/wasm/build-occt-wasm.sh)")
endif()
if(NOT EXISTS "${MITCAD_WASM_GEOMETRY_LIB}")
  message(FATAL_ERROR "Missing ${MITCAD_WASM_GEOMETRY_LIB}: build the geometry library first (tools/wasm/build-geometry-wasm.sh)")
endif()

# The app includes "mitcad_bridge/lib.h" (Corrosion's header name for the ffi bridge).
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/shim/mitcad_bridge/lib.h" "#include \"mitcad-ffi-wasm/src/lib.rs.h\"\n")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/shim/mitcad_bridge/mesh_shading.h" "#include \"mitcad-ffi-wasm/src/mesh_shading.rs.h\"\n")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/shim/mitcad_bridge/update.h" "#include \"mitcad-ffi-wasm/src/update.rs.h\"\n")

file(GLOB_RECURSE APP_SOURCES "${APP}/*.cpp")
list(FILTER APP_SOURCES EXCLUDE REGEX "/tests/")
list(FILTER APP_SOURCES EXCLUDE REGEX "/platform/macos/")
list(FILTER APP_SOURCES EXCLUDE REGEX "/platform/windows/")
list(FILTER APP_SOURCES EXCLUDE REGEX "/webbrowser/cef/")
list(FILTER APP_SOURCES EXCLUDE REGEX "/thumbnails/")
list(FILTER APP_SOURCES EXCLUDE REGEX "/packaging/")
list(FILTER APP_SOURCES EXCLUDE REGEX "MainWindowNative\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "update/UpdaterWindows\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "update/UpdaterMacos\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "platform/unix/SpaceMouseMagellan\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "framework/GraphicsStart\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "render/CyclesRenderer\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "render/RenderOutput\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "render/RenderWorker\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "mcp/AssistantLauncher\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "update/UpdateClient\\.cpp$")
list(FILTER APP_SOURCES EXCLUDE REGEX "webbrowser/(ComponentBrowser|BrowserSandbox|TutorialPageView|BrowserKeys)\\.cpp$")
list(APPEND APP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/overrides/UpdateClient.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/overrides/wasm_qt_shims.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/overrides/invoke_stubs.cpp")
file(GLOB_RECURSE APP_HEADERS "${APP}/*.hpp")
list(FILTER APP_HEADERS EXCLUDE REGEX "/tests/")
list(FILTER APP_HEADERS EXCLUDE REGEX "/platform/macos/")
list(FILTER APP_HEADERS EXCLUDE REGEX "/platform/windows/")
list(FILTER APP_HEADERS EXCLUDE REGEX "/webbrowser/cef/")
list(FILTER APP_HEADERS EXCLUDE REGEX "/thumbnails/")
list(FILTER APP_HEADERS EXCLUDE REGEX "/packaging/")
list(LENGTH APP_SOURCES N)
message(STATUS "app sources: ${N}")

qt_add_executable(mitcad ${APP_SOURCES} ${APP_HEADERS} "${CMAKE_CURRENT_SOURCE_DIR}/shim/QProcessShim.h" "${CMAKE_CURRENT_SOURCE_DIR}/shim/qtkeychain/keychain.h")

# Qt resources the app reads from ":/" (app/CMakeLists.txt).
file(GLOB MITCAD_ICONS CONFIGURE_DEPENDS "${APP}/icons/*.svg")
foreach(icon IN LISTS MITCAD_ICONS)
  get_filename_component(icon_name "${icon}" NAME)
  set_source_files_properties("${icon}" PROPERTIES QT_RESOURCE_ALIAS "icons/${icon_name}")
endforeach()
qt_add_resources(mitcad icons PREFIX / FILES ${MITCAD_ICONS})
file(GLOB MITCAD_APP_ICONS CONFIGURE_DEPENDS "${APP}/branding/png/*.png")
foreach(icon IN LISTS MITCAD_APP_ICONS)
  get_filename_component(icon_name "${icon}" NAME)
  set_source_files_properties("${icon}" PROPERTIES QT_RESOURCE_ALIAS "branding/png/${icon_name}")
endforeach()
qt_add_resources(mitcad branding PREFIX / FILES ${MITCAD_APP_ICONS})
file(GLOB_RECURSE MITCAD_WEB_VIEWER_FILES CONFIGURE_DEPENDS "${APP}/web/viewer/*" "${REPO}/third_party/three/*")
foreach(web_viewer_file IN LISTS MITCAD_WEB_VIEWER_FILES)
  file(RELATIVE_PATH web_viewer_alias "${REPO}" "${web_viewer_file}")
  set_source_files_properties("${web_viewer_file}" PROPERTIES QT_RESOURCE_ALIAS "${web_viewer_alias}")
endforeach()
qt_add_resources(mitcad web_viewer PREFIX /web-viewer FILES ${MITCAD_WEB_VIEWER_FILES})
qt_add_resources(mitcad command_layout PREFIX /layout BASE "${APP}/resources/layout" FILES "${APP}/resources/layout/default.json")
set_source_files_properties("${REPO}/third_party/brand-marks/discord-mark.svg" PROPERTIES QT_RESOURCE_ALIAS "discord-mark.svg")
qt_add_resources(mitcad brand_marks PREFIX /brand FILES "${REPO}/third_party/brand-marks/discord-mark.svg")

target_include_directories(mitcad PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/shim"
    "${CMAKE_CURRENT_BINARY_DIR}/shim"
    "${APP}"
    "${GEN_INC}"
    "${OCCT_INC}"
    "${REPO}/core/cpp"
    "${REPO}/geometry/include" "${REPO}/geometry/io/include" "${REPO}/geometry/analysis/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/cgltf"
)
file(GLOB mitcad_guide_chapters "${REPO}/docs/user-guide/*.md")
add_custom_command(
  OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/guide-chapters/GuideChapters.inc"
  COMMAND "${CMAKE_COMMAND}" "-DGUIDE_DIR=${REPO}/docs/user-guide"
          "-DOUTPUT=${CMAKE_CURRENT_BINARY_DIR}/guide-chapters/GuideChapters.inc"
          -P "${APP}/commands/guide-chapters.cmake"
  DEPENDS ${mitcad_guide_chapters} "${APP}/commands/guide-chapters.cmake"
  VERBATIM)
add_custom_target(mitcad_guide_chapters DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/guide-chapters/GuideChapters.inc")
add_dependencies(mitcad mitcad_guide_chapters)
target_include_directories(mitcad PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/guide-chapters")

target_compile_definitions(mitcad PRIVATE
    MITCAD_VERSION="0.95.0"
    MITCAD_ISSUE_URL="https://github.com/mitcad/Mitcad/issues"
    MITCAD_GUIDE_URL="https://github.com/mitcad/Mitcad/blob/v0.95.0/docs/user-guide.md"
    MITCAD_GUIDE_LANGUAGES="de,es,fr,ja,ko,pt-BR,ru,zh-CN,zh-TW"
    MITCAD_UPDATE_KEY=""
)
target_link_libraries(mitcad PRIVATE
    Qt6::Widgets Qt6::OpenGL Qt6::OpenGLWidgets Qt6::Svg Qt6::Network Qt6::PrintSupport
    "-Wl,--start-group"
    ${OCCT_LIBS}
    "${MITCAD_WASM_GEOMETRY_LIB}"
    "${FFI}/libmitcad_ffi_wasm.a"
    "-Wl,--end-group"
    EGL GLESv2
)
target_link_options(mitcad PRIVATE
    -fwasm-exceptions
    # Qt's modal dialogs and waits (QEventLoop::exec) suspend the wasm stack
    # through JavaScript Promise Integration.
    -sJSPI=1
    -sMAX_WEBGL_VERSION=2
    -sMIN_WEBGL_VERSION=2
    -sALLOW_MEMORY_GROWTH=1
    -sSTACK_SIZE=8MB
)
set_target_properties(mitcad PROPERTIES
    QT_WASM_INITIAL_MEMORY 805306368
    QT_WASM_MAXIMUM_MEMORY 2147483648
)
# Use MitCad's own loading screen and icon instead of Qt's stock shell.
set_property(TARGET mitcad APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/shell.html" "${APP}/branding/mitcad.svg")
add_custom_command(TARGET mitcad POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/shell.html" "${CMAKE_CURRENT_BINARY_DIR}/mitcad.html"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${APP}/branding/mitcad.svg" "${CMAKE_CURRENT_BINARY_DIR}/mitcad.svg"
    VERBATIM
)
