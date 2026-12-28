# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

if(NOT "${ACTUAL}" STREQUAL "${EXPECTED}")
    message(FATAL_ERROR "expected '${EXPECTED}' but got '${ACTUAL}'")
endif()
