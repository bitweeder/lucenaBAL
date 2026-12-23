/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “fallback_feature_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Feature detection, pattern 3: choosing the right token, and requiring a
  feature outright.

  - A hard requirement fails the build early, with a clear message.
  - Where a library implements only part of a feature, lucenaBAL reports the
    part that exists through a narrower proxy token; test for the part you
    use.
  - Where a later paper renames a facility, a `_RENAMING` token reports the
    new spelling, which a library with the rename may be the only one to have.
  - `LBAL_HAS_HEADER_*` reports a header’s presence, for code that only needs
    the header itself.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <climits>
#include <cstring>

//! [require-feature]
//	This program can’t do without `std::optional`, so say so up front instead
//	of failing later in an unrelated-looking error.
#if !LBAL_LIBCPP17_OPTIONAL
  #error "This example requires std::optional"
#endif

#include <optional>
//! [require-feature]

//! [proxy-token]
//	`LBAL_LIBCPP17_TO_CHARS` means the whole feature, `long double` included,
//	which libc++ doesn’t have. Formatting a `double` only needs
//	`LBAL_LIBCPP17_TO_CHARS_FP` (`float` and `double`).
#if LBAL_LIBCPP17_TO_CHARS_FP
  #include <charconv>
#else
  #include <cstdio>
#endif

inline std::optional<std::size_t>
format_double(double value, char* out, std::size_t size) {
#if LBAL_LIBCPP17_TO_CHARS_FP
  auto [end, error] = std::to_chars(out, out + size, value);

  if (error != std::errc{}) {
    return std::nullopt;
  }

  return static_cast<std::size_t>(end - out);
#else
  int length = std::snprintf(out, size, "%g", value);

  if ((length < 0) || (static_cast<std::size_t>(length) >= size)) {
    return std::nullopt;
  }

  return static_cast<std::size_t>(length);
#endif
}

//! [proxy-token]

//! [renamed-facility]
#if LBAL_LIBCPP26_SATURATION_ARITHMETIC
  #include <numeric>
#endif

//	Saturating addition: the newer spelling where the library has it, then the
//	original one, then a hand-written fallback.
inline int
add_clamped(int a, int b) {
#if LBAL_LIBCPP26_SATURATION_ARITHMETIC_RENAMING
  return std::saturating_add(a, b);
#elif LBAL_LIBCPP26_SATURATION_ARITHMETIC
  return std::add_sat(a, b);
#else
  if ((b > 0) && (a > INT_MAX - b)) {
    return INT_MAX;
  }

  if ((b < 0) && (a < INT_MIN - b)) {
    return INT_MIN;
  }

  return a + b;
#endif
}

//! [renamed-facility]

//! [header-presence]
//	`LBAL_HAS_HEADER_CHARCONV` only says that `<charconv>` exists; it says
//	nothing about which of its functions work. Use it for code that needs the
//	header itself, and a feature token for code that calls into it.
constexpr bool has_charconv_header = LBAL_HAS_HEADER_CHARCONV;

//! [header-presence]

int
main() {
  char buffer[32] = {};
  auto length = format_double(0.5, buffer, sizeof(buffer));

  bool ok = length && (std::strncmp(buffer, "0.5", *length) == 0);
  ok = ok && (add_clamped(INT_MAX, 1) == INT_MAX);
  ok = ok && (add_clamped(2, 3) == 5);
  static_cast<void>(has_charconv_header);

  return ok ? 0 : 1;
}
