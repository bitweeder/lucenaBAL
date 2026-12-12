/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “decorators_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Layout and calling-convention decorators. Each expands to the right
  spelling for the compiler and ABI, or to nothing where it has no meaning,
  so code using them stays portable.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <cstdio>

//! [no-unique-address]
//	An empty member that takes up no space. MSVC and clang-cl ignore the
//	standard `[[no_unique_address]]`; `LBAL_NO_UNIQUE_ADDRESS` uses
//	`[[msvc::no_unique_address]]` there.
struct empty_allocator { };

struct small_buffer {
  int size;
  LBAL_NO_UNIQUE_ADDRESS empty_allocator allocator;
};

//! [no-unique-address]

//! [force-ebco]
//	With several empty bases, MSVC lays out all but the last one at a
//	distinct address unless told otherwise.
struct tag_a { };

struct tag_b { };

struct LBAL_CLASS_FORCE_EBCO tagged : tag_a, tag_b {
  int value;
};

//! [force-ebco]

//! [calling-convention]
//	A callback type and a function with the `__stdcall` convention that some
//	Windows APIs require; elsewhere these expand to the default convention.
typedef int LBAL_FUNC_CALLBACK_STD(callback_type)(int);

inline int
LBAL_FUNC_CALL_STD(add_one)(int value) {
  return value + 1;
}

inline int
invoke(callback_type callback, int value) {
  return callback(value);
}

//! [calling-convention]

int
main() {
  //	Neither layout is guaranteed by the Standard, so report rather than
  //	assert.
  std::printf(
      "small_buffer: %s\n",
      (sizeof(small_buffer) == sizeof(int)) ? "compact" : "padded"
  );
  std::printf(
      "tagged:       %s\n",
      (sizeof(tagged) == sizeof(int)) ? "compact" : "padded"
  );

  return (invoke(add_one, 41) == 42) ? 0 : 1;
}
