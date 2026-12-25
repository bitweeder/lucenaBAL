/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalInstallConsumer.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Built against an installed lucenaBAL through `find_package`; see
  `CMakeLists.txt` in this directory. Compiling at all checks the include
  path and the platform definitions (`lbalDefinitionTests.hpp` `#error`s
  without one); the assertions check the platform is the expected one.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <cstdio>
#include <string_view>

static_assert(
    (LBAL_TARGET_OS_MACOS
        + LBAL_TARGET_OS_IOS
        + LBAL_TARGET_OS_WINAPI
        + LBAL_TARGET_OS_X11
        + LBAL_TARGET_OS_EMPTY)
        == 1,
    "exactly one target platform must be set"
);

#if defined(LBAL_EXPECTED_API)
static_assert(
    std::string_view(LBAL_PACKAGING_API) == LBAL_EXPECTED_API,
    "the package set the wrong platform"
);
#endif

int
main() {
  std::printf(
      "lucenaBAL %d.%d.%d for %s\n",
      LBAL_version_major,
      LBAL_version_minor,
      LBAL_version_patch,
      LBAL_PACKAGING_API
  );
  return 0;
}
