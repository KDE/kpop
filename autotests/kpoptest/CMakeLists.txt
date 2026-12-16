# SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>
# SPDX-License-Identifier: BSD-3-Clause

kde_enable_exceptions()

set(kpoptest_SRCS fakeserver.cpp)

add_library(kpoptest6 STATIC ${kpoptest_SRCS})
if(COMPILE_WITH_UNITY_CMAKE_SUPPORT)
    set_target_properties(
        kpoptest6
        PROPERTIES
            UNITY_BUILD
                ON
    )
endif()
generate_export_header(kpoptest6)
add_library(KF6::kpoptest ALIAS kpoptest6)
target_include_directories(kpoptest6 PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(
    kpoptest6
    KF6POP
    Qt::Test
    Qt::Network
    Qt::Core
    KF6::CoreAddons
    KF6::I18n
)
