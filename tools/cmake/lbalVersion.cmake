#[[#############################################################################

    Lucena Build Abstraction Library
    “lbalVersion.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	lucenaBAL’s version, included by the root `CMakeLists.txt` before
	`project()`. CI keeps it current: `.github/workflows/version.yml` bumps it
	when a pull request is merged into `main`, and `release.yml` sets it for a
	release, both through lucenaWorkflows’ `LucenaSetVersion.cmake`, which
	rewrites the `PROJECT_VERSION_*` lines below. Keep each of them on one
	line, in this form.

	`LUCENA_GENERATED_FILES` lists the files generated from it, as template
	and output pairs: every configure regenerates them
	(`lucena_generate_files`), and so does `LucenaSetVersion.cmake`.

#]]

set (PROJECT_VERSION_MAJOR 3)
set (PROJECT_VERSION_MINOR 0)
set (PROJECT_VERSION_PATCH 2)
set (PROJECT_VERSION_TWEAK 0)

set (LBAL_ABI_VERSION 2)

set (LUCENA_GENERATED_FILES
	"tools/cmake/lbalGenerated.hpp.in" "include/lucenaBAL/details/lbalGenerated.hpp")
