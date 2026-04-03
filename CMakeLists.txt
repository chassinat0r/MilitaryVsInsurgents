# Configure with [fxsdk build-fx] or [fxsdk build-cg], which provide the
# toolchain file and module path of the fxSDK

cmake_minimum_required(VERSION 3.15)
project(MilitaryVsInsurgents VERSION 1.0 LANGUAGES CXX C ASM)

include(GenerateG1A)
include(GenerateG3A)
include(GenerateHH2Bin)
include(Fxconv)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
  src/soldier.cpp
  src/board.cpp
  src/random.cpp
  src/deck.cpp
  src/main.cpp
  # ...
)
# Shared assets, fx-9860G-only assets and fx-CG-50-only assets
set(ASSETS
  # ...
)
set(ASSETS_fx
  assets-fx/example.png
  # ...
)
set(ASSETS_cg
  assets-cg/example.png
  # ...
)

fxconv_declare_assets(${ASSETS} ${ASSETS_fx} ${ASSETS_cg} WITH_METADATA)

add_executable(militaryvsinsurgents ${SOURCES} ${ASSETS} ${ASSETS_${FXSDK_PLATFORM}})
target_compile_options(militaryvsinsurgents PRIVATE -Wall -Wextra -Os -g -flto -std=c++20)
target_link_libraries(militaryvsinsurgents Gint::Gint -lstdc++)
target_include_directories(militaryvsinsurgents PRIVATE include)

if("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G)
  generate_g1a(TARGET militaryvsinsurgents OUTPUT "MilitaryVsInsurgents.g1a"
    NAME "MilitaryVsInsurgents" ICON assets-fx/icon.png)
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fxCG50)
  generate_g3a(TARGET militaryvsinsurgents OUTPUT "MilitaryVsInsurgents.g3a"
    NAME "MilitaryVsInsurgents" ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png)
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G_G3A)
  generate_g3a(TARGET militaryvsinsurgents OUTPUT "MilitaryVsInsurgents-fx.g3a"
    NAME "MilitaryVsInsurgents-fx" ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png)
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fxCP)
  generate_hh2_bin(TARGET militaryvsinsurgents OUTPUT "MilitaryVsInsurgents-hh2.bin")
endif()
