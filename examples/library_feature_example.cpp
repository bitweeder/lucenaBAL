/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “library_feature_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Feature detection, pattern 1: a Standard Library facility and its header.

  The parallel algorithms live in `<algorithm>`, so checking for a header
  can’t find them; `<execution>` only says that execution policies probably
  exist; and `__cplusplus` describes the compiler, not the library. A
  lucenaBAL token answers the real question, “can I call the parallel
  overload?”, with the implementation-specific checks already done.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <algorithm>
#include <cassert>
#include <vector>

//! [parallel-sort]
//	Include the header only when the facility is really there.
#if LBAL_LIBCPP17_STANDARDIZATION_OF_PARALLELISM_TS
  #include <execution>
#endif

//	Sort in place, in parallel where the library supports it.
inline std::vector<int>&
sort_vector(std::vector<int>& io_vector) {
#if LBAL_LIBCPP17_STANDARDIZATION_OF_PARALLELISM_TS
  std::sort(std::execution::par, io_vector.begin(), io_vector.end());
#else
  std::sort(io_vector.begin(), io_vector.end());
#endif

  return io_vector;
}

//! [parallel-sort]

int
main() {
  std::vector<int> values{5, 3, 9, 1, 7};

  sort_vector(values);
  assert(std::is_sorted(values.begin(), values.end()));

  return std::is_sorted(values.begin(), values.end()) ? 0 : 1;
}
