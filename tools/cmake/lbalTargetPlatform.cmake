#[[#############################################################################

    Lucena Build Abstraction Library
    “lbalTargetPlatform.cmake”
    Copyright © 2019-2026 Lucena
    All Rights Reserved

    This file is distributed under the University of Illinois Open Source
    License. See LICENSE.md for details.

	Sets the platform definitions lucenaBAL’s headers need on a target, from
	the configuring project’s `CMAKE_SYSTEM_NAME` and `CMAKE_OSX_SYSROOT`.

	The installed package is the same for every platform, so these can’t be
	baked into the exported target: `lucenaBALConfig.cmake` calls
	`lbal_target_platform` on the imported target in the consumer’s own
	configure, and `CMakeLists.txt` calls it with `BUILD_INTERFACE` for the
	build tree (tests, examples and `add_subdirectory` users).

	lbal_target_platform(<target> <BUILD_INTERFACE|PLAIN>)

#]]

include_guard (GLOBAL)

function (lbal_target_platform LBAL_target LBAL_wrap)
	set (LBAL_defs)

	# SEEME (bitweeder) tvOS, watchOS and visionOS share the iOS path in the
	# headers, so they report as LBAL_TARGET_OS_IOS; only `LBAL_PACKAGING_API`
	# keeps the real name. A Simulator build is recognized from the sysroot
	# (e.g. `-DCMAKE_OSX_SYSROOT=iphonesimulator`) and also sets
	# LBAL_TARGET_OS_IOS_SIM. With the Xcode generator, the sysroot must be
	# chosen when configuring: switching SDKs inside Xcode afterwards can’t
	# change these definitions.
	if ("${CMAKE_SYSTEM_NAME}" STREQUAL "Darwin")
		list (APPEND LBAL_defs
			LBAL_PACKAGING_API="macOS"
			LBAL_TARGET_OS_MACOS=1)
	elseif ("${CMAKE_SYSTEM_NAME}" MATCHES "^(iOS|tvOS|watchOS|visionOS)$")
		list (APPEND LBAL_defs
			LBAL_PACKAGING_API="${CMAKE_SYSTEM_NAME}"
			LBAL_TARGET_OS_IOS=1)

		if ("${CMAKE_OSX_SYSROOT}" MATCHES "[Ss]imulator")
			list (APPEND LBAL_defs LBAL_TARGET_OS_IOS_SIM=1)
		endif()
	elseif ("${CMAKE_SYSTEM_NAME}" MATCHES "Windows")
		list (APPEND LBAL_defs
			LBAL_PACKAGING_API="WinAPI"
			LBAL_TARGET_OS_WINAPI=1)
	elseif ("${CMAKE_SYSTEM_NAME}" MATCHES "Linux" OR
			"${CMAKE_SYSTEM_NAME}" MATCHES "FreeBSD" OR
			"${CMAKE_SYSTEM_NAME}" MATCHES "NetBSD" OR
			"${CMAKE_SYSTEM_NAME}" MATCHES "OpenBSD")
		list (APPEND LBAL_defs
			LBAL_PACKAGING_API="X11"
			LBAL_TARGET_OS_X11=1)
	else()
		message (FATAL_ERROR "lucenaBAL does not appear to support this platform (${CMAKE_SYSTEM_NAME})")
	endif()

	if ("${LBAL_wrap}" STREQUAL "BUILD_INTERFACE")
		list (TRANSFORM LBAL_defs PREPEND "$<BUILD_INTERFACE:")
		list (TRANSFORM LBAL_defs APPEND ">")
	elseif (NOT "${LBAL_wrap}" STREQUAL "PLAIN")
		message (FATAL_ERROR "lbal_target_platform: the second argument must be BUILD_INTERFACE or PLAIN")
	endif()

	target_compile_definitions (${LBAL_target} INTERFACE ${LBAL_defs})
endfunction()
