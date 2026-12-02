/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “APPLY_REFLECTION.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_LIBCPP26_APPLY_REFLECTION`, from
  P3795R2. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  SEEME: written from P3795R2; libstdc++ 16’s `<meta>` doesn’t have these
  functions yet, so the probe hasn’t compiled anywhere.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_LIBCPP26_APPLY_REFLECTION
  //	std
  #include <functional>
  #include <meta>
  #include <tuple>

namespace lbal_fp {

static_assert(
    std::meta::is_applicable_type(^^std::plus<>, ^^std::tuple<int, int>)
);
static_assert(!std::meta::is_applicable_type(^^std::plus<>, ^^std::tuple<int>));
static_assert(
    std::meta::apply_result(^^std::plus<>, ^^std::tuple<int, int>) == ^^int
);

}  // namespace lbal_fp
#endif
