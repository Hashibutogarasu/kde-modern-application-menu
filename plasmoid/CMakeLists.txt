# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

cmake_minimum_required(VERSION 3.16)

project(com.karasu256.modernappmenu LANGUAGES CXX)

set(KF6_MIN_VERSION "6.0.0")

find_package(ECM ${KF6_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)

find_package(KF6 ${KF6_MIN_VERSION} REQUIRED COMPONENTS I18n Package)
find_package(Qt6 REQUIRED COMPONENTS Quick Test)

set(ICON_DATA_DIR "" CACHE PATH "Directory containing icons/ with the icon theme used by the tests")
set(SVG_PLUGIN_DIR "" CACHE PATH "Qt plugin directory providing SVG support for the tests")

kpackage_install_package(package com.karasu256.modernappmenu plasmoids plasma)
ki18n_install(po)

enable_testing()

file(READ package/metadata.json METADATA_JSON)
string(JSON PLUGIN_NAME GET "${METADATA_JSON}" KPlugin Name)
string(JSON PLUGIN_AUTHOR GET "${METADATA_JSON}" KPlugin Authors 0 Name)

add_executable(tst_compact_icon tests/tst_compact_icon.cpp)
target_link_libraries(tst_compact_icon PRIVATE Qt6::Quick Qt6::Test)
target_compile_definitions(tst_compact_icon PRIVATE
    UI_DIR="${CMAKE_CURRENT_SOURCE_DIR}/package/contents/ui"
    ICON_DIR="${ICON_DATA_DIR}/icons"
    SVG_PLUGIN_DIR="${SVG_PLUGIN_DIR}")
add_test(NAME tst_compact_icon COMMAND tst_compact_icon)
set_tests_properties(tst_compact_icon PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")

add_test(NAME metadata-name
    COMMAND ${CMAKE_COMMAND} -DACTUAL=${PLUGIN_NAME} -DEXPECTED=Modern\ Applications\ Menu
        -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/assert-equal.cmake)
add_test(NAME metadata-author
    COMMAND ${CMAKE_COMMAND} -DACTUAL=${PLUGIN_AUTHOR} -DEXPECTED=Hashibutogarasu
        -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/assert-equal.cmake)