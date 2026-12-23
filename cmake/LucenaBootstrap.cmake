#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaBootstrap.cmake”
    Copyright © 2018 Lucena

	Fetches lucenaWorkflows’ CMake modules and puts them on
	`CMAKE_MODULE_PATH`. Maintained by the lucenaRepoT template; change the
	version with `tools/copier-update.sh --data workflows_ref=<tag>`, or for
	one build with `-DLUCENA_WORKFLOWS_REF=<tag>`. To build offline or against
	a local checkout, configure with
	`-DFETCHCONTENT_SOURCE_DIR_LUCENAWORKFLOWS=<path>`.

#]]

include_guard (GLOBAL)

include (FetchContent)

set (
	LUCENA_WORKFLOWS_REF "v2"
	CACHE STRING "The lucenaWorkflows version whose CMake modules to use"
)

FetchContent_Declare (
	lucenaWorkflows
	GIT_REPOSITORY https://github.com/bitweeder/lucenaWorkflows.git
	GIT_TAG ${LUCENA_WORKFLOWS_REF}
	GIT_SHALLOW TRUE
)

#	lucenaWorkflows has no top-level `CMakeLists.txt`, so this only downloads it.
FetchContent_MakeAvailable (lucenaWorkflows)

list (APPEND CMAKE_MODULE_PATH "${lucenaworkflows_SOURCE_DIR}/cmake")
