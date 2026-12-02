/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “CONTRACTS_ALWAYS_ENFORCED.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Hard false-positive probe for `LBAL_CPP26_CONTRACTS_ALWAYS_ENFORCED`, from
  P4451R2. It only needs to compile; see `lbalFalsePositiveTest.cpp`.

  P4451R2 lets a contract assertion carry a label, written in angle brackets
  after `pre`, `post` or `contract_assert`; the only label it defines is
  `std::contracts::controls::enforced`. The label is a library object, so the
  probe needs `<contracts>` too, but it isn’t gated on
  `LBAL_LIBCPP26_CONTRACTS_ALWAYS_ENFORCED`: the false-negative tests force
  only this token.

  SEEME: written from P4451R2; not yet compiled by any compiler available
  here that reports it.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

#if LBAL_CPP26_CONTRACTS_ALWAYS_ENFORCED
  //	std
  #include <contracts>

namespace lbal_fp {

inline int
checked(int x) pre<std::contracts::controls::enforced>(
    x > 0
) post<std::contracts::controls::enforced>(r : r > 0) {
  contract_assert<std::contracts::controls::enforced>(x < 100);
  return x;
}

//	The label is found by ordinary name lookup, so an alias works too.
namespace scl = std::contracts::controls;

inline int
aliased(int x) pre<scl::enforced>(x >= 0) {
  return x;
}

}  // namespace lbal_fp
#endif
