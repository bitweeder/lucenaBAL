#[[#############################################################################

    Lucena Build Abstraction Library
    “CMakeLists.txt” (install test consumer)
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	A minimal client of an installed lucenaBAL, built by the
	`lbalInstall.FindPackage` test (`lucena_add_install_test`) and by CI's
	package check against the unpacked archive (the `consumer-dir` given to
	lucenaWorkflows' `cmake-matrix.yml` in `.github/workflows/main.yml`). It
	uses only what a real client would: `find_package` and the imported
	target.

	`LBAL_EXPECTED_API` is the `LBAL_PACKAGING_API` value the package should
	give this platform; the source checks it at compile time.

#]]

cmake_minimum_required (VERSION 3.30...4.3.2)

project (lbalInstallConsumer LANGUAGES CXX)

find_package (lucenaBAL 3 CONFIG REQUIRED)

add_executable (lbalInstallConsumer lbalInstallConsumer.cpp)
target_link_libraries (lbalInstallConsumer PRIVATE lucenaBAL::lucenaBAL)

if (DEFINED LBAL_EXPECTED_API)
	target_compile_definitions (
		lbalInstallConsumer
		PRIVATE
			LBAL_EXPECTED_API="${LBAL_EXPECTED_API}"
	)
endif()

# lucenaBAL’s headers are UTF-8; without this, MSVC reads them in the system
# code page.
target_compile_options (
	lbalInstallConsumer
	PRIVATE
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>
)
