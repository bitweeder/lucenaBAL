#[[#############################################################################

    Lucena Build Abstraction Library
    “lbalTargets.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	The parts of the hand-made Xcode project (`tools/proj/Xcode`) that are
	specific to lucenaBAL; the shared xcconfig settings are in
	lucenaWorkflows’ `LucenaTargetDefaults`, included first. Both apply with every
	generator; the `xcode` preset in `CMakePresets.json` generates the Xcode
	project.

	Every lucenaBAL target that builds code calls `lucena_target_defaults`
	(see that file) for the shared settings.

	lbal_test_settings (<target>)
		Those settings, plus what `lbalTest-macOS-d` has on top, with every
		generator: its prefix header (`lbalTest-prefix-macOS.hpp`, which
		includes `lbalTestConfig.hpp` and `lucenaBAL.hpp`), precompiled, and the
		test’s own packaging identity (`Private/lbalTest.xcconfig`). Under
		Xcode, also the two project-level settings below.

#]]

include_guard (GLOBAL)

function (lbal_test_settings LBAL_target)
	lucena_target_defaults (${LBAL_target})

	#	The library’s packaging identity (see the root `CMakeLists.txt`) yields
	#	to the test’s; a second `-D` with another value would warn.
	set_property (TARGET ${LBAL_target} PROPERTY LBAL_PACKAGING_OVERRIDE ON)
	target_compile_definitions (
		${LBAL_target}
		PRIVATE
			LBAL_PACKAGING_PRODUCT_IDENTIFIER="lbalTest"
			LBAL_PACKAGING_SIGNATURE="lbat"
			LBAL_PACKAGING_PREFIX="lbat"
			"LBAL_PACKAGING_DESCRIPTION=\"Unit tests for the Lucena Build Abstraction Library.\""
	)

	if (CMAKE_GENERATOR STREQUAL "Xcode")
		#	`Private/lbalTest.xcconfig`, and two settings the project file
		#	itself sets at project level (Xcode’s recommended-settings upgrade).
		set_target_properties (
			${LBAL_target}
			PROPERTIES
				XCODE_ATTRIBUTE_GCC_DYNAMIC_NO_PIC NO
				XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_GENERATE_SWIFT_ASSET_SYMBOL_EXTENSIONS YES
				XCODE_ATTRIBUTE_STRING_CATALOG_GENERATE_SYMBOLS YES
		)
	endif ()

	#	The prefix header, force-included ahead of every source and precompiled.
	target_precompile_headers (
		${LBAL_target}
		PRIVATE
			"${PROJECT_SOURCE_DIR}/tests/lbalTestConfig.hpp"
			<lucenaBAL/lucenaBAL.hpp>
	)
endfunction ()
