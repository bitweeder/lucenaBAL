#[[#############################################################################

    Lucena Build Abstraction Library
    “lbalInstallTest.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	The `lbalInstall.FindPackage` test, run with `cmake -P`. It installs the
	build tree into a scratch prefix, the same install that `cpack` packages,
	and then:
		- fails if anything was installed outside lucenaBAL’s own include,
		  package and doc directories, so test components (GoogleTest, test
		  binaries) can’t reach the package again
		- configures and builds the consumer project in this directory against
		  the prefix with `find_package`, using the same toolchain

	Inputs (set by `tests/CMakeLists.txt`):
		LBAL_BUILD_DIR      the lucenaBAL build tree
		LBAL_CONFIG         the configuration being tested (may be empty)
		LBAL_WORK_DIR       a scratch directory, emptied first
		LBAL_ALLOWED_DIRS   install-relative directories that may hold files,
		                    separated by `|` (a `;` doesn’t survive `add_test`)
		LBAL_GENERATOR      the generator, plus LBAL_GENERATOR_PLATFORM and
		                    LBAL_GENERATOR_TOOLSET when set
		LBAL_CACHE_FILE     an initial-cache script with the toolchain settings
		LBAL_EXPECTED_API   the `LBAL_PACKAGING_API` the consumer should see
		LBAL_CROSSCOMPILING build the consumer but don’t run it

#]]

cmake_minimum_required (VERSION 3.30...4.3.2)

foreach (LBAL_var IN ITEMS LBAL_BUILD_DIR LBAL_WORK_DIR LBAL_ALLOWED_DIRS LBAL_GENERATOR LBAL_CACHE_FILE)
	if (NOT DEFINED ${LBAL_var})
		message (FATAL_ERROR "lbalInstallTest.cmake: ${LBAL_var} is not set")
	endif()
endforeach()

string (REPLACE "|" ";" LBAL_ALLOWED_DIRS "${LBAL_ALLOWED_DIRS}")

set (LBAL_PREFIX "${LBAL_WORK_DIR}/prefix")
set (LBAL_CONSUMER_BUILD "${LBAL_WORK_DIR}/consumer")

file (REMOVE_RECURSE "${LBAL_WORK_DIR}")
file (MAKE_DIRECTORY "${LBAL_WORK_DIR}")

set (LBAL_config_args)

if (NOT "${LBAL_CONFIG}" STREQUAL "")
	set (LBAL_config_args --config "${LBAL_CONFIG}")
endif()

#	Install, as `cpack` would.
execute_process (
	COMMAND
		${CMAKE_COMMAND} --install "${LBAL_BUILD_DIR}"
			--prefix "${LBAL_PREFIX}" ${LBAL_config_args}
	RESULT_VARIABLE LBAL_result
	OUTPUT_VARIABLE LBAL_output
	ERROR_VARIABLE LBAL_output
)

if (NOT LBAL_result EQUAL 0)
	message (FATAL_ERROR "Install failed:\n${LBAL_output}")
endif()

#	Only lucenaBAL’s own files may be installed.
file (
	GLOB_RECURSE LBAL_installed
	LIST_DIRECTORIES false
	RELATIVE "${LBAL_PREFIX}"
	"${LBAL_PREFIX}/*"
)

set (LBAL_stray)

foreach (LBAL_file IN LISTS LBAL_installed)
	set (LBAL_allowed FALSE)

	foreach (LBAL_dir IN LISTS LBAL_ALLOWED_DIRS)
		string (FIND "${LBAL_file}" "${LBAL_dir}/" LBAL_at)

		if (LBAL_at EQUAL 0)
			set (LBAL_allowed TRUE)
			break()
		endif()
	endforeach()

	if (NOT LBAL_allowed)
		list (APPEND LBAL_stray "${LBAL_file}")
	endif()
endforeach()

if (LBAL_stray)
	list (JOIN LBAL_stray "\n  " LBAL_stray_text)
	message (FATAL_ERROR "Installed files outside ${LBAL_ALLOWED_DIRS}:\n  ${LBAL_stray_text}")
endif()

list (LENGTH LBAL_installed LBAL_count)
message (STATUS "Installed ${LBAL_count} files, all in ${LBAL_ALLOWED_DIRS}")

#	Build the consumer against the prefix.
set (LBAL_generator_args -G "${LBAL_GENERATOR}")

if (NOT "${LBAL_GENERATOR_PLATFORM}" STREQUAL "")
	list (APPEND LBAL_generator_args -A "${LBAL_GENERATOR_PLATFORM}")
endif()

if (NOT "${LBAL_GENERATOR_TOOLSET}" STREQUAL "")
	list (APPEND LBAL_generator_args -T "${LBAL_GENERATOR_TOOLSET}")
endif()

set (LBAL_consumer_args)

if (DEFINED LBAL_EXPECTED_API)
	list (APPEND LBAL_consumer_args "-DLBAL_EXPECTED_API=${LBAL_EXPECTED_API}")
endif()

if (NOT "${LBAL_CONFIG}" STREQUAL "")
	list (APPEND LBAL_consumer_args "-DCMAKE_BUILD_TYPE=${LBAL_CONFIG}")
endif()

execute_process (
	COMMAND
		${CMAKE_COMMAND} ${LBAL_generator_args}
			-C "${LBAL_CACHE_FILE}"
			"-DCMAKE_PREFIX_PATH=${LBAL_PREFIX}"
			-DCMAKE_FIND_PACKAGE_NO_PACKAGE_REGISTRY=ON
			${LBAL_consumer_args}
			-S "${CMAKE_CURRENT_LIST_DIR}"
			-B "${LBAL_CONSUMER_BUILD}"
	RESULT_VARIABLE LBAL_result
	OUTPUT_VARIABLE LBAL_output
	ERROR_VARIABLE LBAL_output
)

if (NOT LBAL_result EQUAL 0)
	message (FATAL_ERROR "Configuring the consumer failed:\n${LBAL_output}")
endif()

execute_process (
	COMMAND
		${CMAKE_COMMAND} --build "${LBAL_CONSUMER_BUILD}" ${LBAL_config_args}
	RESULT_VARIABLE LBAL_result
	OUTPUT_VARIABLE LBAL_output
	ERROR_VARIABLE LBAL_output
)

if (NOT LBAL_result EQUAL 0)
	message (FATAL_ERROR "Building the consumer failed:\n${LBAL_output}")
endif()

if (LBAL_CROSSCOMPILING)
	message (STATUS "Cross-compiling: the consumer was built but not run")
	return()
endif()

#	Single-config generators put the executable at the top; multi-config ones
#	in a per-configuration directory.
find_program (
	LBAL_consumer_exe
	NAMES lbalInstallConsumer
	PATHS "${LBAL_CONSUMER_BUILD}" "${LBAL_CONSUMER_BUILD}/${LBAL_CONFIG}"
	NO_DEFAULT_PATH
	NO_CACHE
)

if (NOT LBAL_consumer_exe)
	message (FATAL_ERROR "Couldn’t find the consumer executable in ${LBAL_CONSUMER_BUILD}")
endif()

execute_process (
	COMMAND "${LBAL_consumer_exe}"
	RESULT_VARIABLE LBAL_result
	OUTPUT_VARIABLE LBAL_output
	ERROR_VARIABLE LBAL_output
)

if (NOT LBAL_result EQUAL 0)
	message (FATAL_ERROR "The consumer failed:\n${LBAL_output}")
endif()

message (STATUS "${LBAL_output}")
