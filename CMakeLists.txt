# SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>
# SPDX-License-Identifier: BSD-3-Clause
cmake_minimum_required(VERSION 3.30)

set(KF_VERSION "6.34.0") # handled by release scripts
set(KF_DEP_VERSION "6.33.0") # handled by release scripts
project(KPOP VERSION ${KF_VERSION})

include(FeatureSummary)
find_package(ECM 6.33.0 NO_MODULE)
set_package_properties(
    ECM
    PROPERTIES
        TYPE
            REQUIRED
        DESCRIPTION
            "Extra CMake Modules."
        URL
            "https://commits.kde.org/extra-cmake-modules"
)
feature_summary(WHAT REQUIRED_PACKAGES_NOT_FOUND FATAL_ON_MISSING_REQUIRED_PACKAGES)

list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDEFrameworkCompilerSettings NO_POLICY_SCOPE)
include(KDECMakeSettings)
include(KDEGitCommitHooks)
include(ECMGenerateQDoc)

include(ECMGenerateExportHeader)
include(ECMGeneratePkgConfigFile)

include(ECMSetupVersion)
include(ECMGenerateHeaders)
include(ECMQtDeclareLoggingCategory)
include(ECMDeprecationSettings)

include(ECMInstalledLibraryCheck)

set(REQUIRED_QT_VERSION 6.10.0)
find_package(Sasl2 REQUIRED)
find_package(Qt6Core ${REQUIRED_QT_VERSION} REQUIRED NO_MODULE)
find_package(Qt6 ${REQUIRED_QT_VERSION} REQUIRED COMPONENTS Network)
find_package(KF6CoreAddons ${KF_DEP_VERSION} CONFIG REQUIRED)
find_package(KF6I18n ${KF_DEP_VERSION} CONFIG REQUIRED)
find_package(KF6Mime ${KF_DEP_VERSION} CONFIG REQUIRED)

find_package(PkgConfig REQUIRED)
pkg_check_modules(Libpsl REQUIRED IMPORTED_TARGET libpsl)

set(EXCLUDE_DEPRECATED_BEFORE_AND_AT
    0
    CACHE STRING
    "Control the range of deprecated API excluded from the build [default=0]."
)

ecm_set_disabled_deprecation_versions(
        QT 6.12.0
        KF 6.33.0
)

ecm_setup_version(PROJECT
        VARIABLE_PREFIX KPOP
        VERSION_HEADER "${CMAKE_CURRENT_BINARY_DIR}/src/kpop_version.h"
        PACKAGE_VERSION_FILE "${CMAKE_CURRENT_BINARY_DIR}/KF6POPConfigVersion.cmake"
        SOVERSION 6
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/src/kpop_version.h"
    DESTINATION "${KDE_INSTALL_INCLUDEDIR}/KF6/KPOP/"
    COMPONENT Devel
)

ki18n_install(po)

add_subdirectory(src)

if(BUILD_TESTING)
    find_package(Qt6 ${REQUIRED_QT_VERSION} CONFIG REQUIRED Test)
    add_subdirectory(autotests)
endif()

include(ECMFeatureSummary)

kde_configure_git_pre_commit_hook(CHECKS CLANG_FORMAT)

set(CMAKECONFIG_INSTALL_DIR "${KDE_INSTALL_CMAKEPACKAGEDIR}/KF6POP")

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/KF6POPConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/KF6POPConfigVersion.cmake"
    DESTINATION "${CMAKECONFIG_INSTALL_DIR}"
    COMPONENT Devel
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/KF6POPConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/KF6POPConfig.cmake"
    INSTALL_DESTINATION ${CMAKECONFIG_INSTALL_DIR}
)

ecm_feature_summary(WHAT ALL FATAL_ON_MISSING_REQUIRED_PACKAGES)

install(EXPORT KF6POPTargets DESTINATION "${CMAKECONFIG_INSTALL_DIR}" FILE KF6POPTargets.cmake NAMESPACE KF6::)
