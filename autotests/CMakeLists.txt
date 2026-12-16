# SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>
# SPDX-License-Identifier: BSD-3-Clause
kde_enable_exceptions()

include(ECMMarkAsTest)

add_subdirectory(kpoptest)

add_definitions(-DTRANSLATION_DOMAIN=\"libkpop6test\")

macro(KPOP_UNIT_TESTS)
    foreach(_testname ${ARGN})
        add_executable(${_testname} ${_testname}.cpp)
        add_test(NAME ${_testname} COMMAND ${_testname})
        ecm_mark_as_test(${_testname})
        target_link_libraries(
            ${_testname}
            KF6POP
            Qt::Test
            kpoptest6
            Qt::Network
            KF6::CoreAddons
            KF6::I18n
            KF6::Mime
        )
        set_target_properties(
            ${_testname}
            PROPERTIES
                COMPILE_FLAGS
                    -DTEST_DATA="\\"${CMAKE_CURRENT_SOURCE_DIR}\\""
        )
        set_tests_properties(
            ${_testname}
            PROPERTIES
                RUN_SERIAL
                    TRUE
        )
    endforeach()
endmacro()

########### automated tests ###############

kpop_unit_tests(
  fakeservertest
  loginjobtest
  listjobtest
  uidlistjobtest
  fetchjobtest
  deletejobtest
  quitjobtest
)
