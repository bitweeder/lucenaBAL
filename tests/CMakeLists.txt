#[[#############################################################################

  Lucena Build Abstraction Library
  “lbalTest/CMakeLists.txt”
  Copyright © 2018-2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

	This script expects to be called by the lucenaBAL root script; in particular, 
	values for various properties are assumed to have been previously set.

##############################################################################]]


#[[#############################################################################
  initialization
#]]

# This minimum is for
#   - FetchContent (3.11)
#   - CONFIGURE_DEPENDS for usable globs (3.12)
#   - improved FetchContent handling (3.14))
#   - correct Xcode project generation (3.15)
#   - minimum for `cxx_std_26` support in MSVC (3.30)
cmake_minimum_required (VERSION 3.30...4.3.2)


#[[#############################################################################
  configuration
#]]

include (FetchContent)

FetchContent_Declare (
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
)

# For Windows: Prevent overriding the parent project’s compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# GoogleTest is only for the tests: keep it out of `cmake --install` and so
# out of the package, which its own `INSTALL_GTEST` would otherwise add.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

# For macOS: build fat binaries; this is only done for re-usability with non-
# CMake project tooling.
# set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64" CACHE INTERNAL "" FORCE)

FetchContent_MakeAvailable(googletest)

# GoogleTest’s targets pass `cxx_std_17` on to their users. With MSVC-style
# front ends (MSVC and clang-cl), CMake turns that into `/std:c++17` (MSVC’s
# default mode is C++14), while the `lucenaBAL` interface adds
# `/std:c++latest`, which CMake can’t express as a standard and so can’t merge
# with it: `lbalTest` would get both (warning D9025). Every target here that
# uses GoogleTest chooses its own mode, either from `lucenaBAL` or from
# `CXX_STANDARD`, so the propagated requirement isn’t needed. GoogleTest itself
# still builds at C++17, from its own `COMPILE_FEATURES`.
if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
	foreach (LBAL_gtest_target IN ITEMS gtest gtest_main gmock gmock_main)
		if (TARGET ${LBAL_gtest_target})
			set_property (
				TARGET ${LBAL_gtest_target} PROPERTY INTERFACE_COMPILE_FEATURES ""
			)
		endif ()
	endforeach ()
endif ()


#[[#############################################################################
  set up targets
#]]

include (GoogleTest)

add_executable (lbalTest)

target_sources (
	lbalTest
    PRIVATE
      lbalFeatureTest.cpp
      lbalFormattingTest.cpp
)

target_include_directories (
	lbalTest
    PRIVATE
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
		$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
)

# The language mode comes from the `lucenaBAL` interface (`cxx_std_26`, or
# `/std:c++latest` on MSVC); only the warning and conformance options are
# added here. Options key on the front end, not the compiler: clang-cl reports
# the `Clang` compiler ID but takes MSVC-style options, and reads `-Wall` as
# `-Weverything`.
target_compile_options (
  lbalTest
  PRIVATE
    $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/Zc:__cplusplus>
    $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/W4>
    # Sources are UTF-8; without this, MSVC reads them in the system code page.
    $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>
    $<$<AND:$<CXX_COMPILER_ID:GNU,Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-Wall>
    $<$<AND:$<CXX_COMPILER_ID:GNU,Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-pedantic>
)

target_compile_definitions (
	lbalTest
    PRIVATE
      LBAL_CONFIG_unit=1
)

target_link_libraries (
	lbalTest
    PUBLIC
      lucenaBAL
      gtest_main
)

gtest_discover_tests (lbalTest)

# Check the `LBAL_VIS_OVERLOADABLE_FUNC_*` scheme with a real shared library:
# a client can replace an exported function and still link to the rest; see
# `visibility/lbalVisibilityLib.hpp`. Everything goes in one output directory
# so the Windows DLL is found next to the executables.
set (LBALVIS_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/visibility)

add_library (lbalVisibilityLib SHARED visibility/lbalVisibilityLib.cpp)
target_compile_definitions (lbalVisibilityLib PRIVATE LBALVIS_BUILDING_LIB=1)
# Sources are UTF-8; without this, MSVC reads them in the system code page.
target_compile_options (
	lbalVisibilityLib
	PUBLIC
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>
)
target_link_libraries (lbalVisibilityLib PUBLIC lucenaBAL)
target_include_directories (
	lbalVisibilityLib
	PUBLIC
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)

foreach (LBALVIS_TEST IN ITEMS Replace NoReplace)
	add_executable (
		lbalVisibility${LBALVIS_TEST}
		visibility/lbalVisibility${LBALVIS_TEST}.cpp
	)
	target_link_libraries (lbalVisibility${LBALVIS_TEST} PRIVATE lbalVisibilityLib)

	add_test (
		NAME lbalVisibility.${LBALVIS_TEST}
		COMMAND lbalVisibility${LBALVIS_TEST}
	)
endforeach()

set_target_properties (
	lbalVisibilityLib lbalVisibilityReplace lbalVisibilityNoReplace
	PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY ${LBALVIS_OUTPUT_DIR}
		LIBRARY_OUTPUT_DIRECTORY ${LBALVIS_OUTPUT_DIR}
		ARCHIVE_OUTPUT_DIRECTORY ${LBALVIS_OUTPUT_DIR}
)

# Make sure every documented feature token has its test line and, for language
# tokens, its external-definition guard.
add_test (
	NAME lbalTokenCoverage
	COMMAND
		${CMAKE_COMMAND}
			-DLBAL_SOURCE_DIR=${PROJECT_SOURCE_DIR}
			-P ${CMAKE_CURRENT_LIST_DIR}/lbalTokenCoverage.cmake
)

# Install the build tree and build a `find_package` client against it with the
# same toolchain; the install must hold nothing but lucenaBAL’s own files. See
# `install/lbalInstallTest.cmake`.
#
# The client is configured afresh, so the toolchain settings that matter are
# handed over in an initial-cache script. The platform it should see comes from
# the same function the installed package uses, applied to a scratch target.
set (LBAL_INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/lbalInstall)
set (LBAL_INSTALL_CACHE "")

foreach (
	LBAL_var IN ITEMS
		CMAKE_CXX_COMPILER
		CMAKE_CXX_COMPILER_TARGET
		CMAKE_CXX_FLAGS
		CMAKE_EXE_LINKER_FLAGS
		CMAKE_CXX_STANDARD_LIBRARIES
		CMAKE_CXX_SCAN_FOR_MODULES
		CMAKE_MAKE_PROGRAM
		CMAKE_TOOLCHAIN_FILE
		CMAKE_SYSROOT
		CMAKE_OSX_SYSROOT
		CMAKE_OSX_DEPLOYMENT_TARGET
		CMAKE_OSX_ARCHITECTURES
		CMAKE_CROSSCOMPILING_EMULATOR
)
	if (DEFINED ${LBAL_var} AND NOT "${${LBAL_var}}" STREQUAL "")
		string (REPLACE "\\" "\\\\" LBAL_value "${${LBAL_var}}")
		string (REPLACE "\"" "\\\"" LBAL_value "${LBAL_value}")
		string (APPEND LBAL_INSTALL_CACHE
			"set (${LBAL_var} \"${LBAL_value}\" CACHE STRING \"\")\n")
	endif()
endforeach()

file (WRITE ${LBAL_INSTALL_DIR}/consumer-cache.cmake "${LBAL_INSTALL_CACHE}")

add_library (lbalInstallExpected INTERFACE)
lbal_target_platform (lbalInstallExpected PLAIN)
get_target_property (
	LBAL_EXPECTED_DEFS lbalInstallExpected INTERFACE_COMPILE_DEFINITIONS
)
string (
	REGEX MATCH "LBAL_PACKAGING_API=\"([^\"]*)\"" LBAL_match "${LBAL_EXPECTED_DEFS}"
)
set (LBAL_EXPECTED_API "${CMAKE_MATCH_1}")

add_test (
	NAME lbalInstall.FindPackage
	COMMAND
		${CMAKE_COMMAND}
			-DLBAL_BUILD_DIR=${PROJECT_BINARY_DIR}
			-DLBAL_CONFIG=$<CONFIG>
			-DLBAL_WORK_DIR=${LBAL_INSTALL_DIR}/$<CONFIG>
			"-DLBAL_ALLOWED_DIRS=${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}|${LBAL_PACKAGE_DIR}|${CMAKE_INSTALL_DOCDIR}"
			"-DLBAL_GENERATOR=${CMAKE_GENERATOR}"
			"-DLBAL_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
			"-DLBAL_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
			-DLBAL_CACHE_FILE=${LBAL_INSTALL_DIR}/consumer-cache.cmake
			"-DLBAL_EXPECTED_API=${LBAL_EXPECTED_API}"
			-DLBAL_CROSSCOMPILING=${CMAKE_CROSSCOMPILING}
			-P ${CMAKE_CURRENT_LIST_DIR}/install/lbalInstallTest.cmake
)


#[[#############################################################################
  optional feature-detection tests

  Two kinds of optional test check that feature tokens tell the truth:
    - false-positive tests (`LBAL_BUILD_FALSE_POSITIVE_TESTS`): a nonzero token
      must be backed by a working feature
    - false-negative tests (`LBAL_BUILD_FALSE_NEGATIVE_TESTS`): a token that is
      `0` must not be backed by a working feature; see
      `lbalFalseNegative.cmake`
  `LBAL_BUILD_ALL_FEATURE_TESTS` turns both on. Both reuse the same per-token
  probes: the gtest snippets in `fragments/lbalFalsePositiveTest-*.inc` and the
  compile-only probes in `probes/`.

  Each kind takes a list of Standard modes (numbers of 17 or later and/or
  `latest`, the newest Standard the compiler supports). For each mode, the
  false-positive tests build
    - `lbalFalsePositiveTest-cxx<NN>`: gtest soft probes, registered with the
      prefix `cxx<NN>.`
    - `lbalFalsePositiveProbes-cxx<NN>`: an object library of hard probes, one
      token per file; it’s never linked, so it only needs to compile. It’s
      excluded from the default build, so a hard false positive can’t stop the
      tests from building; build the `lbalFalsePositiveProbes` target instead.

  None of these targets link `lucenaBAL`, as its interface requires C++26; they
  take its include directories and definitions instead.
#]]

if (LBAL_BUILD_ALL_FEATURE_TESTS OR LBAL_BUILD_FALSE_POSITIVE_TESTS)
	set (LBAL_RUN_FALSE_POSITIVE_TESTS ON)
endif ()

if (LBAL_BUILD_ALL_FEATURE_TESTS OR LBAL_BUILD_FALSE_NEGATIVE_TESTS)
	set (LBAL_RUN_FALSE_NEGATIVE_TESTS ON)
endif ()

if (LBAL_RUN_FALSE_POSITIVE_TESTS OR LBAL_RUN_FALSE_NEGATIVE_TESTS)
	if (CMAKE_CROSSCOMPILING AND NOT CMAKE_CROSSCOMPILING_EMULATOR)
		message (WARNING "The feature-detection tests are enabled while cross-compiling without CMAKE_CROSSCOMPILING_EMULATOR, so their test executables can’t run here. Turn them off, or set an emulator.")
	endif ()

	# Resolve a list of Standard modes from the cache variable named by
	# `LBAL_list_var`: `latest` becomes the newest Standard the compiler is
	# known to support. Add new Standards to the front of the candidate list as
	# CMake learns them.
	function (lbal_resolve_standards LBAL_out_var LBAL_list_var)
		set (LBAL_resolved)

		foreach (LBAL_STD IN LISTS ${LBAL_list_var})
			if (LBAL_STD STREQUAL "latest")
				set (LBAL_STD)

				foreach (LBAL_CANDIDATE IN ITEMS 26 23 20 17)
					if ("cxx_std_${LBAL_CANDIDATE}" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
						set (LBAL_STD ${LBAL_CANDIDATE})
						break ()
					endif ()
				endforeach ()

				if (NOT LBAL_STD)
					message (FATAL_ERROR "${LBAL_list_var}: the compiler doesn’t support C++17, the minimum for GoogleTest")
				endif ()
			elseif (NOT LBAL_STD MATCHES "^[0-9]+$" OR LBAL_STD LESS 17)
				message (FATAL_ERROR "${LBAL_list_var}: `${LBAL_STD}` must be `latest` or a Standard of at least 17, the minimum for GoogleTest")
			endif ()

			list (APPEND LBAL_resolved ${LBAL_STD})
		endforeach ()

		list (REMOVE_DUPLICATES LBAL_resolved)
		set (${LBAL_out_var} ${LBAL_resolved} PARENT_SCOPE)
	endfunction ()

	# Strict options for code that must fail when a feature is only an
	# extension or an attribute is ignored. They’re plain lists, rather than
	# generator expressions, so `try_compile` can use them too.
	set (LBAL_PROBE_STRICT_OPTIONS)
	set (LBAL_PROBE_STRICT_DEFINITIONS LBAL_CONFIG_enable_pedantic_warnings=0)

	# clang-cl (Clang with the MSVC front end) takes `-W` options directly, but
	# `-pedantic-errors` only through `/clang:`.
	if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		set (LBAL_PROBE_STRICT_OPTIONS -pedantic-errors -Werror=attributes)
	elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
		set (LBAL_PROBE_STRICT_OPTIONS /clang:-pedantic-errors -Werror=unknown-attributes -Werror=ignored-attributes)
	elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		set (LBAL_PROBE_STRICT_OPTIONS -pedantic-errors -Werror=unknown-attributes -Werror=ignored-attributes)
	elseif (MSVC)
		set (LBAL_PROBE_STRICT_OPTIONS /we5030 /permissive-)
	endif ()

	# Extra options for the compile-only probes: a feature the compiler warns
	# about by default doesn’t count as available. gcc, for one, accepts some
	# later-Standard features in older modes with a warning that no narrower
	# option turns into an error. Deprecation warnings stay warnings, since a
	# deprecated facility is still there. The gtest fragments don’t get these,
	# as GoogleTest’s own headers can warn. MSVC gets `/WX` at its default
	# warning level: it accepts many later-Standard features in older modes with
	# only a warning (e.g. C5051 for attributes). `/wd4996` keeps deprecation
	# (C4996, including the STL’s STL4014 for `result_of`) from counting, as
	# `-Wno-error=deprecated` does for gcc and clang; MSVC has no way to keep a
	# warning without making it an error.
	set (LBAL_PROBE_WERROR_OPTIONS)

	if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		set (LBAL_PROBE_WERROR_OPTIONS -Werror -Wno-error=deprecated-declarations -Wno-error=deprecated)
	elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
		set (LBAL_PROBE_WERROR_OPTIONS /WX /wd4996)
	endif ()

	# Per-mode compile options that every probe target needs.
	function (lbal_probe_options LBAL_out_var LBAL_std)
		set (LBAL_options)

		# The language mode comes from `CXX_STANDARD`; nothing is added for
		# it here. CMake maps each mode to MSVC’s own option (`/std:c++latest`
		# for C++23 before CMake knew `/std:c++23`), and an explicit
		# `/std:c++latest` on top would override a newer CMake’s
		# `/std:c++23` (warning D9025) and test the wrong mode.
		if (MSVC)
			# Sources are UTF-8; without `/utf-8`, MSVC reads them in the system
			# code page, which breaks probes with non-ASCII literals.
			list (APPEND LBAL_options /Zc:__cplusplus /utf-8)
		endif ()

		set (${LBAL_out_var} ${LBAL_options} PARENT_SCOPE)
	endfunction ()

	# Set up a target that compiles probes in the given Standard mode.
	function (lbal_configure_probe_target LBAL_target LBAL_std LBAL_folder)
		target_include_directories (
			${LBAL_target}
				PRIVATE
					${PROJECT_SOURCE_DIR}/include
					${CMAKE_CURRENT_FUNCTION_LIST_DIR}
					$<TARGET_PROPERTY:lucenaBAL,INTERFACE_INCLUDE_DIRECTORIES>
		)

		# The probes use Standard functions the Microsoft CRT deprecates in
		# favor of its `_s` variants (`tmpfile`, for `std::print` to a
		# `FILE*`).
		target_compile_definitions (
			${LBAL_target}
				PRIVATE
					$<TARGET_PROPERTY:lucenaBAL,INTERFACE_COMPILE_DEFINITIONS>
					LBAL_CONFIG_unit=1
					$<$<PLATFORM_ID:Windows>:_CRT_SECURE_NO_WARNINGS>
		)

		set_target_properties (
			${LBAL_target}
				PROPERTIES
					CXX_STANDARD ${LBAL_std}
					CXX_STANDARD_REQUIRED ON
					CXX_EXTENSIONS OFF
					FOLDER "${LBAL_folder}"
		)

		lbal_probe_options (LBAL_options ${LBAL_std})
		target_compile_options (${LBAL_target} PRIVATE ${LBAL_options})
	endfunction ()

	# libstdc++ keeps some facilities, such as `<stacktrace>`, in a separate
	# `stdc++exp` library; link it when it’s there.
	include (CheckCXXSourceCompiles)
	set (CMAKE_REQUIRED_LIBRARIES stdc++exp)
	check_cxx_source_compiles ("int main() { return 0; }" LBAL_HAVE_STDCXXEXP)
	unset (CMAKE_REQUIRED_LIBRARIES)
endif ()

if (LBAL_RUN_FALSE_POSITIVE_TESTS)
	file (
		GLOB_RECURSE LBAL_FALSE_POSITIVE_PROBES
		CONFIGURE_DEPENDS
			${CMAKE_CURRENT_LIST_DIR}/probes/*.cpp
	)

	lbal_resolve_standards (LBAL_FP_STANDARDS LBAL_FALSE_POSITIVE_TEST_STANDARDS)
	list (JOIN LBAL_FP_STANDARDS ", C++" LBAL_FP_STANDARDS_TEXT)
	message (STATUS "False-positive tests: C++${LBAL_FP_STANDARDS_TEXT}")

	add_custom_target (lbalFalsePositiveProbes)

	foreach (LBAL_STD IN LISTS LBAL_FP_STANDARDS)
		set (LBAL_FP_TEST lbalFalsePositiveTest-cxx${LBAL_STD})
		set (LBAL_FP_PROBES lbalFalsePositiveProbes-cxx${LBAL_STD})

		add_executable (${LBAL_FP_TEST} lbalFalsePositiveTest.cpp)
		add_library (
			${LBAL_FP_PROBES}
			OBJECT
			EXCLUDE_FROM_ALL
				${LBAL_FALSE_POSITIVE_PROBES}
		)
		add_dependencies (lbalFalsePositiveProbes ${LBAL_FP_PROBES})

		lbal_configure_probe_target (${LBAL_FP_TEST} ${LBAL_STD} "false-positive")
		lbal_configure_probe_target (${LBAL_FP_PROBES} ${LBAL_STD} "false-positive")

		target_link_libraries (${LBAL_FP_TEST} PRIVATE gtest_main)

		if (LBAL_HAVE_STDCXXEXP)
			target_link_libraries (${LBAL_FP_TEST} PRIVATE stdc++exp)
		endif ()

		# Make ignored attributes and extensions errors, so they count as false
		# positives; lucenaBAL’s own diagnostics are turned off so they don’t.
		target_compile_definitions (
			${LBAL_FP_PROBES} PRIVATE ${LBAL_PROBE_STRICT_DEFINITIONS}
		)
		target_compile_options (
			${LBAL_FP_PROBES}
				PRIVATE ${LBAL_PROBE_STRICT_OPTIONS} ${LBAL_PROBE_WERROR_OPTIONS}
		)

		gtest_discover_tests (${LBAL_FP_TEST} TEST_PREFIX "cxx${LBAL_STD}.")
	endforeach ()
endif ()

if (LBAL_RUN_FALSE_NEGATIVE_TESTS)
	include (${CMAKE_CURRENT_LIST_DIR}/lbalFalseNegative.cmake)
endif ()


#[[#############################################################################
  clean up
#]]

# Keep the cache and GUI clean.
mark_as_advanced (
  BUILD_GTEST
  gtest_build_samples
  gtest_build_tests
  gtest_disable_pthreads
  gtest_force_shared_crt
  gtest_hide_internal_symbols
)

# Prettify generated IDE projects
set_target_properties (
	gtest
	gtest_main
    PROPERTIES
      FOLDER "extern"
)
