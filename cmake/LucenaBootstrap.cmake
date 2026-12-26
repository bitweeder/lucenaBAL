#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaBootstrap.cmake”
    Copyright © 2018 Lucena

	Fetches lucenaWorkflows’ CMake modules and puts them on
	`CMAKE_MODULE_PATH`. Maintained by the lucenaRepoT template; change the
	version with `tools/copier-update.sh --data workflows_ref=<tag>`, or for
	one build with `-DLUCENA_WORKFLOWS_REF=<tag>`. To fetch them from
	somewhere other than GitHub, such as a mirror, configure with
	`-DLUCENA_WORKFLOWS_REPOSITORY=<url>`. To build offline or against a local
	checkout, configure with
	`-DFETCHCONTENT_SOURCE_DIR_LUCENAWORKFLOWS=<path>`.

#]]

include_guard (GLOBAL)

include (FetchContent)

set (
	LUCENA_WORKFLOWS_REF "v2"
	CACHE STRING "The lucenaWorkflows version whose CMake modules to use"
)

set (
	LUCENA_WORKFLOWS_REPOSITORY "https://github.com/bitweeder/lucenaWorkflows.git"
	CACHE STRING "The Git repository to fetch lucenaWorkflows from"
)

#	A tag such as `v2` moves to each new release, but CMake never looks at a tag
#	again once it has fetched it, so an existing build directory would keep its
#	old modules. Fetch the tag here, and check it out in case it moved. If that
#	fails (e.g. offline), the modules already there are used.
set (_lucena_source_dir "${FETCHCONTENT_BASE_DIR}/lucenaworkflows-src")

if (
	EXISTS "${_lucena_source_dir}/.git"
	AND NOT FETCHCONTENT_SOURCE_DIR_LUCENAWORKFLOWS
	AND NOT FETCHCONTENT_FULLY_DISCONNECTED
	AND NOT FETCHCONTENT_UPDATES_DISCONNECTED
	AND NOT FETCHCONTENT_UPDATES_DISCONNECTED_LUCENAWORKFLOWS
)
	find_package (Git QUIET)
	set (_lucena_tag "refs/tags/${LUCENA_WORKFLOWS_REF}")

	#	Only a tag needs this: a commit can’t move.
	execute_process (
		COMMAND "${GIT_EXECUTABLE}" show-ref --verify --quiet "${_lucena_tag}"
		WORKING_DIRECTORY "${_lucena_source_dir}"
		RESULT_VARIABLE _lucena_result
		OUTPUT_QUIET
		ERROR_QUIET
	)

	if (_lucena_result EQUAL 0)
		execute_process (
			COMMAND "${CMAKE_COMMAND}" -E env GIT_TERMINAL_PROMPT=0
				"${GIT_EXECUTABLE}" fetch --quiet --force --depth 1 --no-tags
				origin "+${_lucena_tag}:${_lucena_tag}"
			WORKING_DIRECTORY "${_lucena_source_dir}"
			RESULT_VARIABLE _lucena_result
			TIMEOUT 15
			OUTPUT_QUIET
			ERROR_QUIET
		)

		if (_lucena_result EQUAL 0)
			execute_process (
				COMMAND "${GIT_EXECUTABLE}" checkout --quiet --detach "${_lucena_tag}"
				WORKING_DIRECTORY "${_lucena_source_dir}"
				RESULT_VARIABLE _lucena_result
				OUTPUT_QUIET
				ERROR_QUIET
			)
		endif ()

		if (NOT _lucena_result EQUAL 0)
			message (STATUS "Couldn't update lucenaWorkflows ${LUCENA_WORKFLOWS_REF}; using the copy already fetched")
		endif ()
	endif ()

	unset (_lucena_result)
	unset (_lucena_tag)
endif ()

unset (_lucena_source_dir)

FetchContent_Declare (
	lucenaWorkflows
	GIT_REPOSITORY "${LUCENA_WORKFLOWS_REPOSITORY}"
	GIT_TAG ${LUCENA_WORKFLOWS_REF}
	GIT_SHALLOW TRUE
)

#	lucenaWorkflows has no top-level `CMakeLists.txt`, so this only downloads it.
FetchContent_MakeAvailable (lucenaWorkflows)

list (APPEND CMAKE_MODULE_PATH "${lucenaworkflows_SOURCE_DIR}/cmake")
