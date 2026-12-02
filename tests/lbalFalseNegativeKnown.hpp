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
  //	clang’s C++ status page lists P0848R3 (conditionally trivial special
  //	member functions) only from clang 19, Apple clang 17, and
  //	`__cpp_concepts` stays at `201907L` before that, though the probe passes
  //	with clang 17 and 18.
  #if (LBAL_TARGET_COMPILER_VANILLA_CLANG && (__clang_major__ < 19))           \
      || (LBAL_TARGET_COMPILER_APPLE_CLANG && (__clang_major__ < 17))
  if (token
      == "LBAL_CPP20_CONCEPTS_CONDITIONALLY_TRIVIAL_SPECIAL_MEMBER_FUNCTIONS")
  {
    return "clang lists P0848R3 (conditionally trivial special members) as "
           "implemented only from clang 19";
  }
  #endif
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
  //	libc++’s status pages (`docs/Status/*.csv` on `release/17.x` to
  //	`release/19.x`) list these as in progress or partial before the release
  //	that completes them, although the probes, which can’t reach every part
  //	of each paper, pass with libc++ 17 or 18.
  #if _LIBCPP_VERSION < 180000
  if (token == "LBAL_LIBCPP23_MDSPAN"
      || token == "LBAL_LIBCPP26_HARDENED_MDSPAN")
  {
    return "libc++ before 18 lists P0009R18 (mdspan) as in progress";
  }
  if (token == "LBAL_LIBCPP23_PRINT") {
    return "libc++ before 18 lists P2093R14 (formatted output) as in progress";
  }
  //	libc++ 17 already formats code units as unsigned integers, as P2909R4
  //	requires, `wchar_t` included, so no probe can tell it from 18.
  if (token == "LBAL_LIBCPP26_FORMAT_UCHAR") {
    return "libc++ lists P2909R4 (formatting code units as integers) as "
           "complete only from 18";
  }
  #endif
  #if _LIBCPP_VERSION < 190000
  if (token == "LBAL_LIBCPP20_THREE_WAY_COMPARISON"
      || token == "LBAL_LIBCPP20_THREE_WAY_COMPARISON_LIBRARY")
  {
    return "libc++ before 19 lists P1614R2 (library support for <=>) as in "
           "progress";
  }
  if (token == "LBAL_LIBCPP23_OPTIONAL_CONSTEXPR") {
    return "libc++ before 19 lists P2231R1 (constexpr optional and variant) "
           "as partial";
  }
  if (token == "LBAL_LIBCPP23_RANGES_STARTS_ENDS_WITH") {
    return "libc++ lists P1659R3 (ranges::starts_with and ends_with) as "
           "complete only from 19";
  }
  #endif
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
