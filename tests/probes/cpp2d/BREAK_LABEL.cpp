/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “BREAK_LABEL.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_CPP2D_BREAK_LABEL`, from
  P3568R4. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  SEEME: written from P3568R4; not yet compiled by any compiler available
  here that reports it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP2D_BREAK_LABEL
namespace lbal_fp {

constexpr int
first_pair_sum() {
  int found = 0;

outer:
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (j > i)
        continue outer;
      if (i + j == 5) {
        found = i * 10 + j;
        break outer;
      }
    }
  }
  return found;
}

static_assert(first_pair_sum() == 32);

}  // namespace lbal_fp
#endif
