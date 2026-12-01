/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “IMPL_REFLECTION_USING_DECLARATORS.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for
  `LBAL_CPP26_IMPL_REFLECTION_USING_DECLARATORS`, from P4466R2. It only
  needs to compile; see `lbalFalsePositiveTest.cpp`.

  P4466R2 lets `^^N::x` name a using-declarator in `N` when, without it,
  `N::x` would already name the same declaration, because that declaration is
  in an inline or unnamed namespace inside `N` (as with libstdc++’s `std`
  module). Before it, reflecting a using-declarator is always ill-formed; GCC
  16.2 with `-freflection` rejects this probe that way. It uses only the core
  language, like `IMPL_REFLECTION.cpp`.

  SEEME: written from P4466R2; SD-6 has no macro for it yet, so nothing
  reports the token.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP26_IMPL_REFLECTION_USING_DECLARATORS
namespace lbal_fp {

namespace inline_case {

inline namespace v1 {

void f();

}  // namespace v1

using v1::f;

}  // namespace inline_case

static_assert(^^inline_case::f == ^^inline_case::v1::f);

}  // namespace lbal_fp
#endif
