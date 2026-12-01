/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “0O_OCTALS.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_CPP2D_0O_OCTALS`, from
  P0085R5. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  SEEME: written from P0085R5; not yet compiled by any compiler available
  here that reports it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP2D_0O_OCTALS
namespace lbal_fp {

static_assert(0o17 == 15);
//	The uppercase prefix is valid too; `.clang-format` would lowercase it.
// clang-format off
static_assert(0O7 == 7);
// clang-format on
static_assert(0o0 == 0);

}  // namespace lbal_fp
#endif
