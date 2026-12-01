/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “CONSTEXPR_STRING_TO_STRING.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_LIBCPP26_CONSTEXPR_STRING_TO_STRING`, from
  P3391R2 and LWG4531. It only needs to compile; see
`lbalFalsePositiveTest.cpp`.

  SEEME: written from LWG4531, which says P3391R2 made the integral
  overloads `constexpr`; not yet compiled against a library that reports
  it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_LIBCPP26_CONSTEXPR_STRING_TO_STRING
  //	std
  #include <string>

namespace lbal_fp {

constexpr bool
to_strings() {
  return std::to_string(42) == "42"
      && std::to_string(-7L) == "-7"
      && std::to_wstring(15u) == L"15";
}

static_assert(to_strings());

}  // namespace lbal_fp
#endif
