/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalFalseNegativeKnown.hpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Known absences for the false-negative tests: tokens that are `0` on purpose
  although their probe compiles, because the implementation itself says the
  feature is incomplete and the probe can’t reach the missing part. Their
  tests are skipped, with the reason given here.

  Add a token only when the implementer documents the gap (a status page or
  release notes); otherwise, tighten the probe or fix the token.

------------------------------------------------------------------------------*/

#pragma once

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <string_view>

namespace lbal_fn {

//	The reason `token` is a known absence, or null.
inline const char*
known_absent(std::string_view token) {
#if LBAL_TARGET_COMPILER_CLANG
  //	Covers Apple clang too. clang 18+ has class-type and floating-point
  //	non-type template arguments, but lists P1907R1 as partial: references to
  //	instantiation-dependent objects and subobjects aren’t fully supported.
  //	`LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS` reports the usable part.
  if (token == "LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FIXES") {
    return "clang lists P1907R1 as only partly implemented; see "
           "LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS";
  }

  //	clang 23 lists P1306R5 as partial: iterating expansion statements
  //	can’t be expanded yet, though the probe’s enumerating form (over a
  //	braced list) works.
  if (token == "LBAL_CPP26_EXPANSION_STATEMENTS") {
    return "clang lists P1306R5 (expansion statements) as only partly "
           "implemented";
  }
#endif

#if LBAL_TARGET_COMPILER_MSVC
  //	Not an implementation gap but a limit of the probe: P1668R1 is about
  //	inline assembly in `constexpr` functions, and MSVC has no inline assembly
  //	on x64 or ARM64, so the probe’s body is skipped and can’t fail.
  if (token == "LBAL_CPP20_CONSTEXPR_INTRINSICS") {
    return "MSVC has no inline assembly on x64 or ARM64, so the P1668R1 probe "
           "can't run there";
  }
#endif

#if LBAL_TARGET_STANDARD_LIBRARY_LIBCPP                                        \
    || LBAL_TARGET_STANDARD_LIBRARY_APPLE_LIBCPP
  //	The C library supplies `<stdbit.h>`, so the probe compiles, but libc++
  //	lists P3370R1, which makes it a C++ header with its own requirements, as
  //	not started. (`<stdckdint.h>` needs no entry: its probe rejects the C
  //	header’s macros.)
  if (token == "LBAL_LIBCPP26_STDBIT_H") {
    return "libc++ lists P3370R1 (C23 library headers) as not implemented; "
           "the C library provides the functions";
  }
  #if _LIBCPP_VERSION < 210000
  //	libc++ 19 and 20 already format chrono types in the C locale unless `L`
  //	is given, as far as the probe can tell, but their status pages list
  //	P2372R3 as in progress; it’s complete from 21.
  if (token == "LBAL_LIBCPP23_FORMAT_LOCALE") {
    return "libc++ before 21 lists P2372R3 (locale handling in chrono "
           "formatters) as in progress";
  }
  #endif
  #if _LIBCPP_VERSION < 220000
  //	libc++ 21 already constrains the `pair`, `tuple`, `optional`, `variant`
  //	and `reference_wrapper` comparisons, so the probe compiles, but its
  //	status page lists P2944R3 as partial until 22.
  if (token == "LBAL_LIBCPP26_CONSTRAINED_EQUALITY") {
    return "libc++ before 22 lists P2944R3 (constrained equality) as only "
           "partly implemented";
  }
  #endif
#endif

  static_cast<void>(token);
  return nullptr;
}

}  // namespace lbal_fn
