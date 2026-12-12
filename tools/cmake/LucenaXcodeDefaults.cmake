#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaXcodeDefaults.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	lucena_apple_target_defaults (<target> [NO_WARNINGS] [NO_HARDENING])

	Gives a target the settings of Lucena's shared Xcode configuration files
	(`Common`, `Debug`, `Release`, `macOS`, `Application-POSIX` and
	`Arch Native.xcconfig`, based on Xcode 27.2), so a project generated with
	`cmake -G Xcode` behaves like a hand-made one built on them. Does nothing
	unless `APPLE`.

	FIXME (bitweeder) Nothing here is specific to lucenaBAL; it's a candidate
	for a `LucenaXcode` module in lucenaWorkflows. Keep it free of `LBAL_`
	names so it can move as is.

	Settings that can change what a build reports are made for every Apple
	generator, so Makefiles and Ninja builds match Xcode; under Xcode they use
	the native build setting, so they show as such in Build Settings:
	- libc++ hardening, by configuration: Debug `debug`, RelWithDebInfo
	  `extensive`, Release and MinSizeRel `fast`. (The xcconfigs harden only
	  Debug, at `extensive`; this is a deliberate change.) `NO_HARDENING` leaves
	  it out, for targets whose results are decided at configure time.
	- full LTO (`-flto`, Xcode's `LLVM_LTO = YES`; not CMake's IPO, which gives
	  `-flto=thin` on AppleClang) in every configuration but Debug. The
	  xcconfigs turn it on in Debug too, which is taken to be an oversight.

	Everything else only shapes the Xcode project and is set as
	`XCODE_ATTRIBUTE_*`, which other generators ignore. The keys are the
	xcconfigs' own, listed below per file so they can be compared with them.
	`NO_WARNINGS` leaves out the warning keys, for targets built with warnings
	as errors.

	Settings are made per target, never with `CMAKE_XCODE_ATTRIBUTE_*`, so
	dependencies built from source (GoogleTest) don't get the warning set.

	The configurations follow CMake's four:
	- Debug: `Debug.xcconfig`
	- Release: `Release.xcconfig`; `-Os` replaces CMake's `-O3`
	- RelWithDebInfo: Release's code generation with Debug's debug info, so a
	  Release problem can be debugged as built, and not stripped on install
	- MinSizeRel: Release tuned for size: `-Oz` and no loop unrolling

	Deliberately not carried over:
	- `ENABLE_USER_SCRIPT_SANDBOXING`: it breaks CMake's own script phases
	  (ZERO_CHECK, `gtest_discover_tests`); `EAGER_COMPILATION_ALLOW_SCRIPTS`
	  follows from it, so it differs too
	- a tool's default `INSTALL_PATH` and `SKIP_INSTALL = NO`, which would let
	  `xcodebuild install` install a test; CMake skips targets without
	  `install()`
	- `OBJROOT`, `SYMROOT`, the `Paths.xcconfig` search paths and
	  `macOS.xcconfig`'s `/usr/local` system search paths: CMake owns the build
	  layout and finds dependencies itself
	- `CLANG_CXX_LANGUAGE_STANDARD`, `CLANG_CXX_LIBRARY`, `SDKROOT` and
	  `GCC_VERSION`: CMake sets the language mode (`CXX_STANDARD`), and the
	  rest are the defaults
	- `GCC_PREFIX_HEADER`: a project names its own (`target_precompile_headers`)
	- `MACOSX_DEPLOYMENT_TARGET`: give `CMAKE_OSX_DEPLOYMENT_TARGET` when
	  configuring (a preset can); building for a newer OS than the build machine
	  makes executables that can't run there
	- preprocessor definitions (`Packaging.xcconfig` and the like): the project
	  sets its own, and `GCC_PREPROCESSOR_DEFINITIONS` would replace CMake's
	- Xcode's own defaults, which any Xcode project gets, and C-only settings

	Including this file under the Xcode generator also sets
	`CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE` to `PRE_TEST`, unless it's
	already set; see below.

#]]

include_guard (GLOBAL)

#	Xcode links an executable unsigned (`-no_adhoc_codesign`) and signs it only
#	after the target's post-build scripts have run, and Apple silicon kills an
#	unsigned executable on launch. `gtest_discover_tests` runs the test binary
#	from a post-build script by default (`POST_BUILD`), which then fails the
#	build ("Subprocess killed"). Under Xcode, discover the tests when CTest
#	runs instead. Set at the including directory's scope, so it reaches every
#	`gtest_discover_tests` in its subdirectories.
if (CMAKE_GENERATOR STREQUAL "Xcode"
		AND NOT DEFINED CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE)
	set (CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE PRE_TEST)
endif ()

#	`KEY=VALUE` lists, one per xcconfig section. A value may be a generator
#	expression.

#	`Common.xcconfig`, warnings: all languages, C++, Objective-C and ARC.
set (LUCENA_XCODE_WARNINGS
	CLANG_WARN_ASSIGN_ENUM=YES
	CLANG_WARN_BLOCK_CAPTURE_AUTORELEASING=YES
	CLANG_WARN_BOOL_CONVERSION=YES
	CLANG_WARN_COMMA=YES
	CLANG_WARN_COMPLETION_HANDLER_MISUSE=YES
	CLANG_WARN_CONSTANT_CONVERSION=YES
	CLANG_WARN_DOCUMENTATION_COMMENTS=YES
	CLANG_WARN_EMPTY_BODY=YES
	CLANG_WARN_ENUM_CONVERSION=YES
	CLANG_WARN_FLOAT_CONVERSION=YES
	CLANG_WARN_FRAMEWORK_INCLUDE_PRIVATE_FROM_PUBLIC=YES
	CLANG_WARN_IMPLICIT_FALLTHROUGH=YES
	CLANG_WARN_IMPLICIT_SIGN_CONVERSION=YES
	CLANG_WARN_INFINITE_RECURSION=YES
	CLANG_WARN_INT_CONVERSION=YES
	CLANG_WARN_NON_LITERAL_NULL_CONVERSION=YES
	CLANG_WARN_QUOTED_INCLUDE_IN_FRAMEWORK_HEADER=YES
	CLANG_WARN_SEMICOLON_BEFORE_METHOD_BODY=YES
	CLANG_WARN_STRICT_PROTOTYPES=YES
	CLANG_WARN_SUSPICIOUS_IMPLICIT_CONVERSION=YES
	CLANG_WARN_UNREACHABLE_CODE=YES
	GCC_TREAT_IMPLICIT_FUNCTION_DECLARATIONS_AS_ERRORS=YES
	GCC_TREAT_INCOMPATIBLE_POINTER_TYPE_WARNINGS_AS_ERRORS=YES
	GCC_WARN_64_TO_32_BIT_CONVERSION=YES
	GCC_WARN_ABOUT_MISSING_FIELD_INITIALIZERS=YES
	GCC_WARN_ABOUT_MISSING_NEWLINE=YES
	GCC_WARN_ABOUT_MISSING_PROTOTYPES=YES
	GCC_WARN_ABOUT_RETURN_TYPE=YES_ERROR
	GCC_WARN_INITIALIZER_NOT_FULLY_BRACKETED=YES
	GCC_WARN_SHADOW=YES
	GCC_WARN_SIGN_COMPARE=YES
	#	`YES_AGGRESSIVE` in `Common`; `Release.xcconfig` lowers it to `YES`.
	"GCC_WARN_UNINITIALIZED_AUTOS=$<IF:$<CONFIG:Debug>,YES_AGGRESSIVE,YES>"
	GCC_WARN_UNUSED_FUNCTION=YES
	GCC_WARN_UNUSED_LABEL=YES
	GCC_WARN_UNUSED_PARAMETER=YES
	GCC_WARN_UNUSED_VARIABLE=YES
	CLANG_WARN_ATOMIC_IMPLICIT_SEQ_CST=YES
	CLANG_WARN_CXX0X_EXTENSIONS=YES
	CLANG_WARN_RANGE_LOOP_ANALYSIS=YES
	CLANG_WARN_SUSPICIOUS_MOVE=YES
	GCC_WARN_HIDDEN_VIRTUAL_FUNCTIONS=YES
	CLANG_WARN_DEPRECATED_OBJC_IMPLEMENTATIONS=YES
	CLANG_WARN_DIRECT_OBJC_ISA_USAGE=YES_ERROR
	CLANG_WARN_OBJC_IMPLICIT_ATOMIC_PROPERTIES=YES
	CLANG_WARN_OBJC_INTERFACE_IVARS=YES
	CLANG_WARN_OBJC_LITERAL_CONVERSION=YES_ERROR
	CLANG_WARN_OBJC_ROOT_CLASS=YES_ERROR
	CLANG_WARN__DUPLICATE_METHOD_MATCH=YES
	GCC_WARN_STRICT_SELECTOR_MATCH=YES
	GCC_WARN_UNDECLARED_SELECTOR=YES
	CLANG_WARN_OBJC_EXPLICIT_OWNERSHIP_TYPE=YES
	CLANG_WARN_OBJC_IMPLICIT_RETAIN_SELF=YES
	CLANG_WARN_OBJC_REPEATED_USE_OF_WEAK=YES
)

#	`Common.xcconfig`, everything else that applies to a target. Clang modules
#	only matter to Xcode: it passes `-fmodules -fno-cxx-modules`, so C++
#	sources don't use them, and other generators need no flag. The Objective-C
#	settings do nothing for C++ and are kept so the lists match the files.
#
#	`BUILD_LIBRARY_FOR_DISTRIBUTION` is left out: `Common` sets it, but
#	a tool resolves it to `NO` (its product type overrides the project level),
#	and a target-level setting would override that and turn it on.
set (LUCENA_XCODE_COMMON
	SCAN_ALL_SOURCE_FILES_FOR_INCLUDES=YES
	VALIDATE_PRODUCT=YES
	VALIDATE_WORKSPACE=YES
	ALWAYS_SEARCH_USER_PATHS=NO
	GCC_NO_COMMON_BLOCKS=YES
	GCC_PRECOMPILE_PREFIX_HEADER=YES
	CLANG_ENABLE_MODULES=YES
	CLANG_ENABLE_MODULE_DEBUGGING=YES
	CLANG_ENABLE_OBJC_ARC=YES
	ENABLE_STRICT_OBJC_MSGSEND=YES
	CLANG_UNDEFINED_BEHAVIOR_SANITIZER_NULLABILITY=YES
	CLANG_ANALYZER_GCD_PERFORMANCE=YES
	CLANG_ANALYZER_LOCALIZABILITY_EMPTY_CONTEXT=YES
	CLANG_ANALYZER_LOCALIZABILITY_NONLOCALIZED=YES
	CLANG_ANALYZER_SECURITY_FLOATLOOPCOUNTER=YES
	CLANG_ANALYZER_SECURITY_INSECUREAPI_RAND=YES
	CLANG_ANALYZER_SECURITY_INSECUREAPI_STRCPY=YES
)

#	`macOS.xcconfig`, `Application-POSIX.xcconfig` and the target's own
#	`DEAD_CODE_STRIPPING`; `ARCHS` (`Arch Native.xcconfig`) is added below
#	unless `CMAKE_OSX_ARCHITECTURES` is set.
set (LUCENA_XCODE_PLATFORM
	COMBINE_HIDPI_IMAGES=YES
	CODE_SIGN_IDENTITY=-
	DEAD_CODE_STRIPPING=YES
)

#	`Debug.xcconfig` and `Release.xcconfig`, with RelWithDebInfo and
#	MinSizeRel derived from them (see the header).
set (LUCENA_XCODE_CONFIGURATIONS
	"GCC_OPTIMIZATION_LEVEL=$<$<CONFIG:Debug>:0>$<$<CONFIG:Release,RelWithDebInfo>:s>$<$<CONFIG:MinSizeRel>:z>"
	"GCC_UNROLL_LOOPS=$<IF:$<CONFIG:Release,RelWithDebInfo>,YES,NO>"
	"GCC_GENERATE_DEBUGGING_SYMBOLS=$<IF:$<CONFIG:Debug,RelWithDebInfo>,YES,NO>"
	"DEBUG_INFORMATION_FORMAT=$<IF:$<CONFIG:Debug,RelWithDebInfo>,dwarf-with-dsym,dwarf>"
	"COPY_PHASE_STRIP=NO"
	"STRIP_INSTALLED_PRODUCT=$<IF:$<CONFIG:RelWithDebInfo>,NO,YES>"
	"ENABLE_NS_ASSERTIONS=$<IF:$<CONFIG:Debug>,YES,NO>"
)

#	libc++ hardening, by configuration, as Xcode names the modes.
set (LUCENA_HARDENING_MODE
	"$<$<CONFIG:Debug>:debug>$<$<CONFIG:RelWithDebInfo>:extensive>$<$<CONFIG:Release,MinSizeRel>:fast>"
)

#	Set each `KEY=VALUE` in the list named by `LUCENA_list_var` as
#	`XCODE_ATTRIBUTE_KEY` on the target.
function (_lucena_xcode_attributes LUCENA_target LUCENA_list_var)
	foreach (LUCENA_entry IN LISTS ${LUCENA_list_var})
		if (NOT LUCENA_entry MATCHES "^([A-Za-z0-9_]+)=(.*)$")
			message (FATAL_ERROR "${LUCENA_list_var}: `${LUCENA_entry}` isn’t KEY=VALUE")
		endif ()

		set_property (
			TARGET ${LUCENA_target}
			PROPERTY XCODE_ATTRIBUTE_${CMAKE_MATCH_1} "${CMAKE_MATCH_2}"
		)
	endforeach ()
endfunction ()

function (lucena_apple_target_defaults LUCENA_target)
	cmake_parse_arguments (PARSE_ARGV 1 LUCENA "NO_WARNINGS;NO_HARDENING" "" "")

	if (NOT APPLE)
		return ()
	endif ()

	set (LUCENA_xcode FALSE)

	if (CMAKE_GENERATOR STREQUAL "Xcode")
		set (LUCENA_xcode TRUE)
	endif ()

	get_target_property (LUCENA_type ${LUCENA_target} TYPE)

	#	Hardening and LTO need Clang with libc++, which Apple's toolchains
	#	always are; gcc on macOS (with libstdc++) is left alone.
	if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		if (NOT LUCENA_NO_HARDENING)
			if (LUCENA_xcode)
				set_property (
					TARGET ${LUCENA_target}
					PROPERTY XCODE_ATTRIBUTE_CLANG_CXX_STANDARD_LIBRARY_HARDENING
						"${LUCENA_HARDENING_MODE}"
				)
			else ()
				target_compile_definitions (
					${LUCENA_target}
					PRIVATE
						$<$<CONFIG:Debug>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG>
						$<$<CONFIG:RelWithDebInfo>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE>
						$<$<CONFIG:Release,MinSizeRel>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_FAST>
				)
			endif ()
		endif ()

		if (LUCENA_xcode)
			set_property (
				TARGET ${LUCENA_target}
				PROPERTY XCODE_ATTRIBUTE_LLVM_LTO "$<IF:$<CONFIG:Debug>,NO,YES>"
			)
		else ()
			target_compile_options (
				${LUCENA_target} PRIVATE $<$<NOT:$<CONFIG:Debug>>:-flto>
			)

			#	An object library isn't linked.
			if (NOT LUCENA_type STREQUAL "OBJECT_LIBRARY")
				target_link_options (
					${LUCENA_target} PRIVATE $<$<NOT:$<CONFIG:Debug>>:-flto>
				)
			endif ()
		endif ()
	endif ()

	if (NOT LUCENA_xcode)
		return ()
	endif ()

	_lucena_xcode_attributes (${LUCENA_target} LUCENA_XCODE_COMMON)
	_lucena_xcode_attributes (${LUCENA_target} LUCENA_XCODE_PLATFORM)
	_lucena_xcode_attributes (${LUCENA_target} LUCENA_XCODE_CONFIGURATIONS)

	if (NOT LUCENA_NO_WARNINGS)
		_lucena_xcode_attributes (${LUCENA_target} LUCENA_XCODE_WARNINGS)
	endif ()

	if (NOT CMAKE_OSX_ARCHITECTURES)
		set_property (
			TARGET ${LUCENA_target} PROPERTY XCODE_ATTRIBUTE_ARCHS "$(NATIVE_ARCH)"
		)
	endif ()

	#	A shared scheme for everything that can be run.
	if (LUCENA_type STREQUAL "EXECUTABLE")
		set_property (TARGET ${LUCENA_target} PROPERTY XCODE_GENERATE_SCHEME ON)
	endif ()
endfunction ()
