/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “STRUCTURAL_TYPES.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_LIBCPP2D_STRUCTURAL_TYPES`, from
  P3861R1. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  P3861R0 makes `basic_string_view`, `span` and `tuple` structural; R1’s
  overview also lists `optional` and `variant`, but only R0 was available,
  so the probe sticks to R0’s types.

  SEEME: written from P3861R0; not yet compiled against a library that
  reports it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_LIBCPP2D_STRUCTURAL_TYPES
  //	std
  #include <cstddef>
  #include <span>
  #include <string_view>
  #include <tuple>

namespace lbal_fp {

inline constexpr char text[] = "abc";
inline constexpr int values[] = {1, 2, 3};

template <std::string_view S>
constexpr std::size_t length = S.size();

template <std::span<const int, 3> S>
constexpr int middle = S[1];

template <std::tuple<int, char> T>
constexpr int first = std::get<0>(T);

static_assert(length<std::string_view(text, 3)> == 3);
static_assert(middle<std::span<const int, 3>(values)> == 2);
static_assert(first<std::tuple<int, char>(7, 'x')> == 7);

}  // namespace lbal_fp
#endif
