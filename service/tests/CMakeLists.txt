# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

function(modernappmenu_add_test name)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE modernappmenu_core Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

modernappmenu_add_test(tst_ownership_plan)
modernappmenu_add_test(tst_super_key_service)
modernappmenu_add_test(tst_config_adapters)
modernappmenu_add_test(tst_app_filter)

add_executable(tst_menu_qml tst_menu_qml.cpp)
target_link_libraries(tst_menu_qml PRIVATE modernappmenu_desktop Qt6::Test)
target_compile_definitions(tst_menu_qml PRIVATE QML_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../src/presentation/qml")
add_test(NAME tst_menu_qml COMMAND tst_menu_qml)
set_tests_properties(tst_menu_qml PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(session_test session_test.cpp)
target_link_libraries(session_test PRIVATE modernappmenu_core Qt6::Test)
install(TARGETS session_test DESTINATION ${KDE_INSTALL_LIBEXECDIR})
