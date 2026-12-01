/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “CONTRACTS_ALWAYS_ENFORCED.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_CPP2D_CONTRACTS_ALWAYS_ENFORCED`, from
  P4451R2. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  SEEME: P4451R2 wasn’t available (neither wg21.link nor open-std.org served
  it when this was written), so this only checks the C++26 contract syntax
  the label builds on.

  LBAL_FP_SMOKE: it doesn’t use the always-enforced label, so it also passes
  with only P2900R14 and can’t detect a false negative.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP2D_CONTRACTS_ALWAYS_ENFORCED
namespace lbal_fp {

inline int
checked(int x) pre(x >= 0) {
  contract_assert(x < 100);
  return x;
}

}  // namespace lbal_fp
#endif
