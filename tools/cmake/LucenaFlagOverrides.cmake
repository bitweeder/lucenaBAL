#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaFlagOverrides.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	The per-configuration optimization levels of Lucena’s shared Xcode
	configuration files, as CMake’s defaults; see `LucenaTargetDefaults.cmake`.
	A target can’t take an option out of CMake’s per-configuration flags, so
	these replace the defaults themselves: a top-level project names this file
	in `CMAKE_USER_MAKE_RULES_OVERRIDE_<LANG>` before `project()`, and CMake
	includes it once it knows the compiler, just before it fills in
	`CMAKE_<LANG>_FLAGS_<CONFIG>` from the `_INIT` values.

	Only the optimization option changes; everything else CMake puts there
	(`-DNDEBUG`, `-g`, `/Ob…`) stays:

	                  GCC, Clang, AppleClang     MSVC, clang-cl
	  Debug           unchanged                  unchanged
	  Release         `-O3` → `-Os`              `/O2` → `/O1`
	  RelWithDebInfo  `-O2` → `-Os`              `/O2` → `/O1`
	  MinSizeRel      `-Os` → `-Oz`              `/O1`, unchanged

	`/O1` is what clang-cl turns into `-Os`, and MSVC has nothing smaller.
	GCC before 12 has no `-Oz`, so it keeps `-Os`.

	Under Xcode, CMake moves the option into `GCC_OPTIMIZATION_LEVEL`, but it
	doesn’t recognize `-Oz`: it would leave it in the flags, after an `-O0`.
	So MinSizeRel gets `-Os` there, and `lucena_target_defaults` sets `z`
	itself; targets that don’t call it (GoogleTest) build MinSizeRel at
	`-Os` under Xcode.

	The defaults only fill an empty cache, so an existing build directory
	keeps its flags until it’s configured afresh (`cmake --fresh`).

	FIXME (Claude) Like `LucenaTargetDefaults.cmake`, a candidate for
	lucenaWorkflows.

#]]

foreach (LUCENA_lang IN ITEMS C CXX)
	if (NOT DEFINED CMAKE_${LUCENA_lang}_COMPILER_ID
			OR NOT DEFINED CMAKE_${LUCENA_lang}_FLAGS_RELEASE_INIT)
		continue ()
	endif ()

	set (LUCENA_id "${CMAKE_${LUCENA_lang}_COMPILER_ID}")

	if (CMAKE_${LUCENA_lang}_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC"
			OR LUCENA_id STREQUAL "MSVC")
		set (LUCENA_release "/O1")
		set (LUCENA_relwithdebinfo "/O1")
		set (LUCENA_minsizerel "/O1")
		set (LUCENA_pattern "/O[0-9a-z]")
	elseif (LUCENA_id MATCHES "^(GNU|Clang|AppleClang)$")
		set (LUCENA_release "-Os")
		set (LUCENA_relwithdebinfo "-Os")
		set (LUCENA_minsizerel "-Oz")

		#	See the header for Xcode.
		if (CMAKE_GENERATOR STREQUAL "Xcode"
				OR (LUCENA_id STREQUAL "GNU"
					AND CMAKE_${LUCENA_lang}_COMPILER_VERSION VERSION_LESS 12))
			set (LUCENA_minsizerel "-Os")
		endif ()

		set (LUCENA_pattern "-O[0-9a-z]?")
	else ()
		continue ()
	endif ()

	#	Swap the option where it stands, so the others keep their order. Only
	#	a whole option matches, so `/Ob1` isn’t touched.
	foreach (LUCENA_config IN ITEMS RELEASE RELWITHDEBINFO MINSIZEREL)
		string (TOLOWER "${LUCENA_config}" LUCENA_key)
		set (LUCENA_var CMAKE_${LUCENA_lang}_FLAGS_${LUCENA_config}_INIT)

		if ("${${LUCENA_var}}" MATCHES "(^| )${LUCENA_pattern}( |$)")
			string (
				REGEX REPLACE "(^| )${LUCENA_pattern}( |$)"
				"\\1${LUCENA_${LUCENA_key}}\\2"
				${LUCENA_var} "${${LUCENA_var}}"
			)
		else ()
			string (STRIP "${LUCENA_${LUCENA_key}} ${${LUCENA_var}}" ${LUCENA_var})
		endif ()
	endforeach ()
endforeach ()
