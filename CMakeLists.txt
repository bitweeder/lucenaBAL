#[[#############################################################################

    Lucena Build Abstraction Library
    “CMakeLists.txt”
    Copyright © 2018-2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	Library usage example:

	-----
		project("lbalTest")

		find_package(lucenaBAL CONFIG REQUIRED)

		add_executable(${PROJECT_NAME} src/main.cpp)
		target_link_libraries(${PROJECT_NAME} lucenaBAL::lucenaBAL)
	-----

##############################################################################]]


#[[#############################################################################
    initialization
#]]

# This minimum is for
#	- correct cross-compilation for all Apple OS’s (3.14)
#	- correct Xcode project generation (3.15)
# - minimum for `cxx_std_26` support in MSVC (3.30)
cmake_minimum_required (VERSION 3.30...4.3.2)


# Versioning; propagates to headers. CI updates it (see the file).
include ("${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/lbalVersion.cmake")

if (${PROJECT_VERSION_TWEAK})
	set (LBAL_PROXY_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.${PROJECT_VERSION_TWEAK})
else()
	set (LBAL_PROXY_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH})
endif()


# The optimization levels of Lucena’s shared Xcode configuration files replace
# CMake’s per-configuration defaults, for every generator; see the file. Only
# when lucenaBAL is the top-level project, and not if the user names an
# override of their own.
if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	foreach (LBAL_lang IN ITEMS C CXX)
		if (NOT DEFINED CMAKE_USER_MAKE_RULES_OVERRIDE
				AND NOT DEFINED CMAKE_USER_MAKE_RULES_OVERRIDE_${LBAL_lang})
			set (CMAKE_USER_MAKE_RULES_OVERRIDE_${LBAL_lang}
				"${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/LucenaFlagOverrides.cmake")
		endif ()
	endforeach ()
endif ()


project ("lucenaBAL"
	VERSION ${LBAL_PROXY_VERSION}
	DESCRIPTION
		"Lucena Build Abstraction Library for C++ - compiler, library, and build platform feature detection"
	HOMEPAGE_URL
		"https://github.com/bitweeder/lucenaBAL"
	LANGUAGES CXX)

# The shared CMake modules (lucenaWorkflows); see the file.
include ("${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/LucenaBootstrap.cmake")

# The settings of the hand-made Xcode project in `tools/proj/Xcode`, for every
# target that builds code, on every platform and with every generator; see the
# files.
include ("${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/LucenaTargetDefaults.cmake")
include ("${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/lbalTargets.cmake")

# Rejects in-source builds, and sets the project-wide defaults: C++26 (left
# unset for MSVC-style front ends, MSVC and clang-cl, since the `lucenaBAL`
# interface gives them `/std:c++latest`, and a CMake with no C++26 mode for
# MSVC would turn the default into `/std:c++23`, which `/std:c++latest` then
# overrides with warning D9025), no extensions, hidden symbols, and no module
# scanning for lucenaBAL’s own targets (with it, clang-cl also builds the MSVC
# STL’s `std` module, with hundreds of warnings).
include (LucenaProject)
lucena_project_defaults (CXX_STANDARD 26 MSVC_LATEST)

# Regenerates `lbalGenerated.hpp` from `lbalVersion.cmake`, if it changed.
include (LucenaVersion)
lucena_generate_files ("${PROJECT_SOURCE_DIR}")


#[[#############################################################################
    option setup
#]]

include (CTest)
include (CMakeDependentOption)

option (
	LBAL_BUILD_DOCS
	"Build documentation"
	OFF)

cmake_dependent_option (
	LBAL_BUILD_FALSE_POSITIVE_TESTS
	"Build optional tests that check feature tokens for false positives"
	OFF
	"BUILD_TESTING"
	OFF)

set (
	LBAL_FALSE_POSITIVE_TEST_STANDARDS
	"latest"
	CACHE STRING
	"C++ Standard modes in which to build the false-positive tests: numbers (17 or later) and/or `latest`, the newest the compiler supports")

cmake_dependent_option (
	LBAL_BUILD_FALSE_NEGATIVE_TESTS
	"Build optional tests that check feature tokens for false negatives"
	OFF
	"BUILD_TESTING"
	OFF)

set (
	LBAL_FALSE_NEGATIVE_TEST_STANDARDS
	"latest"
	CACHE STRING
	"C++ Standard modes in which to build the false-negative tests: numbers (17 or later) and/or `latest`, the newest the compiler supports")

option (
	LBAL_FALSE_NEGATIVE_BATCH
	"Run the false-negative tests' configure-time compiles as one parallel build per mode (Makefile and Ninja generators only)"
	ON)

cmake_dependent_option (
	LBAL_BUILD_ALL_FEATURE_TESTS
	"Build both the false-positive and the false-negative tests"
	OFF
	"BUILD_TESTING"
	OFF)

option (
	LBAL_CONFIG_DISABLE_PEDANTIC_WARNINGS
	"Control whether to generate warnings from the Library when anything unusual happens"
	OFF)

if (LBAL_CONFIG_DISABLE_PEDANTIC_WARNINGS)
	# By default, `LBAL_CONFIG_enable_pedantic_warnings` is set to `1`.
	add_compile_definitions(LBAL_CONFIG_enable_pedantic_warnings=0)
endif()

option (
	LBAL_CONFIG_TREAT_UNCERTAINTY_AS_FAILURE
	"Control whether an uncertain result during feature detection should be treated as unavailability. BE WARY OF CHANGING THIS!"
	OFF)

if (LBAL_CONFIG_TREAT_UNCERTAINTY_AS_FAILURE)
	# By default, `LBAL_CONFIG_treat_uncertainty_as_failure` is set to `0`.
	add_compile_definitions(LBAL_CONFIG_treat_uncertainty_as_failure=1)
endif()

# `CMAKE_SYSTEM_NAME` is expected to be set correctly somewhere, e.g., as a
# command line option when cross-compiling. Note that as of CMake 3.14, the
# various Apple OS’s can be targeted individually, so the full list of
# recognized and supported names is {"Darwin", "iOS", "tvOS", "watchOS",
# "Windows", "Linux", "FreeBSD", "NetBSD", "OpenBSD"}.


#[[#############################################################################
    set up targets
#]]

add_library (
	${PROJECT_NAME}
	INTERFACE)

# Alias to allow the library to be used with add_subdirectory.
add_library (
	${PROJECT_NAME}::${PROJECT_NAME}
	ALIAS
		${PROJECT_NAME})

# The include root, so clients write `#include <lucenaBAL/lucenaBAL.hpp>`;
# the headers include each other the same way.
target_include_directories(
  ${PROJECT_NAME}
  INTERFACE $<BUILD_INTERFACE:${${PROJECT_NAME}_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

# The installed package is the same for every platform and compiler, so
# anything that depends on them is a generator expression, evaluated in the
# consuming project, or is set by `lucenaBALConfig.cmake` there (the platform
# definitions; see `lucena_install_package` below).
#
# SEEME (bitweeder) MSVC does not yet support `cxx_std_26`, so MSVC-style
# front ends (MSVC and clang-cl) get `/std:c++latest` instead.
target_compile_options(
  ${PROJECT_NAME}
  INTERFACE
    $<${LUCENA_MSVC_FRONTEND}:/std:c++latest>)

target_compile_features(
  ${PROJECT_NAME}
  INTERFACE
    $<$<NOT:${LUCENA_MSVC_FRONTEND}>:cxx_std_26>)

# Customized packaging boilerplate. A consumer that sets the target property
# `LBAL_PACKAGING_OVERRIDE` supplies its own identity (product, signature,
# prefix and description) instead, as `lbalTest` does; defining a macro twice
# with different values would warn. The build number is the version’s tweak,
# or `0` without one.
if (PROJECT_VERSION_TWEAK)
	set (LBAL_PACKAGING_BUILD "${PROJECT_VERSION_TWEAK}")
else ()
	set (LBAL_PACKAGING_BUILD 0)
endif ()

set (LBAL_PACKAGING_IDENTITY "$<NOT:$<BOOL:$<TARGET_PROPERTY:LBAL_PACKAGING_OVERRIDE>>>")

target_compile_definitions (
	${PROJECT_NAME}
	INTERFACE
		"$<${LBAL_PACKAGING_IDENTITY}:LBAL_PACKAGING_PRODUCT_IDENTIFIER=\"${CMAKE_PROJECT_NAME}\">"
		"$<${LBAL_PACKAGING_IDENTITY}:LBAL_PACKAGING_SIGNATURE=\"lbal\">"
		LBAL_PACKAGING_COPYRIGHT_HOLDER="Lucena"
		LBAL_PACKAGING_COPYRIGHT_DATE="2019-2026"
		LBAL_PACKAGING_PRODUCT_DOMAIN="com.lucena"
		"$<${LBAL_PACKAGING_IDENTITY}:LBAL_PACKAGING_PREFIX=\"lbal\">"
		"$<${LBAL_PACKAGING_IDENTITY}:LBAL_PACKAGING_DESCRIPTION=\"${CMAKE_PROJECT_DESCRIPTION}\">"
		LBAL_PACKAGING_BUILD="${LBAL_PACKAGING_BUILD}"
		LBAL_PACKAGING_VERSION="${PROJECT_VERSION}"
		$<$<CONFIG:DEBUG>:LBAL_CONFIG_debug=1>
)

# Global linting
#
# Helpful for when you don’t have IDE or commit prehook support, or
# bulk-reformat from your preferred setup to the canonical one before pushing.
# `format` reformats in place; `format-dry` shows a diff and fails if anything
# needs formatting. `GLOB_RECURSE` applies each pattern to its directory and
# every subdirectory, so these also pick up `details/fragments/`,
# `tests/fragments/` and `tests/probes/`. Files used for diff comparisons are
# never formatted, so they must be maintained separately.
#
# FIXME (bitweeder) Download `.clang-format` from `CLANG_FORMAT_URL` once the
# Styleguide publishes.
set(
	CLANG_FORMAT_URL
		"https://github.com/bitweeder/Styleguides/blob/develop/.clang-format"
	CACHE STRING
	"Upstream URL for the .clang-format config; set to empty to skip download"
)

include (LucenaFormat)

lucena_add_format_targets (
	PATTERNS
		examples/*.cpp
		examples/*.hpp
		include/*.hpp
		include/*.inc
		tests/*.cpp
		tests/*.hpp
		tests/*.inc
)


#[[#############################################################################
    install and package

	The install tree is the distributable package: the headers (`*.hpp` and
	`*.inc` only, so stray files such as `.DS_Store` stay out), the CMake
	package files in `share/lucenaBAL/cmake`, and the license, which the NCSA
	license requires binary distributions to carry. It’s the same for every
	platform: the version file is architecture independent, and the platform
	definitions (`LBAL_TARGET_OS_*`, `LBAL_PACKAGING_API`) are added in the
	build tree as `$<BUILD_INTERFACE:…>` and by `lucenaBALConfig.cmake` in the
	consumer’s own configure, from `LucenaTargetPlatform.cmake`, installed
	beside it. It must never pick up test components (`LucenaGoogleTest`
	turns off `INSTALL_GTEST`); the `lbalInstall.FindPackage` test checks the
	installed file list.

	`cpack` packs it as `lucenaBAL-<version>.tar.xz` and `.zip`, named without
	a platform. Configure with `-DBUILD_TESTING=OFF` to skip fetching
	GoogleTest; a test build packs the same files. Source bundles aren’t made
	here: GitHub generates them from the tagged sources.

	This comes before the subdirectories: `tests/lbalFalseNegative.cmake` reads
	the target’s definitions, platform included, at configure time.
#]]

include (LucenaPackage)

lucena_install_package (
	KIND HEADER_ONLY
	TARGETS ${PROJECT_NAME}
	HEADERS include/${PROJECT_NAME}
	HEADER_PATTERNS "*.hpp" "*.inc"
	PLATFORM_PREFIX LBAL
	VENDOR "Lucena"
)


#[[#############################################################################
    subdirectories
#]]

# The repository’s files, listed in the Xcode project’s navigator.
lbal_add_ide_sources ()

if (${BUILD_TESTING})
  add_subdirectory (tests)
  # The documented examples, built and run as tests so they keep working.
  add_subdirectory (examples)
endif()

if (${LBAL_BUILD_DOCS})
  add_subdirectory (docs)
endif()
