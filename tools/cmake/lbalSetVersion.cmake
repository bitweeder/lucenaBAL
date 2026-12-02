#[[#############################################################################

    Lucena Build Abstraction Library
    “lbalSetVersion.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	Changes lucenaBAL’s version and regenerates the tracked version header.
	Run it with `cmake -P` from anywhere; it works on the source tree it lives
	in. Exactly one of:
		-DLBAL_BUMP=major|minor|patch
		    increments that part and zeroes the parts after it (and the tweak)
		-DLBAL_VERSION=X.Y.Z or X.Y.Z.T
		    sets that version; a missing tweak is 0
		-DLBAL_SHOW=ON
		    changes nothing; only prints the current version

	It rewrites the `PROJECT_VERSION_*` lines in `tools/cmake/lbalVersion.cmake`,
	then writes `include/lucenaBAL/details/lbalGenerated.hpp` as a configure
	would. It refuses a version lower than the current one, and prints the
	result as `version=<version>` (the tweak only when it isn’t 0), the form
	`$GITHUB_OUTPUT` takes. Setting the current version again changes nothing.

	Used by `.github/workflows/version.yml` and `release.yml`.

#]]

cmake_minimum_required (VERSION 3.30...4.3.2)

get_filename_component (LBAL_source_dir "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set (LBAL_version_file "${LBAL_source_dir}/tools/cmake/lbalVersion.cmake")

set (LBAL_modes 0)

foreach (LBAL_mode IN ITEMS LBAL_BUMP LBAL_VERSION LBAL_SHOW)
	if (DEFINED ${LBAL_mode})
		math (EXPR LBAL_modes "${LBAL_modes} + 1")
	endif()
endforeach()

if (NOT LBAL_modes EQUAL 1)
	message (FATAL_ERROR "lbalSetVersion.cmake: pass exactly one of -DLBAL_BUMP=major|minor|patch, -DLBAL_VERSION=X.Y.Z[.T] and -DLBAL_SHOW=ON")
endif()

#	Prints `version=…` for the version in LBAL_<part>, without a 0 tweak.
function (lbal_print_version LBAL_prefix)
	set (LBAL_text "${${LBAL_prefix}MAJOR}.${${LBAL_prefix}MINOR}.${${LBAL_prefix}PATCH}")

	if (${LBAL_prefix}TWEAK)
		string (APPEND LBAL_text ".${${LBAL_prefix}TWEAK}")
	endif()

	#	`message(STATUS)` adds `-- `; print the bare line on stdout instead.
	execute_process (COMMAND ${CMAKE_COMMAND} -E echo "version=${LBAL_text}")
endfunction()

#	The current version.
include ("${LBAL_version_file}")

set (LBAL_parts MAJOR MINOR PATCH TWEAK)

foreach (LBAL_part IN LISTS LBAL_parts)
	if (NOT "${PROJECT_VERSION_${LBAL_part}}" MATCHES "^[0-9]+$")
		message (FATAL_ERROR "lbalSetVersion.cmake: PROJECT_VERSION_${LBAL_part} in ${LBAL_version_file} isn’t a number")
	endif()
endforeach()

if (DEFINED LBAL_SHOW)
	lbal_print_version (PROJECT_VERSION_)
	return()
endif()

set (LBAL_old "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.${PROJECT_VERSION_TWEAK}")

#	The new version, as four numbers.
if (DEFINED LBAL_BUMP)
	set (LBAL_new_MAJOR ${PROJECT_VERSION_MAJOR})
	set (LBAL_new_MINOR ${PROJECT_VERSION_MINOR})
	set (LBAL_new_PATCH ${PROJECT_VERSION_PATCH})
	set (LBAL_new_TWEAK 0)

	if (LBAL_BUMP STREQUAL "major")
		math (EXPR LBAL_new_MAJOR "${PROJECT_VERSION_MAJOR} + 1")
		set (LBAL_new_MINOR 0)
		set (LBAL_new_PATCH 0)
	elseif (LBAL_BUMP STREQUAL "minor")
		math (EXPR LBAL_new_MINOR "${PROJECT_VERSION_MINOR} + 1")
		set (LBAL_new_PATCH 0)
	elseif (LBAL_BUMP STREQUAL "patch")
		math (EXPR LBAL_new_PATCH "${PROJECT_VERSION_PATCH} + 1")
	else()
		message (FATAL_ERROR "lbalSetVersion.cmake: LBAL_BUMP must be major, minor or patch, not “${LBAL_BUMP}”")
	endif()
else()
	if (NOT LBAL_VERSION MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)(\\.([0-9]+))?$")
		message (FATAL_ERROR "lbalSetVersion.cmake: LBAL_VERSION must be X.Y.Z or X.Y.Z.T, not “${LBAL_VERSION}”")
	endif()

	set (LBAL_new_MAJOR ${CMAKE_MATCH_1})
	set (LBAL_new_MINOR ${CMAKE_MATCH_2})
	set (LBAL_new_PATCH ${CMAKE_MATCH_3})

	if ("${CMAKE_MATCH_5}" STREQUAL "")
		set (LBAL_new_TWEAK 0)
	else()
		set (LBAL_new_TWEAK ${CMAKE_MATCH_5})
	endif()

	#	Drop leading zeros, so `03` can’t sneak into the header.
	foreach (LBAL_part IN LISTS LBAL_parts)
		math (EXPR LBAL_new_${LBAL_part} "${LBAL_new_${LBAL_part}}")
	endforeach()
endif()

set (LBAL_new "${LBAL_new_MAJOR}.${LBAL_new_MINOR}.${LBAL_new_PATCH}.${LBAL_new_TWEAK}")

if (LBAL_new VERSION_LESS LBAL_old)
	message (FATAL_ERROR "lbalSetVersion.cmake: ${LBAL_new} is lower than the current ${LBAL_old}")
endif()

#	Rewrite the version lines, and check that each was found exactly once.
file (READ "${LBAL_version_file}" LBAL_text)
set (LBAL_old_text "${LBAL_text}")

foreach (LBAL_part IN LISTS LBAL_parts)
	set (LBAL_line_regex "\nset \\(PROJECT_VERSION_${LBAL_part} [0-9]+\\)")
	string (REGEX MATCHALL "${LBAL_line_regex}" LBAL_found "${LBAL_text}")
	list (LENGTH LBAL_found LBAL_count)

	if (NOT LBAL_count EQUAL 1)
		message (FATAL_ERROR "lbalSetVersion.cmake: expected one `set (PROJECT_VERSION_${LBAL_part} N)` line in ${LBAL_version_file}, found ${LBAL_count}")
	endif()

	string (
		REGEX REPLACE "${LBAL_line_regex}"
		"\nset (PROJECT_VERSION_${LBAL_part} ${LBAL_new_${LBAL_part}})"
		LBAL_text "${LBAL_text}"
	)
endforeach()

if (NOT LBAL_text STREQUAL LBAL_old_text)
	file (WRITE "${LBAL_version_file}" "${LBAL_text}")
endif()

#	Regenerate the header from the file just written, as a configure would.
include ("${LBAL_version_file}")
include ("${LBAL_source_dir}/tools/cmake/lbalGeneratedHeader.cmake")
lbal_generate_version_header ("${LBAL_source_dir}")

lbal_print_version (PROJECT_VERSION_)
