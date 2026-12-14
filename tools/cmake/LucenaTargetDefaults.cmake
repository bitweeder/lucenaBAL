#[[#############################################################################

    Lucena Build Abstraction Library
    “LucenaTargetDefaults.cmake”
    Copyright © 2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	lucena_target_defaults (<target> [NO_WARNINGS] [NO_HARDENING])

	Gives a target the settings of Lucena’s shared Xcode configuration files
	(`Common`, `Debug`, `Release`, `macOS`, `Application-POSIX` and
	`Arch Native.xcconfig`, based on Xcode 27.2), on every platform and with
	every generator. They’re meant to always be in play, so a target builds the
	same way from the command line, in a generated Xcode project and in a
	generated Visual Studio solution.

	FIXME (Claude) Nothing here is specific to lucenaBAL; it’s a candidate
	for lucenaWorkflows, with `LucenaFlagOverrides.cmake`. Keep it free of
	`LBAL_` names so it can move as is.

	Each setting reaches the compiler once. Under Xcode it’s the native build
	setting (`XCODE_ATTRIBUTE_*`), so it shows as such in Build Settings; with
	any other generator it’s the equivalent option or definition. Visual Studio
	needs nothing of its own: CMake turns these options, definitions and
	`INTERPROCEDURAL_OPTIMIZATION` into its project properties.

	The settings, everywhere:
	- optimization levels, from `LucenaFlagOverrides.cmake` (see that file),
	  which the top-level project installs before `project()`; under Xcode,
	  CMake turns them into `GCC_OPTIMIZATION_LEVEL`, and `-g` into
	  `GCC_GENERATE_DEBUGGING_SYMBOLS`. CMake doesn’t recognize `-Oz`, so
	  under Xcode the target sets `GCC_OPTIMIZATION_LEVEL` itself, and other
	  targets (GoogleTest) build MinSizeRel at `-Os`.
	- standard library hardening, by library: libc++ by configuration (Debug
	  `debug`, RelWithDebInfo `extensive`, Release and MinSizeRel `fast`; the
	  xcconfigs harden only Debug, at `extensive`, and this is a deliberate
	  change), libstdc++ `_GLIBCXX_ASSERTIONS` and the MSVC STL
	  `_MSVC_STL_HARDENING` in every configuration. `NO_HARDENING` leaves it
	  out, for targets whose results are decided at configure time.
	- LTO in every configuration but Debug: on Apple, full LTO (`-flto`,
	  Xcode’s `LLVM_LTO = YES`; CMake’s IPO gives `-flto=thin` on AppleClang);
	  elsewhere, CMake’s IPO (`/GL` and `/LTCG` with MSVC) where it’s
	  supported. The xcconfigs turn it on in Debug too, which is taken to be an
	  oversight.
	- the warning set: under Xcode, the xcconfigs’ keys; with Clang, the
	  options those keys turn on; with GCC, the ones it has; with MSVC, which
	  the caller gives `/W4`, the return-type error and implicit fallthrough.
	  `NO_WARNINGS` leaves it out, for targets built with warnings as errors.
	- loop unrolling in Release and RelWithDebInfo (none with MSVC)
	- dead stripping in every configuration (`-dead_strip` on Apple, section
	  garbage collection on ELF; MSVC already has `/OPT:REF` in its release
	  configurations)

	Settings are made per target, never with `CMAKE_XCODE_ATTRIBUTE_*` or
	global options, so dependencies built from source (GoogleTest) don’t get
	the warning set. The optimization levels are the exception: they replace
	CMake’s defaults, for every target.

	The configurations follow CMake’s four:
	- Debug: `Debug.xcconfig`
	- Release: `Release.xcconfig`; `-Os` replaces CMake’s `-O3`
	- RelWithDebInfo: Release’s code generation with Debug’s debug info, so a
	  Release problem can be debugged as built, and not stripped on install
	- MinSizeRel: Release tuned for size: `-Oz` and no loop unrolling

	Xcode-only, as they have no meaning elsewhere: the analyzer and
	Objective-C keys, Clang modules (which only affect Objective-C here),
	`DEBUG_INFORMATION_FORMAT`, `COPY_PHASE_STRIP`, `STRIP_INSTALLED_PRODUCT`,
	`ENABLE_NS_ASSERTIONS`, `CODE_SIGN_IDENTITY`, `ARCHS` (CMake already builds
	for the host), `COMBINE_HIDPI_IMAGES`, the `VALIDATE_*` keys and schemes.

	Deliberately not carried over:
	- `ENABLE_USER_SCRIPT_SANDBOXING`: it breaks CMake’s own script phases
	  (ZERO_CHECK, `gtest_discover_tests`); `EAGER_COMPILATION_ALLOW_SCRIPTS`
	  follows from it, so it differs too
	- a tool’s default `INSTALL_PATH` and `SKIP_INSTALL = NO`, which would let
	  `xcodebuild install` install a test; CMake skips targets without
	  `install()`
	- `OBJROOT`, `SYMROOT`, the `Paths.xcconfig` search paths and
	  `macOS.xcconfig`’s `/usr/local` system search paths: CMake owns the build
	  layout and finds dependencies itself
	- `CLANG_CXX_LANGUAGE_STANDARD`, `CLANG_CXX_LIBRARY`, `SDKROOT` and
	  `GCC_VERSION`: CMake sets the language mode (`CXX_STANDARD`), and the
	  rest are the defaults
	- `GCC_PREFIX_HEADER`: a project names its own (`target_precompile_headers`)
	- `MACOSX_DEPLOYMENT_TARGET`: give `CMAKE_OSX_DEPLOYMENT_TARGET` when
	  configuring (a preset can); building for a newer OS than the build machine
	  makes executables that can’t run there
	- preprocessor definitions (`Packaging.xcconfig` and the like): the project
	  sets its own, and `GCC_PREPROCESSOR_DEFINITIONS` would replace CMake’s
	- `GCC_NO_COMMON_BLOCKS`: `-fno-common` is the compilers’ default, and C only
	- Xcode’s own defaults, which any Xcode project gets, and C-only settings

	Including this file under the Xcode generator also sets
	`CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE` to `PRE_TEST`, unless it’s
	already set; see below.

#]]

include_guard (GLOBAL)

include (CheckCXXSymbolExists)
include (CheckIPOSupported)

#	Xcode links an executable unsigned (`-no_adhoc_codesign`) and signs it only
#	after the target’s post-build scripts have run, and Apple silicon kills an
#	unsigned executable on launch. `gtest_discover_tests` runs the test binary
#	from a post-build script by default (`POST_BUILD`), which then fails the
#	build (“Subprocess killed”). Under Xcode, discover the tests when CTest
#	runs instead. Set at the including directory’s scope, so it reaches every
#	`gtest_discover_tests` in its subdirectories.
if (CMAKE_GENERATOR STREQUAL "Xcode"
		AND NOT DEFINED CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE)
	set (CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE PRE_TEST)
endif ()

#	Which standard library the C++ compiler uses, for the hardening switch.
#	`<cstddef>` pulls in each library’s configuration header in every mode.
check_cxx_symbol_exists (_LIBCPP_VERSION cstddef LUCENA_STDLIB_LIBCPP)
check_cxx_symbol_exists (__GLIBCXX__ cstddef LUCENA_STDLIB_LIBSTDCPP)
check_cxx_symbol_exists (_MSVC_STL_VERSION cstddef LUCENA_STDLIB_MSVC_STL)

#	Whether CMake’s IPO works with this toolchain, for LTO off Apple.
if (NOT APPLE AND NOT DEFINED LUCENA_IPO_SUPPORTED)
	check_ipo_supported (
		RESULT LUCENA_ipo_result OUTPUT LUCENA_ipo_output LANGUAGES CXX
	)

	if (NOT LUCENA_ipo_result)
		message (STATUS "LTO is not supported with this toolchain; building without it")
	endif ()

	set (LUCENA_IPO_SUPPORTED ${LUCENA_ipo_result} CACHE INTERNAL "")
endif ()

#	`KEY=VALUE` lists, one per xcconfig section, for Xcode. A value may be a
#	generator expression.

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

#	The options `LUCENA_XCODE_WARNINGS` turns on for C++, in its order, for
#	Clang with any other generator; clang-cl takes them too. The C-only,
#	Objective-C and framework keys have none.
set (LUCENA_CLANG_WARNINGS
	-Wassign-enum
	-Wbool-conversion
	-Wcomma
	-Wconstant-conversion
	-Wdocumentation
	-Wempty-body
	-Wenum-conversion
	-Wfloat-conversion
	-Wimplicit-fallthrough
	-Wsign-conversion
	-Winfinite-recursion
	-Wnon-literal-null-conversion
	-Wconversion
	-Wunreachable-code
	-Wshorten-64-to-32
	-Wmissing-field-initializers
	-Wnewline-eof
	-Wmissing-prototypes
	-Werror=return-type
	-Wmissing-braces
	-Wshadow
	-Wsign-compare
	-Wuninitialized
	$<$<CONFIG:Debug>:-Wconditional-uninitialized>
	-Wunused-function
	-Wunused-label
	-Wunused-parameter
	-Wunused-variable
	-Watomic-implicit-seq-cst
	-Wc++11-extensions
	-Wrange-loop-analysis
	-Wmove
	-Woverloaded-virtual
)

#	GCC’s nearest equivalents. `-Wmissing-declarations` is its C++ form of
#	Clang’s `-Wmissing-prototypes`; `-Wconversion` covers
#	`-Wshorten-64-to-32`. `-Wmissing-braces` is left out: unlike Clang’s, it
#	warns about the usual brace elision in `std::array<int, 2> a{1, 2}`.
set (LUCENA_GCC_WARNINGS
	-Wfloat-conversion
	-Wempty-body
	-Wimplicit-fallthrough
	-Wsign-conversion
	-Wconversion
	-Wmissing-field-initializers
	-Wmissing-declarations
	-Werror=return-type
	-Wshadow
	-Wsign-compare
	-Wuninitialized
	-Wunused-function
	-Wunused-label
	-Wunused-parameter
	-Wunused-variable
	-Woverloaded-virtual
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU"
		AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 12)
	list (APPEND LUCENA_GCC_WARNINGS -Winfinite-recursion)
endif ()

#	MSVC’s: not all control paths return a value (C4715) as an error, and
#	implicit fallthrough (C5262) at level 4. The rest of the set is in `/W4`,
#	which the caller gives.
set (LUCENA_MSVC_WARNINGS
	/we4715
	/w45262
)

#	`Common.xcconfig`, everything else that applies to a target. Clang modules
#	only matter to Xcode: it passes `-fmodules -fno-cxx-modules`, so C++
#	sources don’t use them, and other generators need no flag. The Objective-C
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

#	`macOS.xcconfig`, `Application-POSIX.xcconfig` and the target’s own
#	`DEAD_CODE_STRIPPING`; `ARCHS` (`Arch Native.xcconfig`) is added below
#	unless `CMAKE_OSX_ARCHITECTURES` is set.
set (LUCENA_XCODE_PLATFORM
	COMBINE_HIDPI_IMAGES=YES
	CODE_SIGN_IDENTITY=-
	DEAD_CODE_STRIPPING=YES
)

#	`Debug.xcconfig` and `Release.xcconfig`, with RelWithDebInfo and
#	MinSizeRel derived from them (see the header). Whether to generate debug
#	info comes from CMake’s per-configuration flags, and so does the
#	optimization level, except that CMake doesn’t recognize `-Oz`;
#	`LucenaFlagOverrides.cmake` gives MinSizeRel `-Os` under Xcode, and this
#	sets the level for every configuration, `z` for MinSizeRel.
set (LUCENA_XCODE_CONFIGURATIONS
	"GCC_OPTIMIZATION_LEVEL=$<$<CONFIG:Debug>:0>$<$<CONFIG:Release,RelWithDebInfo>:s>$<$<CONFIG:MinSizeRel>:z>"
	"GCC_UNROLL_LOOPS=$<IF:$<CONFIG:Release,RelWithDebInfo>,YES,NO>"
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

function (lucena_target_defaults LUCENA_target)
	cmake_parse_arguments (PARSE_ARGV 1 LUCENA "NO_WARNINGS;NO_HARDENING" "" "")

	set (LUCENA_xcode FALSE)

	if (CMAKE_GENERATOR STREQUAL "Xcode")
		set (LUCENA_xcode TRUE)
	endif ()

	#	GCC, Clang and AppleClang with their usual options; clang-cl is Clang
	#	with MSVC-style ones.
	set (LUCENA_gnu_frontend FALSE)

	if (CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$"
			AND NOT CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
		set (LUCENA_gnu_frontend TRUE)
	endif ()

	get_target_property (LUCENA_type ${LUCENA_target} TYPE)

	set (LUCENA_linked FALSE)

	if (LUCENA_type MATCHES "^(EXECUTABLE|SHARED_LIBRARY|MODULE_LIBRARY)$")
		set (LUCENA_linked TRUE)
	endif ()

	#	Standard library hardening.
	if (NOT LUCENA_NO_HARDENING)
		if (LUCENA_STDLIB_LIBCPP)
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
		elseif (LUCENA_STDLIB_LIBSTDCPP)
			#	`_GLIBCXX_DEBUG` would change the ABI.
			target_compile_definitions (${LUCENA_target} PRIVATE _GLIBCXX_ASSERTIONS)
		elseif (LUCENA_STDLIB_MSVC_STL)
			target_compile_definitions (${LUCENA_target} PRIVATE _MSVC_STL_HARDENING=1)
		endif ()
	endif ()

	#	LTO, except in Debug.
	if (APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		if (LUCENA_xcode)
			set_property (
				TARGET ${LUCENA_target}
				PROPERTY XCODE_ATTRIBUTE_LLVM_LTO "$<IF:$<CONFIG:Debug>,NO,YES>"
			)
		else ()
			target_compile_options (
				${LUCENA_target} PRIVATE $<$<NOT:$<CONFIG:Debug>>:-flto>
			)

			if (LUCENA_linked)
				target_link_options (
					${LUCENA_target} PRIVATE $<$<NOT:$<CONFIG:Debug>>:-flto>
				)
			endif ()
		endif ()
	elseif (LUCENA_IPO_SUPPORTED)
		set_target_properties (
			${LUCENA_target}
			PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION_RELEASE ON
				INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO ON
				INTERPROCEDURAL_OPTIMIZATION_MINSIZEREL ON
		)
	endif ()

	if (LUCENA_xcode)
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

		return ()
	endif ()

	#	Warnings.
	if (NOT LUCENA_NO_WARNINGS)
		if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
			target_compile_options (${LUCENA_target} PRIVATE ${LUCENA_CLANG_WARNINGS})
		elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
			target_compile_options (${LUCENA_target} PRIVATE ${LUCENA_GCC_WARNINGS})
		elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
			target_compile_options (${LUCENA_target} PRIVATE ${LUCENA_MSVC_WARNINGS})
		endif ()
	endif ()

	if (LUCENA_gnu_frontend)
		#	Loop unrolling.
		target_compile_options (
			${LUCENA_target}
			PRIVATE $<$<CONFIG:Release,RelWithDebInfo>:-funroll-loops>
		)

		#	Dead stripping. ELF needs each function and object in its own
		#	section for the linker to drop it.
		if (APPLE)
			if (LUCENA_linked)
				target_link_options (${LUCENA_target} PRIVATE LINKER:-dead_strip)
			endif ()
		elseif (NOT WIN32)
			target_compile_options (
				${LUCENA_target} PRIVATE -ffunction-sections -fdata-sections
			)

			if (LUCENA_linked)
				target_link_options (${LUCENA_target} PRIVATE LINKER:--gc-sections)
			endif ()
		endif ()
	endif ()
endfunction ()
