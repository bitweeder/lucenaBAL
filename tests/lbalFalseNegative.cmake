#[[#############################################################################

  Lucena Build Abstraction Library
  “lbalTest/lbalFalseNegative.cmake”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

	Configure the optional false-negative tests; included from
	`tests/CMakeLists.txt`, which defines the shared helpers used here.

	A false negative is a token that is `0` although its feature works. These
	tests reuse the false-positive probes: for every token, in every Standard
	with an overview fragment (C++2d included), that is `0`, its probe is
	compiled with the token forced on.
		- If it doesn’t compile, the token is right.
		- If it’s a compile-only probe and it compiles, that’s a false negative.
		- If it’s a gtest probe and it compiles, `lbalFalseNegativeTest.cpp` runs
			it; if it passes, that’s a false negative.

	Compile failure is the expected outcome, so the compiles happen here, at
	configure time, and the results are handed to the test executable in a
	generated header. Results are cached by content, so a reconfigure only
	retries tokens whose probe, or lucenaBAL itself, changed.

	With `LBAL_FALSE_NEGATIVE_BATCH` (the default) and a Makefile or Ninja
	generator, each mode’s uncached probes are compiled together, as one
	generated project built in parallel with keep-going; otherwise each is a
	separate `try_compile`, which is much slower, especially under MSBuild.

	Probes marked `LBAL_FP_SMOKE` can’t tell whether their feature is missing, so
	they’re never tried and their tokens are reported as skipped.

	A fragment that doesn’t compile in a mode with nothing forced is left out of
	that mode’s test executable, and its gtest-probe tokens are reported as
	skipped, so one broken fragment can’t stop the whole executable building.

##############################################################################]]

set (LBAL_FN_FRAGMENTS_DIR "${PROJECT_SOURCE_DIR}/include/lucenaBAL/details/fragments")
set (LBAL_FN_TESTS_DIR "${CMAKE_CURRENT_LIST_DIR}")

#	Every Standard with an overview fragment, e.g. `cpp26` or `libcpp2d`.
file (GLOB LBAL_FN_OVERVIEWS "${LBAL_FN_FRAGMENTS_DIR}/lbalFeatureSetup-overview-*.inc")
set (LBAL_FN_STANDARD_TAGS)

foreach (LBAL_OVERVIEW IN LISTS LBAL_FN_OVERVIEWS)
	get_filename_component (LBAL_TAG "${LBAL_OVERVIEW}" NAME_WE)
	string (REGEX REPLACE "^lbalFeatureSetup-overview-" "" LBAL_TAG "${LBAL_TAG}")
	list (APPEND LBAL_FN_STANDARD_TAGS ${LBAL_TAG})
endforeach ()

list (SORT LBAL_FN_STANDARD_TAGS)

lbal_resolve_standards (LBAL_FN_STANDARDS LBAL_FALSE_NEGATIVE_TEST_STANDARDS)
list (JOIN LBAL_FN_STANDARDS ", C++" LBAL_FN_STANDARDS_TEXT)
message (STATUS "False-negative tests: C++${LBAL_FN_STANDARDS_TEXT}")

#	Everything a result depends on; editing any of it reruns CMake.
file (
	GLOB_RECURSE LBAL_FN_INPUTS
	CONFIGURE_DEPENDS
		${PROJECT_SOURCE_DIR}/include/lucenaBAL/*.hpp
		${PROJECT_SOURCE_DIR}/include/lucenaBAL/*.inc
		${LBAL_FN_TESTS_DIR}/probes/*.cpp
		${LBAL_FN_TESTS_DIR}/fragments/lbalFalsePositiveTest-*.inc
)
list (APPEND LBAL_FN_INPUTS ${LBAL_FN_TESTS_DIR}/lbalFalsePositiveTest.hpp)
set_property (DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${LBAL_FN_INPUTS})

#	The include directories and definitions the probe targets get, as plain
#	lists for `try_compile`.
set (LBAL_FN_INCLUDES
	${PROJECT_SOURCE_DIR}/include
	${PROJECT_SOURCE_DIR}/include/lucenaBAL
	${LBAL_FN_TESTS_DIR}
	${googletest_SOURCE_DIR}/googletest/include
)

get_target_property (LBAL_FN_INTERFACE_DEFINITIONS lucenaBAL INTERFACE_COMPILE_DEFINITIONS)
get_directory_property (LBAL_FN_DIRECTORY_DEFINITIONS DIRECTORY ${PROJECT_SOURCE_DIR} COMPILE_DEFINITIONS)
set (LBAL_FN_DEFINITIONS)

foreach (LBAL_DEFINITION IN LISTS LBAL_FN_INTERFACE_DEFINITIONS LBAL_FN_DIRECTORY_DEFINITIONS)
	#	The platform definitions are build-tree only (`lucena_install_package`),
	#	so they come wrapped in `$<BUILD_INTERFACE:…>`, which `try_compile`
	#	wouldn’t evaluate; this is the build tree, so unwrap them.
	if (LBAL_DEFINITION MATCHES "^\\$<BUILD_INTERFACE:(.*)>$")
		set (LBAL_DEFINITION "${CMAKE_MATCH_1}")
	endif ()

	#	Only what can change a token matters; the packaging strings don’t.
	if (LBAL_DEFINITION MATCHES "^LBAL_(TARGET|CONFIG)_")
		list (APPEND LBAL_FN_DEFINITIONS "-D${LBAL_DEFINITION}")
	endif ()
endforeach ()

foreach (LBAL_DEFINITION IN ITEMS LBAL_CONFIG_unit=1 ${LBAL_PROBE_STRICT_DEFINITIONS})
	list (APPEND LBAL_FN_DEFINITIONS "-D${LBAL_DEFINITION}")
endforeach ()

#	The part of every cache key that every result depends on: the toolchain,
#	the options, lucenaBAL’s headers and the probe helpers. Each token’s key
#	adds its own probe or fragment, so editing one probe only retries its token.
set (LBAL_FN_KEY_BASE "${CMAKE_CXX_COMPILER_ID};${CMAKE_CXX_COMPILER_VERSION};${CMAKE_CXX_COMPILER};${LBAL_PROBE_STRICT_OPTIONS};${LBAL_FN_DEFINITIONS}")

foreach (LBAL_INPUT IN LISTS LBAL_FN_INPUTS)
	if (NOT LBAL_INPUT MATCHES "/tests/(probes|fragments)/")
		file (SHA1 ${LBAL_INPUT} LBAL_INPUT_HASH)
		string (APPEND LBAL_FN_KEY_BASE ";${LBAL_INPUT_HASH}")
	endif ()
endforeach ()

#	Compile `LBAL_content` as a static library in mode `LBAL_std`; the result
#	is `TRUE` or `FALSE`. With `COPY`, the library is kept there; `OPTIONS` adds
#	compile options.
function (lbal_fn_try LBAL_out_var LBAL_std LBAL_content)
	cmake_parse_arguments (LBAL "" "COPY" "OPTIONS" ${ARGN})
	lbal_probe_options (LBAL_options ${LBAL_std})
	set (CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
	set (LBAL_copy_args)

	if (LBAL_COPY)
		set (LBAL_copy_args COPY_FILE ${LBAL_COPY})
	endif ()

	try_compile (
		LBAL_result
		SOURCE_FROM_CONTENT lbalFalseNegative.cpp "${LBAL_content}"
		CMAKE_FLAGS
			"-DINCLUDE_DIRECTORIES=${LBAL_FN_INCLUDES}"
			-DCMAKE_CXX_SCAN_FOR_MODULES=OFF
		COMPILE_DEFINITIONS ${LBAL_FN_DEFINITIONS} ${LBAL_PROBE_STRICT_OPTIONS} ${LBAL_options} ${LBAL_OPTIONS}
		CXX_STANDARD ${LBAL_std}
		CXX_STANDARD_REQUIRED ON
		CXX_EXTENSIONS OFF
		NO_CACHE
		${LBAL_copy_args}
	)

	set (${LBAL_out_var} ${LBAL_result} PARENT_SCOPE)
endfunction ()

#	Cached `lbal_fn_try`: the cache entry holds the key and the result, so a
#	changed input means a retry. Extra arguments go to `lbal_fn_try`; they
#	must be part of the key too.
function (lbal_fn_cached_try LBAL_out_var LBAL_name LBAL_key LBAL_std LBAL_content)
	string (SHA1 LBAL_hash "${LBAL_key}")
	set (LBAL_entry "LBAL_FN_CACHE_${LBAL_name}")

	if (DEFINED CACHE{${LBAL_entry}} AND "$CACHE{${LBAL_entry}}" MATCHES "^${LBAL_hash}\\|(.*)$")
		set (${LBAL_out_var} ${CMAKE_MATCH_1} PARENT_SCOPE)
		return ()
	endif ()

	lbal_fn_try (LBAL_result ${LBAL_std} "${LBAL_content}" ${ARGN})
	set (${LBAL_entry} "${LBAL_hash}|${LBAL_result}" CACHE INTERNAL "")
	set (${LBAL_out_var} ${LBAL_result} PARENT_SCOPE)
endfunction ()

#	The forced-token try for one probe, shared by the batch and the serial
#	paths so they can’t drift: sets `<prefix>_ENTRY` (the cache entry name),
#	`_KEY`, `_CONTENT` and `_EXTRA` (extra compile options).
function (lbal_fn_probe_spec LBAL_prefix LBAL_key_std LBAL_std LBAL_token LBAL_tag LBAL_name LBAL_kind)
	#	Compile-only probes are built with warnings as errors, as they are for
	#	the false-positive tests.
	if (LBAL_kind STREQUAL "HARD")
		set (LBAL_include "<lucenaBAL/lucenaBAL.hpp>")
		set (LBAL_probe "probes/${LBAL_tag}/${LBAL_name}.cpp")
		set (LBAL_extra ${LBAL_PROBE_WERROR_OPTIONS})
	else ()
		set (LBAL_include "\"lbalFalsePositiveTest.hpp\"")
		set (LBAL_probe "fragments/lbalFalsePositiveTest-${LBAL_tag}.inc")
		set (LBAL_extra)
	endif ()

	file (SHA1 "${LBAL_FN_TESTS_DIR}/${LBAL_probe}" LBAL_probe_hash)
	set (${LBAL_prefix}_ENTRY "cxx${LBAL_std}_${LBAL_token}" PARENT_SCOPE)
	set (${LBAL_prefix}_KEY "${LBAL_key_std};${LBAL_token};${LBAL_probe_hash};${LBAL_extra}" PARENT_SCOPE)
	set (${LBAL_prefix}_CONTENT "#include ${LBAL_include}\n#undef ${LBAL_token}\n#define ${LBAL_token} 1\n#include \"${LBAL_probe}\"\n" PARENT_SCOPE)
	set (${LBAL_prefix}_EXTRA ${LBAL_extra} PARENT_SCOPE)
endfunction ()

#	Whether this build can batch: keep-going is only dependable with Make and
#	Ninja.
set (LBAL_FN_BATCH OFF)
set (LBAL_FN_KEEP_GOING)

if (LBAL_FALSE_NEGATIVE_BATCH)
	if (CMAKE_GENERATOR MATCHES "^(Unix|MinGW|MSYS) Makefiles$")
		set (LBAL_FN_BATCH ON)
		set (LBAL_FN_KEEP_GOING -k)
	elseif (CMAKE_GENERATOR STREQUAL "Ninja")
		set (LBAL_FN_BATCH ON)
		set (LBAL_FN_KEEP_GOING -k 0)
	endif ()
endif ()

cmake_host_system_information (RESULT LBAL_FN_JOBS QUERY NUMBER_OF_LOGICAL_CORES)

#	Compile every pending try in mode `LBAL_std` as one generated project,
#	built in parallel with keep-going, and store each result in its cache
#	entry, exactly as `lbal_fn_cached_try` would. The pending tries are
#	parallel lists: `<list>_ENTRIES`, `_HASHES`, `_CONTENTS` and `_HARD` (1 for
#	a compile-only probe, which gets `LBAL_PROBE_WERROR_OPTIONS`). Sets
#	`LBAL_out_var` to FALSE if the project itself couldn’t be configured, or if
#	its control target, which only includes lucenaBAL with the same options,
#	didn’t compile, so the caller can fall back to separate tries. Without the
#	control, anything that breaks every target at once (a missing module
#	scanner, say) would read as every probe failing, and so as every token
#	passing its false-negative test.
function (lbal_fn_batch LBAL_out_var LBAL_std LBAL_list)
	set (LBAL_dir "${CMAKE_CURRENT_BINARY_DIR}/lbalFalseNegative-cxx${LBAL_std}/batch")
	set (LBAL_build "${LBAL_dir}/build")

	#	Start clean, so an output left from an earlier batch can’t pass for a
	#	result.
	file (REMOVE_RECURSE "${LBAL_dir}")
	file (MAKE_DIRECTORY "${LBAL_dir}")

	lbal_probe_options (LBAL_options ${LBAL_std})
	set (LBAL_common ${LBAL_FN_DEFINITIONS} ${LBAL_PROBE_STRICT_OPTIONS} ${LBAL_options})
	list (JOIN LBAL_common " " LBAL_common_text)
	list (JOIN LBAL_PROBE_WERROR_OPTIONS " " LBAL_werror_text)
	list (JOIN LBAL_FN_INCLUDES "\" \"" LBAL_includes_text)

	set (LBAL_project "cmake_minimum_required (VERSION 3.30)\nproject (lbalFalseNegativeBatch CXX)\nset (CMAKE_CXX_SCAN_FOR_MODULES OFF)\n")
	string (APPEND LBAL_project "separate_arguments (LBAL_COMMON NATIVE_COMMAND [==[${LBAL_common_text}]==])\n")
	string (APPEND LBAL_project "separate_arguments (LBAL_WERROR NATIVE_COMMAND [==[${LBAL_werror_text}]==])\n")
	string (APPEND LBAL_project "set (LBAL_OUTPUTS)\n")

	file (WRITE "${LBAL_dir}/control.cpp" "#include <lucenaBAL/lucenaBAL.hpp>\n")
	string (APPEND LBAL_project "add_library (control STATIC control.cpp)\n")
	string (APPEND LBAL_project "target_include_directories (control PRIVATE \"${LBAL_includes_text}\")\n")
	string (APPEND LBAL_project "target_compile_options (control PRIVATE \${LBAL_COMMON} \${LBAL_WERROR})\n")
	string (APPEND LBAL_project "set_target_properties (control PROPERTIES CXX_STANDARD ${LBAL_std} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)\n")
	string (APPEND LBAL_project "string (APPEND LBAL_OUTPUTS \"control=$<TARGET_FILE:control>\\n\")\n")

	list (LENGTH ${LBAL_list}_ENTRIES LBAL_count)
	math (EXPR LBAL_last "${LBAL_count} - 1")

	foreach (LBAL_i RANGE ${LBAL_last})
		list (GET ${LBAL_list}_CONTENTS ${LBAL_i} LBAL_content)
		list (GET ${LBAL_list}_HARD ${LBAL_i} LBAL_hard)
		file (WRITE "${LBAL_dir}/t${LBAL_i}.cpp" "${LBAL_content}")

		string (APPEND LBAL_project "add_library (t${LBAL_i} STATIC t${LBAL_i}.cpp)\n")
		string (APPEND LBAL_project "target_include_directories (t${LBAL_i} PRIVATE \"${LBAL_includes_text}\")\n")
		string (APPEND LBAL_project "target_compile_options (t${LBAL_i} PRIVATE \${LBAL_COMMON}")

		if (LBAL_hard)
			string (APPEND LBAL_project " \${LBAL_WERROR}")
		endif ()

		string (APPEND LBAL_project ")\nset_target_properties (t${LBAL_i} PROPERTIES CXX_STANDARD ${LBAL_std} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)\n")
		string (APPEND LBAL_project "string (APPEND LBAL_OUTPUTS \"t${LBAL_i}=$<TARGET_FILE:t${LBAL_i}>\\n\")\n")
	endforeach ()

	string (APPEND LBAL_project "file (GENERATE OUTPUT \"\${CMAKE_BINARY_DIR}/outputs.txt\" CONTENT \"\${LBAL_OUTPUTS}\")\n")
	file (WRITE "${LBAL_dir}/CMakeLists.txt" "${LBAL_project}")

	#	The same toolchain as this build, and as `try_compile` would use.
	set (LBAL_args -G "${CMAKE_GENERATOR}")

	foreach (
		LBAL_var
		IN ITEMS
			CMAKE_MAKE_PROGRAM CMAKE_C_COMPILER CMAKE_CXX_COMPILER CMAKE_CXX_FLAGS
			CMAKE_TOOLCHAIN_FILE CMAKE_SYSROOT CMAKE_OSX_SYSROOT CMAKE_OSX_ARCHITECTURES
			CMAKE_OSX_DEPLOYMENT_TARGET CMAKE_MSVC_RUNTIME_LIBRARY
	)
		if (DEFINED ${LBAL_var} AND NOT "${${LBAL_var}}" STREQUAL "")
			list (APPEND LBAL_args "-D${LBAL_var}=${${LBAL_var}}")
		endif ()
	endforeach ()

	#	`try_compile` builds in its own configuration, Debug unless told
	#	otherwise; match it so optimization-dependent warnings agree.
	if (CMAKE_TRY_COMPILE_CONFIGURATION)
		list (APPEND LBAL_args "-DCMAKE_BUILD_TYPE=${CMAKE_TRY_COMPILE_CONFIGURATION}")
	else ()
		list (APPEND LBAL_args "-DCMAKE_BUILD_TYPE=Debug")
	endif ()

	execute_process (
		COMMAND ${CMAKE_COMMAND} -S "${LBAL_dir}" -B "${LBAL_build}" ${LBAL_args}
		RESULT_VARIABLE LBAL_result
		OUTPUT_VARIABLE LBAL_log
		ERROR_VARIABLE LBAL_log
	)

	if (NOT LBAL_result EQUAL 0)
		message (WARNING "False-negative tests: the C++${LBAL_std} batch project didn’t configure, so its probes are tried one at a time:\n${LBAL_log}")
		set (${LBAL_out_var} FALSE PARENT_SCOPE)
		return ()
	endif ()

	#	Failures are expected, so the build’s own result doesn’t matter; each
	#	target’s output file says whether it compiled.
	execute_process (
		COMMAND ${CMAKE_COMMAND} --build "${LBAL_build}" --parallel ${LBAL_FN_JOBS} -- ${LBAL_FN_KEEP_GOING}
		OUTPUT_QUIET
		ERROR_QUIET
	)

	file (STRINGS "${LBAL_build}/outputs.txt" LBAL_outputs)

	#	The control must have compiled, or no result here means anything.
	set (LBAL_control_ok FALSE)

	foreach (LBAL_line IN LISTS LBAL_outputs)
		#	Nested, since `${CMAKE_MATCH_1}` in the same condition would be
		#	expanded before the match runs.
		if (LBAL_line MATCHES "^control=(.*)$")
			if (EXISTS "${CMAKE_MATCH_1}")
				set (LBAL_control_ok TRUE)
			endif ()
		endif ()
	endforeach ()

	if (NOT LBAL_control_ok)
		message (WARNING "False-negative tests: the C++${LBAL_std} batch project’s control target, which only includes lucenaBAL, didn’t compile, so its probes are tried one at a time")
		set (${LBAL_out_var} FALSE PARENT_SCOPE)
		return ()
	endif ()

	foreach (LBAL_line IN LISTS LBAL_outputs)
		if (LBAL_line MATCHES "^t([0-9]+)=(.*)$")
			set (LBAL_i ${CMAKE_MATCH_1})
			set (LBAL_file "${CMAKE_MATCH_2}")
			list (GET ${LBAL_list}_ENTRIES ${LBAL_i} LBAL_entry)
			list (GET ${LBAL_list}_HASHES ${LBAL_i} LBAL_hash)

			if (EXISTS "${LBAL_file}")
				set (LBAL_ok TRUE)
			else ()
				set (LBAL_ok FALSE)
			endif ()

			set (LBAL_FN_CACHE_${LBAL_entry} "${LBAL_hash}|${LBAL_ok}" CACHE INTERNAL "")
		endif ()
	endforeach ()

	set (${LBAL_out_var} TRUE PARENT_SCOPE)
endfunction ()

#	List every in-scope token with its kind: HARD (a file in `probes/`), SOFT (an
#	`LBAL_FP_TEST` in its fragment) or NONE. Smoke probes are recorded too.
set (LBAL_FN_TOKENS)

foreach (LBAL_TAG IN LISTS LBAL_FN_STANDARD_TAGS)
	file (READ "${LBAL_FN_FRAGMENTS_DIR}/lbalFeatureSetup-overview-${LBAL_TAG}.inc" LBAL_OVERVIEW)
	string (REGEX MATCHALL "#define LBAL_[A-Z0-9_]+ 0" LBAL_DEFINES "${LBAL_OVERVIEW}")
	file (READ "${LBAL_FN_TESTS_DIR}/fragments/lbalFalsePositiveTest-${LBAL_TAG}.inc" LBAL_FRAGMENT)
	string (TOUPPER ${LBAL_TAG} LBAL_STD_TAG)

	foreach (LBAL_DEFINE IN LISTS LBAL_DEFINES)
		string (REGEX REPLACE "#define LBAL_${LBAL_STD_TAG}_([A-Z0-9_]+) 0" "\\1" LBAL_NAME "${LBAL_DEFINE}")
		set (LBAL_PROBE "${LBAL_FN_TESTS_DIR}/probes/${LBAL_TAG}/${LBAL_NAME}.cpp")
		set (LBAL_SMOKE 0)
		string (FIND "${LBAL_FRAGMENT}" "LBAL_FP_TEST(${LBAL_STD_TAG}, ${LBAL_NAME})" LBAL_AT)

		if (EXISTS ${LBAL_PROBE})
			set (LBAL_KIND HARD)
			file (READ ${LBAL_PROBE} LBAL_TEXT)

			if (LBAL_TEXT MATCHES "LBAL_FP_SMOKE")
				set (LBAL_SMOKE 1)
			endif ()
		elseif (NOT LBAL_AT EQUAL -1)
			set (LBAL_KIND SOFT)

			#	The test’s text runs up to the next test.
			string (SUBSTRING "${LBAL_FRAGMENT}" ${LBAL_AT} -1 LBAL_TEXT)
			string (LENGTH "LBAL_FP_TEST(" LBAL_SKIP)
			string (SUBSTRING "${LBAL_TEXT}" ${LBAL_SKIP} -1 LBAL_REST)
			string (FIND "${LBAL_REST}" "LBAL_FP_TEST(" LBAL_NEXT)

			if (NOT LBAL_NEXT EQUAL -1)
				string (SUBSTRING "${LBAL_REST}" 0 ${LBAL_NEXT} LBAL_REST)
			endif ()

			if (LBAL_REST MATCHES "LBAL_FP_SMOKE")
				set (LBAL_SMOKE 1)
			endif ()
		else ()
			set (LBAL_KIND NONE)
		endif ()

		list (APPEND LBAL_FN_TOKENS "${LBAL_STD_TAG}|${LBAL_NAME}|${LBAL_TAG}|${LBAL_KIND}|${LBAL_SMOKE}")
	endforeach ()
endforeach ()

foreach (LBAL_STD IN LISTS LBAL_FN_STANDARDS)
	set (LBAL_KEY_STD "${LBAL_FN_KEY_BASE};${LBAL_STD}")
	string (SHA1 LBAL_VALUES_KEY "${LBAL_KEY_STD};values")
	set (LBAL_VALUES_ENTRY "LBAL_FN_CACHE_cxx${LBAL_STD}_values")

	#	Find which tokens are `0` without running anything: each value is
	#	embedded as a string in a library, then read back.
	if (DEFINED CACHE{${LBAL_VALUES_ENTRY}} AND "$CACHE{${LBAL_VALUES_ENTRY}}" MATCHES "^${LBAL_VALUES_KEY}\\|(.*)$")
		set (LBAL_ZERO_TOKENS "${CMAKE_MATCH_1}")
	else ()
		set (LBAL_SOURCE "#include <lucenaBAL/lucenaBAL.hpp>\n#define LBAL_FN_STR2(x) #x\n#define LBAL_FN_STR(x) LBAL_FN_STR2(x)\n")

		foreach (LBAL_ENTRY IN LISTS LBAL_FN_TOKENS)
			string (REPLACE "|" ";" LBAL_FIELDS "${LBAL_ENTRY}")
			list (GET LBAL_FIELDS 0 LBAL_STD_TAG)
			list (GET LBAL_FIELDS 1 LBAL_NAME)
			set (LBAL_TOKEN "LBAL_${LBAL_STD_TAG}_${LBAL_NAME}")
			string (APPEND LBAL_SOURCE "extern const char lbal_fn_${LBAL_TOKEN}[] = \"LBAL_FN:${LBAL_TOKEN}=\" LBAL_FN_STR(${LBAL_TOKEN});\n")
		endforeach ()

		set (LBAL_LIBRARY "${CMAKE_CURRENT_BINARY_DIR}/lbalFalseNegative-cxx${LBAL_STD}/values.lib")
		lbal_fn_try (LBAL_OK ${LBAL_STD} "${LBAL_SOURCE}" COPY ${LBAL_LIBRARY})

		if (NOT LBAL_OK)
			message (FATAL_ERROR "False-negative tests: couldn’t read the token values for C++${LBAL_STD}")
		endif ()

		file (STRINGS ${LBAL_LIBRARY} LBAL_VALUES REGEX "LBAL_FN:LBAL_[A-Z0-9_]+=")
		set (LBAL_ZERO_TOKENS)

		foreach (LBAL_VALUE IN LISTS LBAL_VALUES)
			if (LBAL_VALUE MATCHES "LBAL_FN:(LBAL_[A-Z0-9_]+)=0$")
				list (APPEND LBAL_ZERO_TOKENS ${CMAKE_MATCH_1})
			endif ()
		endforeach ()

		set (${LBAL_VALUES_ENTRY} "${LBAL_VALUES_KEY}|${LBAL_ZERO_TOKENS}" CACHE INTERNAL "")
	endif ()

	#	A fragment that doesn’t compile under the strict options, with nothing
	#	forced, would make every forced try fail, so check that first.
	set (LBAL_BROKEN_TAGS)
	set (LBAL_FRAGMENT_INCLUDES)

	foreach (LBAL_TAG IN LISTS LBAL_FN_STANDARD_TAGS)
		file (SHA1 "${LBAL_FN_TESTS_DIR}/fragments/lbalFalsePositiveTest-${LBAL_TAG}.inc" LBAL_FRAGMENT_HASH)
		lbal_fn_cached_try (
			LBAL_OK
			"cxx${LBAL_STD}_baseline_${LBAL_TAG}"
			"${LBAL_KEY_STD};baseline;${LBAL_TAG};${LBAL_FRAGMENT_HASH}"
			${LBAL_STD}
			"#include \"lbalFalsePositiveTest.hpp\"\n#include \"fragments/lbalFalsePositiveTest-${LBAL_TAG}.inc\"\n"
		)

		if (NOT LBAL_OK)
			list (APPEND LBAL_BROKEN_TAGS ${LBAL_TAG})
			message (WARNING "False-negative tests: fragments/lbalFalsePositiveTest-${LBAL_TAG}.inc doesn’t compile in C++${LBAL_STD} with the strict options, so it’s left out and its gtest probes are reported as skipped")
		else ()
			string (APPEND LBAL_FRAGMENT_INCLUDES "#include \"fragments/lbalFalsePositiveTest-${LBAL_TAG}.inc\"\n")
		endif ()
	endforeach ()

	#	With batching, compile every uncached forced-token try first, in one
	#	parallel build; the loop below then finds them all in the cache.
	if (LBAL_FN_BATCH)
		set (LBAL_PENDING_ENTRIES)
		set (LBAL_PENDING_HASHES)
		set (LBAL_PENDING_CONTENTS)
		set (LBAL_PENDING_HARD)

		foreach (LBAL_ENTRY IN LISTS LBAL_FN_TOKENS)
			string (REPLACE "|" ";" LBAL_FIELDS "${LBAL_ENTRY}")
			list (GET LBAL_FIELDS 0 LBAL_STD_TAG)
			list (GET LBAL_FIELDS 1 LBAL_NAME)
			list (GET LBAL_FIELDS 2 LBAL_TAG)
			list (GET LBAL_FIELDS 3 LBAL_KIND)
			list (GET LBAL_FIELDS 4 LBAL_SMOKE)
			set (LBAL_TOKEN "LBAL_${LBAL_STD_TAG}_${LBAL_NAME}")

			if (LBAL_KIND STREQUAL "NONE" OR LBAL_SMOKE OR NOT LBAL_TOKEN IN_LIST LBAL_ZERO_TOKENS)
				continue ()
			endif ()

			if (LBAL_KIND STREQUAL "SOFT" AND LBAL_TAG IN_LIST LBAL_BROKEN_TAGS)
				continue ()
			endif ()

			lbal_fn_probe_spec (LBAL_SPEC "${LBAL_KEY_STD}" ${LBAL_STD} ${LBAL_TOKEN} ${LBAL_TAG} ${LBAL_NAME} ${LBAL_KIND})
			string (SHA1 LBAL_HASH "${LBAL_SPEC_KEY}")

			if (DEFINED CACHE{LBAL_FN_CACHE_${LBAL_SPEC_ENTRY}} AND "$CACHE{LBAL_FN_CACHE_${LBAL_SPEC_ENTRY}}" MATCHES "^${LBAL_HASH}\\|")
				continue ()
			endif ()

			list (APPEND LBAL_PENDING_ENTRIES ${LBAL_SPEC_ENTRY})
			list (APPEND LBAL_PENDING_HASHES ${LBAL_HASH})
			list (APPEND LBAL_PENDING_CONTENTS "${LBAL_SPEC_CONTENT}")

			if (LBAL_KIND STREQUAL "HARD")
				list (APPEND LBAL_PENDING_HARD 1)
			else ()
				list (APPEND LBAL_PENDING_HARD 0)
			endif ()
		endforeach ()

		if (LBAL_PENDING_ENTRIES)
			lbal_fn_batch (LBAL_BATCHED ${LBAL_STD} LBAL_PENDING)
		endif ()
	endif ()

	#	Try each zero-valued token’s probe with the token forced on.
	set (LBAL_SOFT_LIST)
	set (LBAL_HARD_LIST)
	set (LBAL_NONE_LIST)
	set (LBAL_BROKEN_LIST)
	set (LBAL_FORCE)
	set (LBAL_TRIED 0)
	set (LBAL_COMPILED 0)

	foreach (LBAL_ENTRY IN LISTS LBAL_FN_TOKENS)
		string (REPLACE "|" ";" LBAL_FIELDS "${LBAL_ENTRY}")
		list (GET LBAL_FIELDS 0 LBAL_STD_TAG)
		list (GET LBAL_FIELDS 1 LBAL_NAME)
		list (GET LBAL_FIELDS 2 LBAL_TAG)
		list (GET LBAL_FIELDS 3 LBAL_KIND)
		list (GET LBAL_FIELDS 4 LBAL_SMOKE)
		set (LBAL_TOKEN "LBAL_${LBAL_STD_TAG}_${LBAL_NAME}")

		if (LBAL_KIND STREQUAL "NONE")
			string (APPEND LBAL_NONE_LIST " \\\n  X(${LBAL_STD_TAG}, ${LBAL_NAME})")
			continue ()
		endif ()

		#	0: doesn’t compile (or wasn’t tried); 1: compiles; 2: can’t tell
		set (LBAL_STATE 0)

		if (LBAL_TOKEN IN_LIST LBAL_ZERO_TOKENS AND NOT LBAL_SMOKE)
			if (LBAL_KIND STREQUAL "SOFT" AND LBAL_TAG IN_LIST LBAL_BROKEN_TAGS)
				set (LBAL_STATE 2)
			else ()
				lbal_fn_probe_spec (LBAL_SPEC "${LBAL_KEY_STD}" ${LBAL_STD} ${LBAL_TOKEN} ${LBAL_TAG} ${LBAL_NAME} ${LBAL_KIND})
				lbal_fn_cached_try (
					LBAL_OK
					${LBAL_SPEC_ENTRY}
					"${LBAL_SPEC_KEY}"
					${LBAL_STD}
					"${LBAL_SPEC_CONTENT}"
					OPTIONS ${LBAL_SPEC_EXTRA}
				)
				math (EXPR LBAL_TRIED "${LBAL_TRIED} + 1")

				if (LBAL_OK)
					set (LBAL_STATE 1)
					math (EXPR LBAL_COMPILED "${LBAL_COMPILED} + 1")

					if (LBAL_KIND STREQUAL "SOFT")
						string (APPEND LBAL_FORCE "#undef ${LBAL_TOKEN}\n#define ${LBAL_TOKEN} 1\n")
					endif ()
				endif ()
			endif ()
		endif ()

		#	A broken fragment isn’t included in the executable, so its gtest
		#	probes get their own list, which needs no probe function.
		if (LBAL_KIND STREQUAL "SOFT" AND LBAL_TAG IN_LIST LBAL_BROKEN_TAGS)
			set (LBAL_STATE 2)
			set (LBAL_LIST BROKEN)
		else ()
			set (LBAL_LIST ${LBAL_KIND})
		endif ()

		string (APPEND LBAL_${LBAL_LIST}_LIST " \\\n  X(${LBAL_STD_TAG}, ${LBAL_NAME}, ${LBAL_STATE}, ${LBAL_SMOKE})")
	endforeach ()

	list (LENGTH LBAL_ZERO_TOKENS LBAL_ZEROS)
	message (STATUS "False-negative tests, C++${LBAL_STD}: ${LBAL_ZEROS} tokens are 0; ${LBAL_TRIED} probes tried, ${LBAL_COMPILED} compiled")

	#	The generated headers are only rewritten when they change.
	set (LBAL_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/lbalFalseNegative-cxx${LBAL_STD}")
	file (
		CONFIGURE OUTPUT "${LBAL_GENERATED_DIR}/lbalFalseNegative.hpp"
		CONTENT "//	Generated by lbalFalseNegative.cmake; don’t edit.\n#pragma once\n\n//	X(std, name, state, smoke); state is 0 (doesn’t compile), 1 (compiles)\n//	or 2 (can’t tell).\n#define LBAL_FN_SOFT(X)${LBAL_SOFT_LIST}\n\n#define LBAL_FN_HARD(X)${LBAL_HARD_LIST}\n\n//	Gtest probes in fragments that don’t compile in this mode; always state 2.\n#define LBAL_FN_BROKEN(X)${LBAL_BROKEN_LIST}\n\n//	X(std, name)\n#define LBAL_FN_NONE(X)${LBAL_NONE_LIST}\n"
		@ONLY
	)
	file (
		CONFIGURE OUTPUT "${LBAL_GENERATED_DIR}/lbalFalseNegativeForce.hpp"
		CONTENT "//	Generated by lbalFalseNegative.cmake; don’t edit.\n//	Forces on the tokens whose gtest probes compiled while the token was 0.\n${LBAL_FORCE}"
		@ONLY
	)

	file (
		CONFIGURE OUTPUT "${LBAL_GENERATED_DIR}/lbalFalseNegativeFragments.hpp"
		CONTENT "//	Generated by lbalFalseNegative.cmake; don’t edit.\n//	The false-positive fragments that compile in this mode.\n${LBAL_FRAGMENT_INCLUDES}"
		@ONLY
	)

	set (LBAL_FN_TEST lbalFalseNegativeTest-cxx${LBAL_STD})
	add_executable (${LBAL_FN_TEST} ${LBAL_FN_TESTS_DIR}/lbalFalseNegativeTest.cpp)
	lbal_configure_probe_target (${LBAL_FN_TEST} ${LBAL_STD} "false-negative")
	target_include_directories (${LBAL_FN_TEST} PRIVATE ${LBAL_GENERATED_DIR})
	target_compile_definitions (${LBAL_FN_TEST} PRIVATE ${LBAL_PROBE_STRICT_DEFINITIONS})
	target_compile_options (${LBAL_FN_TEST} PRIVATE ${LBAL_PROBE_STRICT_OPTIONS})
	target_link_libraries (${LBAL_FN_TEST} PRIVATE gtest_main)

	if (LBAL_HAVE_STDCXXEXP)
		target_link_libraries (${LBAL_FN_TEST} PRIVATE stdc++exp)
	endif ()

	#	The settings of the hand-made Xcode project that `lbalTest` gets, but no
	#	hardening mode: the tokens to force come from the `try_compile`s above,
	#	which don’t have it, and with it a forced `HARDENED_*` probe would pass
	#	and report a false negative.
	lucena_target_defaults (${LBAL_FN_TEST} NO_HARDENING)

	gtest_discover_tests (
		${LBAL_FN_TEST}
		TEST_PREFIX "cxx${LBAL_STD}."
		DISCOVERY_TIMEOUT ${LBAL_GTEST_DISCOVERY_TIMEOUT}
	)
endforeach ()
