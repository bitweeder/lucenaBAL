/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “NAMED_CHARACTER_ESCAPES_MORE.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_CPP2D_NAMED_CHARACTER_ESCAPES_MORE`, from
  P3733R1. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  P3733R1 adds Unicode’s abbreviation and figment aliases, which P2071R2
  didn’t allow.

  SEEME: written from P3733R1; not yet compiled by any compiler available
  here that reports it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP2D_NAMED_CHARACTER_ESCAPES_MORE
namespace lbal_fp {

static_assert(U'\N{NBSP}' == U'\u00A0');
static_assert(U'\N{ZWJ}' == U'\u200D');
static_assert(U'\N{HIGH OCTET PRESET}' == U'\u0081');

}  // namespace lbal_fp
#endif
