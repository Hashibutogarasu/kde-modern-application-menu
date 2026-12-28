# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

cmake_minimum_required(VERSION 3.16)

project(com.karasu256.modernappmenu)

set(KF6_MIN_VERSION "6.0.0")

find_package(ECM ${KF6_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

find_package(Plasma REQUIRED)
find_package(KF6 ${KF6_MIN_VERSION} REQUIRED COMPONENTS Config)

plasma_add_applet(com.karasu256.modernappmenu
    QML_SOURCES
        qml/main.qml
    RESOURCES
        qml/images/pairs.svgz
    GENERATE_APPLET_CLASS
)

enable_testing()

file(READ metadata.json METADATA_JSON)
string(JSON PLUGIN_NAME GET "${METADATA_JSON}" KPlugin Name)
string(JSON PLUGIN_AUTHOR GET "${METADATA_JSON}" KPlugin Authors 0 Name)

add_test(NAME metadata-name
    COMMAND ${CMAKE_COMMAND} -DACTUAL=${PLUGIN_NAME} -DEXPECTED=Modern\ Applications\ Menu
        -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/assert-equal.cmake)
add_test(NAME metadata-author
    COMMAND ${CMAKE_COMMAND} -DACTUAL=${PLUGIN_AUTHOR} -DEXPECTED=Hashibutogarasu
        -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/assert-equal.cmake)
