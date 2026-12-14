#[[#############################################################################

  Lucena Build Abstraction Library
  “examples/CMakeLists.txt”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Builds every example and registers it as a test, `lbalExample.<name>`, so
  the examples the docs show keep compiling and running. This directory is
  also Doxygen’s `EXAMPLE_PATH`, which isn’t searched recursively, so keep
  the examples flat.

##############################################################################]]

# Options shared by every example: the include path, and the same warnings
# as `lbalTest`, keyed on the front end (clang-cl reports the `Clang` ID but
# takes MSVC-style options).
function (lbal_configure_example LBAL_target)
	target_include_directories (
		${LBAL_target}
		PRIVATE
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
	)

	target_link_libraries (${LBAL_target} PRIVATE lucenaBAL)

	target_compile_options (
		${LBAL_target}
		PRIVATE
			$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/Zc:__cplusplus>
			$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/W4>
			# Sources are UTF-8; without this, MSVC reads them in the system code
			# page.
			$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>
			$<$<AND:$<CXX_COMPILER_ID:GNU,Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-Wall>
			$<$<AND:$<CXX_COMPILER_ID:GNU,Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-pedantic>
	)

	# The settings of the hand-made Xcode project that `lbalTest` gets; see
	# `tools/cmake/LucenaTargetDefaults.cmake`.
	lucena_target_defaults (${LBAL_target})

	set_target_properties (
		${LBAL_target}
		PROPERTIES
			FOLDER "Examples"
			# One directory for everything, so the Windows DLL is found next to
			# the client.
			RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
			LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
			ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
	)
endfunction ()

# Single-file examples.
foreach (
	LBAL_example
	IN ITEMS
		build_info
		decorators
		diagnostics
		fallback_feature
		language_feature
		library_feature
		namespace
		platform
)
	add_executable (lbalExample_${LBAL_example} ${LBAL_example}_example.cpp)
	lbal_configure_example (lbalExample_${LBAL_example})

	add_test (
		NAME lbalExample.${LBAL_example}
		COMMAND lbalExample_${LBAL_example}
	)
endforeach ()

# The shared-library example: a library and a client that uses it.
add_library (lbalExample_shared_library SHARED shared_library.cpp)
lbal_configure_example (lbalExample_shared_library)
target_compile_definitions (lbalExample_shared_library PRIVATE MYLIB_BUILDING=1)

add_executable (lbalExample_shared_library_client shared_library_client.cpp)
lbal_configure_example (lbalExample_shared_library_client)
target_link_libraries (
	lbalExample_shared_library_client
	PRIVATE
		lbalExample_shared_library
)

add_test (
	NAME lbalExample.shared_library
	COMMAND lbalExample_shared_library_client
)
