#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaBootstrap.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	Fetches the shared CMake modules from lucenaWorkflows
	(<https://github.com/bitweeder/lucenaWorkflows>) and puts them on
	`CMAKE_MODULE_PATH`; each module's header documents it. The same file is
	what the lucenaRepoT template writes for new projects.

	The version follows lucenaWorkflows' major tag, as the workflows in
	`.github/workflows/` do; `-DLUCENA_WORKFLOWS_REF=<tag>` picks another for
	one build. To configure offline, or against a local checkout (e.g. to try
	unreleased modules), pass `-DFETCHCONTENT_SOURCE_DIR_LUCENAWORKFLOWS=<path>`.
	The installed package doesn't need it: it carries its own copy of
	`LucenaTargetPlatform.cmake`.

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
