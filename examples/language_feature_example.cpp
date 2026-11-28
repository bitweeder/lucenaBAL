/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “language_feature_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Feature detection, pattern 2: a language feature, often paired with its
  library half.

  Language tokens (`LBAL_CPPnn_*`) describe what the compiler accepts in the
  current mode; library tokens (`LBAL_LIBCPPnn_*`) describe what the
  Standard Library provides. Code that uses both—here, concepts and the
  `<concepts>` header—checks both.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <type_traits>

//! [concepts-or-sfinae]
#if LBAL_CPP20_CONCEPTS && LBAL_LIBCPP20_CONCEPTS
  #include <concepts>

//	The constrained form, when both the language feature and the library
//	concepts are available.
template <std::integral T>
constexpr T
twice(T value) {
  return value * 2;
}
#else
//	The same constraint, spelled with SFINAE for older modes.
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
constexpr T
twice(T value) {
  return value * 2;
}
#endif
//! [concepts-or-sfinae]

//! [likely-attributes]
//	`LBAL_CPP20_ATTRIBUTES_LIKELY_AND_UNLIKELY` is an aggregate: it’s set only
//	when both `[[likely]]` and `[[unlikely]]` are available. `LBAL_HINT_likely`
//	and `LBAL_HINT_unlikely` work in every mode (on compilers with a builtin),
//	but wrap a condition rather than marking a branch.
inline int
clamp_to_positive(int value) {
#if LBAL_CPP20_ATTRIBUTES_LIKELY_AND_UNLIKELY
  if (value > 0) [[likely]] {
    return value;
  }
#else
  if (LBAL_HINT_likely(value > 0)) {
    return value;
  }
#endif

  return 0;
}

//! [likely-attributes]

int
main() {
  static_assert(twice(21) == 42, "twice() should double its argument");

  return (clamp_to_positive(3) == 3 && clamp_to_positive(-3) == 0) ? 0 : 1;
}
