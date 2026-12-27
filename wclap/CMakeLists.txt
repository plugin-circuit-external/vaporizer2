# Vaporizer2 as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations.
cmake_minimum_required(VERSION 3.25)
project(vaporizer2-wclap VERSION 3.5.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="Vaporizer2" JucePlugin_Desc="Vaporizer2" JucePlugin_Manufacturer="VAST Dynamics"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=1 JucePlugin_WantsMidiInput=1
    JucePlugin_ProducesMidiOutput=0 JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=1)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/VASTvaporizer/Source")
set(BUNDLE "${CMAKE_BINARY_DIR}/vaporizer2.wclap")

# The original's own list. muFFT stays out: JUCE's FFT does the same without a lock
file(READ "${ROOT}/CMakeLists.txt" LIST)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${ROOT}/CMakeLists.txt")
string(REGEX MATCHALL "VASTvaporizer/Source/[^\"\n]+\\.cpp" SOURCES "${LIST}")
list(FILTER SOURCES EXCLUDE REGEX "/VASTCommercial/")

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    file(GLOB FONTS CONFIGURE_DEPENDS "${ROOT}/VASTvaporizer/Resources/Fonts/*.ttf")
    set(ASSETS "${ROOT}/VASTvaporizer/Resources/logokreis.svg" "${ROOT}/VASTvaporizer/Resources/logokreisvdalpha.png" ${FONTS})
    set(HEADLESS 0)
else()
    list(FILTER SOURCES INCLUDE REGEX "/(Engine|AnaMark-Tuning-Library)/|/VAST(AudioProcessor|PresetData|WaveTableEditorComponent)\\.cpp$")
    set(ASSETS "${ROOT}/VASTvaporizer/Resources/logokreis.svg")
    set(HEADLESS 1)
endif()
list(TRANSFORM SOURCES PREPEND "${ROOT}/")

# The factory presets as one zip file, see FactoryPresets.h
file(GLOB PRESETS RELATIVE "${CMAKE_CURRENT_LIST_DIR}/Presets" CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/Presets/*.vvp")
list(TRANSFORM PRESETS PREPEND "${CMAKE_CURRENT_LIST_DIR}/Presets/" OUTPUT_VARIABLE PRESET_FILES)
set(PRESET_ZIP "${CMAKE_CURRENT_BINARY_DIR}/FactoryPresets.zip")
add_custom_command(OUTPUT "${PRESET_ZIP}" COMMAND ${CMAKE_COMMAND} -E tar cf "${PRESET_ZIP}" --format=zip -- ${PRESETS}
    WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/Presets" DEPENDS ${PRESET_FILES} VERBATIM)
circuit_forge_binary_data(BINARY_DATA BinaryData ${ASSETS} "${PRESET_ZIP}")

add_library(vaporizer2_plugin OBJECT ${SOURCES} ${BINARY_DATA})
target_include_directories(vaporizer2_plugin PUBLIC "${CMAKE_CURRENT_LIST_DIR}/shim" "${CMAKE_CURRENT_LIST_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/generated" "${SRC}/Plugin" "${SRC}/Engine")
target_compile_definitions(vaporizer2_plugin PUBLIC VAST_HEADLESS=${HEADLESS} VAST_WCLAP=1 VAST_FFT_FFTW3=1 SSE_AVX=SSE2 _SSE2_VERSION=1
    CMAKE_INSTALL_FULL_DATAROOTDIR="/usr/share")
target_compile_options(vaporizer2_plugin PUBLIC -w)
target_link_libraries(vaporizer2_plugin PUBLIC circuit_forge_juce)

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    target_compile_options(vaporizer2_plugin PUBLIC -msse2)
    circuit_forge_binary_data(WEB_FONTS WebFonts
        "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans.ttf" "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans-Bold.ttf")
    add_executable(vaporizer2_editor editor.cpp Tables.cpp ${WEB_FONTS})
    target_link_libraries(vaporizer2_editor PRIVATE vaporizer2_plugin)
    circuit_forge_editor(vaporizer2_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    # Emscripten's SSE2 on WebAssembly's 128 bit: plain headers, which wasi-sdk's clang takes as well
    set(SSE "${CIRCUIT_FORGE_ROOT}/.toolchains/emsdk-7.0.0/upstream/emscripten/system/include/compat")
    foreach(header xmmintrin emmintrin)
        file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/sse/${header}.h" CONTENT "#include \"${SSE}/${header}.h\"\n")
    endforeach()
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/sse/immintrin.h" CONTENT "#include \"${SSE}/emmintrin.h\"\n")
    target_include_directories(vaporizer2_plugin PUBLIC "${CMAKE_BINARY_DIR}/sse")
    target_compile_definitions(vaporizer2_plugin PUBLIC __SSE__=1 __SSE2__=1)
    add_executable(vaporizer2_module module.cpp "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_link_libraries(vaporizer2_module PRIVATE vaporizer2_plugin)
    set_source_files_properties("${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp" PROPERTIES COMPILE_DEFINITIONS createPluginFilter=createGuardedPlugin)
    circuit_forge_module(vaporizer2_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET vaporizer2_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/LICENSE" "${BUNDLE}/LICENSE" VERBATIM)
endif()
