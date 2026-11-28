/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “diagnostics_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Compiler diagnostics: scoping a vendor-specific pragma so other compilers
  don’t warn about it, and issuing a portable compile-time warning, which
  plain `#warning` can’t do on every compiler.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <algorithm>
#include <vector>

//! [vendor-pragma]
//	`#pragma warning` means something only to MSVC; elsewhere it’s an unknown
//	pragma, which `-Wall` reports. Scope it, and silence that report, without
//	affecting the rest of the file.
LBAL_DIAGNOSTIC_PUSH
LBAL_DIAGNOSTIC_DISABLE_UNKNOWN_PRAGMAS
#pragma warning(disable : 4127)  //	MSVC: conditional expression is constant

inline bool
always_true() {
  if (sizeof(int) >= 2) {
    return true;
  }

  return false;
}

LBAL_DIAGNOSTIC_POP
//! [vendor-pragma]

//! [compile-time-warning]
//	Report a fallback at compile time, but only when asked to, so a normal
//	build stays warning-free: define `EXAMPLE_REPORT_FALLBACKS` to see it.
#if LBAL_LIBCPP17_STANDARDIZATION_OF_PARALLELISM_TS
  #include <execution>
#elif defined(EXAMPLE_REPORT_FALLBACKS)
LBAL_CPP_WARNING("Parallel algorithms unavailable; using a serial sort")
#endif

inline void
sort_values(std::vector<int>& values) {
#if LBAL_LIBCPP17_STANDARDIZATION_OF_PARALLELISM_TS
  std::sort(std::execution::par, values.begin(), values.end());
#else
  std::sort(values.begin(), values.end());
#endif
}

//! [compile-time-warning]

int
main() {
  std::vector<int> values{3, 1, 2};

  sort_values(values);

  return (always_true() && std::is_sorted(values.begin(), values.end())) ? 0
                                                                         : 1;
}
