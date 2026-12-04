cmake_minimum_required(VERSION 3.28.1)
project(MegaMan11Archipelago)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(lib/APCpp)
add_subdirectory(lib/minhook)

target_compile_options(APCpp PRIVATE "/Zi")
target_compile_options(APCpp PRIVATE "/Ob0")
target_compile_options(APCpp PRIVATE "/Od")

if(${BUILD_MODE} STREQUAL "Debug")
    add_compile_definitions("DEBUG")
endif()

add_library(dinput8 SHARED)

target_compile_options(dinput8 PRIVATE "/Zi")
target_compile_options(dinput8 PRIVATE "/Ob0")
target_compile_options(dinput8 PRIVATE "/Od")

target_include_directories(dinput8 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/lib/APCpp
    ${CMAKE_SOURCE_DIR}/lib/minhook/include
    ${CMAKE_SOURCE_DIR}/lib/imgui
    ${CMAKE_SOURCE_DIR}/lib/imgui/backends
)


set(SOURCES
    ${CMAKE_SOURCE_DIR}/src/APWatcher.cpp
    ${CMAKE_SOURCE_DIR}/src/dinput8_inject.cpp
    ${CMAKE_SOURCE_DIR}/src/dllmain.cpp
    ${CMAKE_SOURCE_DIR}/src/gui_main.cpp
    ${CMAKE_SOURCE_DIR}/src/gui_menus.cpp
    ${CMAKE_SOURCE_DIR}/src/gui_style.cpp
    ${CMAKE_SOURCE_DIR}/src/hooks.cpp
    ${CMAKE_SOURCE_DIR}/src/log.cpp
    ${CMAKE_SOURCE_DIR}/src/dinput.def
    ${CMAKE_SOURCE_DIR}/lib/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_demo.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/backends/imgui_impl_dx11.cpp
    ${CMAKE_SOURCE_DIR}/lib/imgui/backends/imgui_impl_win32.cpp
)

target_link_libraries(dinput8
    minhook
    APCpp
)

target_sources(dinput8 PRIVATE ${SOURCES})