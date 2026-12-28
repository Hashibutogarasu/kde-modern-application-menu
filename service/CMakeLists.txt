# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

cmake_minimum_required(VERSION 3.16)

project(modernappmenu-service LANGUAGES CXX)

set(KF6_MIN_VERSION "6.0.0")

find_package(ECM ${KF6_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core DBus Test)
find_package(KF6 ${KF6_MIN_VERSION} REQUIRED COMPONENTS CoreAddons Config DBusAddons)

add_library(modernappmenu_core STATIC
    src/domain/launcher_binding.cpp
    src/domain/ownership_plan.cpp
    src/application/super_key_service.cpp
    src/infrastructure/kwin_binding_repository.cpp
    src/infrastructure/config_original_binding_store.cpp
    src/infrastructure/kwin_reloader.cpp
)
set_target_properties(modernappmenu_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(modernappmenu_core PUBLIC src)
target_link_libraries(modernappmenu_core PUBLIC Qt6::Core Qt6::DBus KF6::ConfigCore)

kcoreaddons_add_plugin(modernappmenu INSTALL_NAMESPACE "kf6/kded" SOURCES src/presentation/menu_module.cpp)
target_link_libraries(modernappmenu PRIVATE modernappmenu_core KF6::CoreAddons KF6::DBusAddons)

enable_testing()
add_subdirectory(tests)
