# SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>
# SPDX-License-Identifier: BSD-3-Clause
add_library(KF6POP)
add_library(KF6::POP ALIAS KF6POP)
add_definitions(-DTRANSLATION_DOMAIN=\"libkpop6\")

generate_export_header(KF6POP BASE_NAME kpop)

ecm_qt_declare_logging_category(KF6POP HEADER kpop_debug.h
        IDENTIFIER KPOP_LOG CATEGORY_NAME org.kde.pim.kpop
        DESCRIPTION "kpop (kpop)" EXPORT kpop
)

install(TARGETS KF6POP EXPORT KF6POPTargets ${KDE_INSTALL_TARGETS_DEFAULT_ARGS} COMPONENT Devel)

target_sources(
    KF6POP
    PRIVATE
        session.cpp
        uidlistjob.cpp
        basejob.cpp
        deletejob.cpp
        fetchjob.cpp
        listjob.cpp
        loginjob.cpp
        messageinfo.cpp
        pop3protocol.cpp
        quitjob.cpp
        basejob.h
        basejob_p.h
        deletejob.h
        fetchjob.h
        listjob.h
        loginjob.h
        messageinfo.h
        pop3protocol_p.h
        pop3errors.h
        quitjob.h
        result_p.h
        session.h
        session_p.h
        sessionuiproxy.h
        uidlistjob.h
)

ecm_generate_headers(KPOP_CamelCase_HEADERS
        HEADER_NAMES
        BaseJob
        DeleteJob
        FetchJob
        ListJob
        LoginJob
        Pop3Errors
        MessageInfo
        QuitJob
        Session
        SessionUiProxy
        UidListJob
        PREFIX KPOP

        REQUIRED_HEADERS KPOP_HEADERS
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/kpop_export.h
        ${KPOP_HEADERS}
    DESTINATION ${KDE_INSTALL_INCLUDEDIR}/KF6/KPOP/kpop
    COMPONENT Devel
)

install(FILES ${KPOP_CamelCase_HEADERS} DESTINATION ${KDE_INSTALL_INCLUDEDIR}/KF6/KPOP/KPOP COMPONENT Devel)

target_include_directories(KF6POP INTERFACE "$<INSTALL_INTERFACE:${KDE_INSTALL_INCLUDEDIR}/KF6/KPOP>")

target_link_libraries(
    KF6POP
    PUBLIC
        KF6::CoreAddons # for KJob
        KF6::Mime
    PRIVATE
        Qt6::Network
        KF6::I18n
        Sasl2::Sasl2
)

set_target_properties(
    KF6POP
    PROPERTIES
        VERSION
            ${KPOP_VERSION}
        SOVERSION
            ${KPOP_SOVERSION}
        EXPORT_NAME
            POP
)

ecm_add_installed_library_check(KF6POP
    PACKAGE_NAME "KF6POP"
    PACKAGE_TARGET_NAMESPACE "KF6::"
    QT_STRICT_MODE_LEVEL 6.12
)

ecm_installed_library_check_include_strings(KF6POP
    HEADERS ${KPOP_CamelCase_HEADERS}
    PREFIX KPOP
)

ecm_generate_qdoc(KF6POP kpop.qdocconf)
