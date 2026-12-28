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

add_executable(session_test session_test.cpp)
target_link_libraries(session_test PRIVATE modernappmenu_core Qt6::Test)
install(TARGETS session_test DESTINATION ${KDE_INSTALL_LIBEXECDIR})
