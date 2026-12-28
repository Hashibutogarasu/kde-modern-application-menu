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

find_package(Qt6 REQUIRED COMPONENTS Core Gui DBus Quick Test)
find_package(KF6 ${KF6_MIN_VERSION} REQUIRED COMPONENTS CoreAddons Config DBusAddons GlobalAccel I18n Service KIO WindowSystem)
find_package(LayerShellQt REQUIRED)

add_library(modernappmenu_core STATIC
    src/domain/launcher_binding.cpp
    src/domain/ownership_plan.cpp
    src/domain/sort_mode.cpp
    src/domain/index_key.cpp
    src/domain/app_ordering.cpp
    src/domain/menu_geometry.cpp
    src/domain/background_mode.cpp
    src/domain/app_filter.cpp
    src/application/super_key_service.cpp
    src/application/menu_listing.cpp
    src/infrastructure/kwin_binding_repository.cpp
    src/infrastructure/config_original_binding_store.cpp
    src/infrastructure/kwin_reloader.cpp
)
set_target_properties(modernappmenu_core PROPERTIES POSITION_INDEPENDENT_CODE ON AUTOMOC ON)
target_include_directories(modernappmenu_core PUBLIC src)
target_link_libraries(modernappmenu_core PUBLIC Qt6::Core Qt6::DBus KF6::ConfigCore)

add_library(modernappmenu_desktop STATIC
    src/infrastructure/kconfig_menu_settings.cpp
    src/presentation/app_list_model.cpp
    src/infrastructure/kservice_app_source.cpp
    src/infrastructure/search_shortcut.cpp
    src/infrastructure/app_launcher.cpp
    src/infrastructure/user_profile.cpp
    src/infrastructure/session_actions.cpp
    src/presentation/menu_controller.cpp
    src/presentation/menu_window.cpp
)
set_target_properties(modernappmenu_desktop PROPERTIES POSITION_INDEPENDENT_CODE ON AUTOMOC ON)
target_link_libraries(modernappmenu_desktop PUBLIC
    modernappmenu_core
    Qt6::Gui
    Qt6::Quick
    KF6::CoreAddons
    KF6::GlobalAccel
    KF6::I18n
    KF6::Service
    KF6::WindowSystem
    KF6::KIOGui
    LayerShellQt::Interface
)

kcoreaddons_add_plugin(modernappmenu INSTALL_NAMESPACE "kf6/kded" SOURCES src/presentation/menu_module.cpp)
target_link_libraries(modernappmenu PRIVATE modernappmenu_desktop KF6::DBusAddons)

qt_add_resources(modernappmenu menuqml
    PREFIX "/modernappmenu"
    BASE src/presentation/qml
    FILES
        src/presentation/qml/MenuView.qml
        src/presentation/qml/MenuHeader.qml
        src/presentation/qml/ActionMenu.qml
        src/presentation/qml/FrostedOverlay.qml
        src/presentation/qml/AppList.qml
        src/presentation/qml/IndexBar.qml
        src/presentation/qml/MenuFooter.qml
        src/presentation/qml/Motion.qml
        src/presentation/qml/IUIComponent.qml
        src/presentation/qml/KeyAction.qml
)

ki18n_install(po)

enable_testing()
add_subdirectory(tests)
