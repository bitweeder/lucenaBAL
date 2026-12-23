#[[#############################################################################

	Lucena Build Abstraction Library
	“docs/CMakeLists.txt”
	Copyright © 2018-2026 Lucena
	All Rights Reserved

	This file is distributed under the University of Illinois Open Source
	License. See LICENSE.md for details.

	This script expects to be called by the lucenaBAL root script; in particular, 
	values for various properties are assumed to have been previously set.

##############################################################################]]


find_package(Doxygen REQUIRED)

file (
	GLOB_RECURSE
		LBAL_PUBLIC_HEADERS
	CONFIGURE_DEPENDS
		"${PROJECT_SOURCE_DIR}/include/lucenaBAL/*.hpp"
		"${PROJECT_SOURCE_DIR}/include/lucenaBAL/*.inc"
)

set (DOXYGEN_INPUT_PATHS "${PROJECT_SOURCE_DIR}/include")
set (DOXYGEN_EXCLUDE_PATHS "")
set (DOXYGEN_PATH_STRIP_PREFIX "${PROJECT_SOURCE_DIR}")
# `docs.yml` publishes `html/` as the site.
set (DOXYGEN_OUTPUT_PATH "${CMAKE_CURRENT_BINARY_DIR}")
set (DOXYGEN_EXAMPLES_PATH "${PROJECT_SOURCE_DIR}/examples")
set (DOXYGEN_INDEX_FILE "${DOXYGEN_OUTPUT_PATH}/html/index.html")
set (DOXYFILE_IN "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in")
set (DOXYFILE_OUT "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile")

configure_file (
	"${DOXYFILE_IN}"
	"${DOXYFILE_OUT}"
	@ONLY)

# Doxygen won’t create this for us.
file (MAKE_DIRECTORY "${DOXYGEN_OUTPUT_PATH}")

add_custom_command (
	OUTPUT
		"${DOXYGEN_INDEX_FILE}"
	DEPENDS
		"${LBAL_PUBLIC_HEADERS}"
	COMMAND
		"${DOXYGEN_EXECUTABLE}" "${DOXYFILE_OUT}"
	# The site’s home page used to be `html/index.html`; keep links to it working.
	COMMAND
		"${CMAKE_COMMAND}" -E make_directory "${DOXYGEN_OUTPUT_PATH}/html/html"
	COMMAND
		"${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/redirect.html" "${DOXYGEN_OUTPUT_PATH}/html/html/index.html"
	MAIN_DEPENDENCY
		${DOXYFILE_OUT}
		${DOXYFILE_IN}
	COMMENT
		"Generating docs"
)

add_custom_target (
	lucenaBALDocs
		ALL DEPENDS "${DOXYGEN_INDEX_FILE}"
)
