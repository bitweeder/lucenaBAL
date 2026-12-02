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


# Forbid poisoning the source tree, ’cuz we’re authoritarian that way. Note,
# though, that CMake will have already left a few droppings at this point, so
# maintaining a clean source directory in the face of a determined user is
# probably a hopeless endeavor.
#
# SEEME - bitweeder
# Consider adding some entries to `.gitignore` to avoid polluting
# future commits.
if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
	message (FATAL_ERROR "FATAL: In-source builds are not allowed. "
		"You must create a separate directory for build files.")
endif()


# Versioning; propagates to headers. CI updates it (see the file).
include ("${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/lbalVersion.cmake")

if (${PROJECT_VERSION_TWEAK})
	set (LBAL_PROXY_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.${PROJECT_VERSION_TWEAK})
else()
	set (LBAL_PROXY_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH})
endif()


project ("lucenaBAL"
	VERSION ${LBAL_PROXY_VERSION}
	DESCRIPTION
		"Lucena Build Abstraction Library for C++ - compiler, library, and build platform feature detection"
	HOMEPAGE_URL
		"https://github.com/bitweeder/lucenaBAL"
	LANGUAGES CXX)

# Define a short name for use with ancillary projects.
set (LBAL_PROJECT_PREFIX "lbal")

# Simplify finding our internal CMake tools.
set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake")


# Generate the version header, if necessary, so that it is up-to-date.
include (lbalGeneratedHeader)
lbal_generate_version_header ("${PROJECT_SOURCE_DIR}")

set(
	CLANG_FORMAT_URL
		"https://github.com/bitweeder/Styleguides/blob/develop/.clang-format"
	CACHE STRING
	"Upstream URL for the .clang-format config; set to empty to skip download"
)

set(
	CLANG_FORMAT_CONFIG
		"${PROJECT_SOURCE_DIR}/.clang-format"
	CACHE FILEPATH
	"Path to the .clang-format config; if CLANG_FORMAT_URL is set, this file may be overwritten"
)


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
    global configuration
#]]

# Symbol visibility defaults; note that the source code overrides these, as
# necessary.
set (CMAKE_CXX_VISIBILITY_PRESET hidden)
set (CMAKE_VISIBILITY_INLINES_HIDDEN 1)

# Request the latest available C++ Standard. CMake doesn’t offer a “latest”
# option, so we manually specify the latest Standard understood by our minimum
# required CMake version. Setting `CMAKE_CXX_STANDARD_REQUIRED` to `OFF` allows
# us to fall back gracefully, while `CMAKE_CXX_EXTENSIONS OFF` prevents us from
# unintentionally relying on compiler-specific behaviors. The latter may be
# undesirable from a user perspective, but it can be overridden.
#
# SEEME - bitweeder
# Setting the target Standard directly is discouraged by CMake, which prefers
# listing out individual language features required by the code. This is a bit
# silly as it creates too much coupling. Attempting to get by with proxies,
# e.g., picking one or two representative features of a desired Standard, is
# brittle. Unfortunately, a feature laundry list is what CMake expects in order
# to provide the best, most predictable compilation outcomes. Additionally,
# `CXX_STANDARD` appears to be completely useless for its intended purpose
# since it’s viewed as an unenforced suggestion, e.g., under MSVC, requiring us
# to invoke explicit workarounds that don’t have a fully equivalent effect. All
# that said, we, we set the global values here, anyway, as a clear declaration
# of intent.
#
# MSVC-style front ends (MSVC and clang-cl) are left alone: the `lucenaBAL`
# interface gives them `/std:c++latest`, and a CMake that has no C++26 mode for
# MSVC would turn this default into `/std:c++23`, which `/std:c++latest` then
# overrides (warning D9025).
if(NOT "${CMAKE_CXX_STANDARD}"
		AND NOT CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
	set(CMAKE_CXX_STANDARD 26)
endif()

if(NOT "${CMAKE_CXX_STANDARD_REQUIRED}")
	set (CMAKE_CXX_STANDARD_REQUIRED OFF)
endif()

if(NOT "${CMAKE_CXX_EXTENSIONS}")
	set(CMAKE_CXX_EXTENSIONS OFF)
endif()


#[[#############################################################################
    set up targets
#]]

# Define standard directory locations; applies to Windows, as well.
include (GNUInstallDirs)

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
# consuming project, or is set by `lucenaBALConfig.cmake` there (see
# `tools/cmake/lbalTargetPlatform.cmake`).
#
# SEEME (bitweeder) MSVC does not yet support `cxx_std_26`, so MSVC-style
# front ends (MSVC and clang-cl) get `/std:c++latest` instead.
set (LBAL_MSVC_FRONTEND "$<STREQUAL:$<CXX_COMPILER_FRONTEND_VARIANT>,MSVC>")

target_compile_options(
  ${PROJECT_NAME}
  INTERFACE
    $<${LBAL_MSVC_FRONTEND}:/std:c++latest>)

target_compile_features(
  ${PROJECT_NAME}
  INTERFACE
    $<$<NOT:${LBAL_MSVC_FRONTEND}>:cxx_std_26>)

# Customized packaging boilerplate
target_compile_definitions (
	${PROJECT_NAME}
	INTERFACE
		LBAL_PACKAGING_PRODUCT_IDENTIFIER="${CMAKE_PROJECT_NAME}"
		LBAL_PACKAGING_SIGNATURE="lbal"
		LBAL_PACKAGING_COPYRIGHT_HOLDER="Lucena"
		LBAL_PACKAGING_COPYRIGHT_DATE="2019-2026"
		LBAL_PACKAGING_PRODUCT_DOMAIN="com.lucena"
		LBAL_PACKAGING_PREFIX="lbal"
		LBAL_PACKAGING_DESCRIPTION="${CMAKE_PROJECT_DESCRIPTION}"
		LBAL_PACKAGING_BUILD="${PROJECT_VERSION_TWEAK}"
		LBAL_PACKAGING_VERSION="${PROJECT_VERSION}"
		$<$<CONFIG:DEBUG>:LBAL_CONFIG_debug=1>
)

# The target platform (`LBAL_TARGET_OS_*` and `LBAL_PACKAGING_API`), for the
# build tree only; installed copies get it from `lucenaBALConfig.cmake`.
include (${PROJECT_SOURCE_DIR}/tools/cmake/lbalTargetPlatform.cmake)
lbal_target_platform (${PROJECT_NAME} BUILD_INTERFACE)

# Global linting
#
# Helpful for when you don’t have IDE or commit prehook support, or 
# bulk-reformat from your preferred setup to the canonical one before pushing.

# SEEME (bitweeder) Kept in a variable since different projects tend to want
# different versions of the `clang-format` executable; this version isn’t
# picky, but we should probably pin to a user-supplied version.
find_program(
	CLANG_FORMAT_EXE
	NAMES clang-format
)

if(CLANG_FORMAT_EXE)
	# Pull down the latest `.clang-format` config if we have an upstream source
	#
	# FIXME (bitweeder) Disabled until the config stabilizes and the Styleguide 
	# publishes.
	# if(CLANG_FORMAT_URL)
	# 	file(
	# 			DOWNLOAD 
	# 				"${CLANG_FORMAT_URL}" 
	# 				"${CLANG_FORMAT_CONFIG}"
	# 			STATUS CONFIG_DOWNLOAD_STATUS
	# 			TIMEOUT 10
	# 	)
	# endif())

	# list(GET CONFIG_DOWNLOAD_STATUS 0 STATUS_CODE)
	# if(NOT STATUS_CODE EQUAL 0)
	# 		message(ERROR "Failed to download .clang-format.")
	# endif()

	# Collect (almost) _all_ source and header files; this should not be used for
	# non-linting purposes as it’s semantically indiscriminate.
	#
	# SEEME
	# Note that files used for diff comparisons will not be formatted, so they
	# must be separately maintained.
	#
	# `GLOB_RECURSE` applies each pattern to its directory and every
	# subdirectory, so these also pick up `details/fragments/`,
	# `tests/fragments/` and `tests/probes/`.
	file(
		GLOB_RECURSE
		ALL_LINTABLE_FILES
		CONFIGURE_DEPENDS
			examples/*.cpp
			examples/*.hpp
			include/*.hpp
			include/*.inc
			tests/*.cpp
			tests/*.hpp
			tests/*.inc
	)

	# The file list goes in a file so long lists don’t hit command-line limits;
	# `tools/cmake/lbalFormat.cmake` checks its inputs and reports failures.
	if(ALL_LINTABLE_FILES)
		list(JOIN ALL_LINTABLE_FILES "\n" LBAL_LINTABLE_FILES_TEXT)
		file(
			CONFIGURE
				OUTPUT "${CMAKE_BINARY_DIR}/lbalLintableFiles.txt"
				CONTENT "${LBAL_LINTABLE_FILES_TEXT}\n"
		)

		# Optional; `format-dry` shows a diff per file when it’s available.
		find_program(LBAL_DIFF_EXE NAMES diff)
		mark_as_advanced(LBAL_DIFF_EXE)

		set(
			LBAL_FORMAT_ARGS
				-DLBAL_CLANG_FORMAT=${CLANG_FORMAT_EXE}
				-DLBAL_CLANG_FORMAT_CONFIG=${CLANG_FORMAT_CONFIG}
				-DLBAL_FORMAT_FILE_LIST=${CMAKE_BINARY_DIR}/lbalLintableFiles.txt
				-DLBAL_FORMAT_WORK_DIR=${CMAKE_BINARY_DIR}/lbalFormat
				-DLBAL_DIFF=$<$<BOOL:${LBAL_DIFF_EXE}>:${LBAL_DIFF_EXE}>
		)

		add_custom_target(
			format
			COMMAND ${CMAKE_COMMAND} ${LBAL_FORMAT_ARGS} -DLBAL_FORMAT_MODE=format
				-P ${PROJECT_SOURCE_DIR}/tools/cmake/lbalFormat.cmake
			VERBATIM
			COMMENT "Run clang-format on all lintable files"
		)

		# Fails if any file isn’t formatted.
		add_custom_target(
			format-dry
			COMMAND ${CMAKE_COMMAND} ${LBAL_FORMAT_ARGS} -DLBAL_FORMAT_MODE=check
				-P ${PROJECT_SOURCE_DIR}/tools/cmake/lbalFormat.cmake
			VERBATIM
			COMMENT "Dry-run clang-format on all lintable files"
		)
	endif()
endif()

#[[#############################################################################
    install targets

	The install tree is the distributable package: the headers, the CMake
	package files and the license, the same for every platform. It must never
	pick up test components (see `INSTALL_GTEST` in `tests/CMakeLists.txt`);
	the `lbalInstall.FindPackage` test checks the installed file list.
#]]

# An interface library has no artifacts; INSTALL_INTERFACE gives its include
# directory.
install (
	TARGETS
		${PROJECT_NAME}
	EXPORT
		${PROJECT_NAME}_Targets
)

# Only the headers and their fragments: the source tree can hold other files
# (`.DS_Store` and the like) that don’t belong in the package.
install (
	DIRECTORY
		${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME}
	DESTINATION
		${CMAKE_INSTALL_INCLUDEDIR}
	FILES_MATCHING
		PATTERN "*.hpp"
		PATTERN "*.inc"
)

# The NCSA license requires binary distributions to carry the notice.
install (
	FILES
		${PROJECT_SOURCE_DIR}/LICENSE.md
	DESTINATION
		${CMAKE_INSTALL_DOCDIR}
)


#[[#############################################################################
    package configuration

	`find_package(lucenaBAL CONFIG)` finds these in
	`<prefix>/share/lucenaBAL/cmake`. The version file is architecture
	independent, since the library is header-only.
#]]

include (CMakePackageConfigHelpers)

set (LBAL_PACKAGE_DIR "${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME}/cmake")

write_basic_package_version_file (
	"${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
	VERSION ${PROJECT_VERSION}
	COMPATIBILITY SameMajorVersion
	ARCH_INDEPENDENT)

configure_package_config_file (
	"${PROJECT_SOURCE_DIR}/tools/cmake/${PROJECT_NAME}Config.cmake.in"
	"${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
	INSTALL_DESTINATION
		${LBAL_PACKAGE_DIR}
)

install (
	EXPORT
		${PROJECT_NAME}_Targets
	FILE
		${PROJECT_NAME}Targets.cmake
	NAMESPACE
		${PROJECT_NAME}::
	DESTINATION
		${LBAL_PACKAGE_DIR}
)

install (
	FILES
		"${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
		"${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
		"${PROJECT_SOURCE_DIR}/tools/cmake/lbalTargetPlatform.cmake"
	DESTINATION
		${LBAL_PACKAGE_DIR}
)


#[[#############################################################################
    subdirectories
#]]

# Nothing here uses C++ modules, so the tests and examples don’t scan for them.
# With scanning on, CMake’s Ninja generator runs a dependency scan for every
# source and, with toolchains that support `import std`, can build the
# Standard Library’s module for targets that don’t use it (clang-cl warns
# about its `std.ixx` hundreds of times). This only affects lucenaBAL’s own
# targets; nothing about it is exported.
set (CMAKE_CXX_SCAN_FOR_MODULES OFF)

if (${BUILD_TESTING})
  add_subdirectory (tests)
  # The documented examples, built and run as tests so they keep working.
  add_subdirectory (examples)
endif()

if (${LBAL_BUILD_DOCS})
  add_subdirectory (docs)
endif()


#[[#############################################################################
    packaging

	`cpack` makes the one distributable package from the install tree: a
	`.tar.xz` and a `.zip` with the same contents, named without a platform,
	since the package is the same everywhere. Configure with
	`-DBUILD_TESTING=OFF` to skip fetching GoogleTest; a test build packs the
	same files. Source bundles aren’t made here: GitHub generates them from
	the tagged sources.
#]]

set (CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set (CPACK_PACKAGE_VENDOR "Lucena")
set (CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set (CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set (CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}")
set (CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/LICENSE.md")
set (CPACK_GENERATOR "TXZ;ZIP")
set (CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)
set (CPACK_SOURCE_GENERATOR "")
set (CPACK_VERBATIM_VARIABLES ON)

include (CPack)
