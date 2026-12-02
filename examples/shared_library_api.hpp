/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “shared_library_api.hpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  The public header of an example shared library (`shared_library.cpp`),
  used by `shared_library_client.cpp`. It shows how a project defines its
  own visibility decorators from lucenaBAL’s `EXPORT`/`IMPORT` pairs: the
  library is built with `MYLIB_BUILDING` defined, so its symbols are
  exported, and clients see the same declarations as imports.

------------------------------------------------------------------------------*/

#pragma once

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//! [project-decorators]
#if MYLIB_BUILDING
  #define MYLIB_VIS_CLASS LBAL_VIS_CLASS_EXPORT
  #define MYLIB_VIS_FUNC LBAL_VIS_FUNC_EXPORT
  #define MYLIB_VIS_OVERLOADABLE_FUNC LBAL_VIS_OVERLOADABLE_FUNC_EXPORT
#else
  #define MYLIB_VIS_CLASS LBAL_VIS_CLASS_IMPORT
  #define MYLIB_VIS_FUNC LBAL_VIS_FUNC_IMPORT
  #define MYLIB_VIS_OVERLOADABLE_FUNC LBAL_VIS_OVERLOADABLE_FUNC_IMPORT
#endif

//	Decorators without `EXPORT`/`IMPORT` variants mean the same thing on both
//	sides, so they can be used directly or aliased unconditionally.
#define MYLIB_VIS_INLINE_FUNC LBAL_VIS_INLINE_FUNC

//! [project-decorators]

//! [decorated-api]
namespace mylib {

//	An exported class: its member functions are defined in the library.
class MYLIB_VIS_CLASS counter {
public:
  explicit counter(int start);

  int next();

private:
  int value_;
};

//	An exported free function.
MYLIB_VIS_FUNC int library_version();

//	A function the library exports but a client may replace with its own
//	definition, as with `operator new`. The client’s calls reach its
//	replacement; whether the library’s own calls do depends on the platform.
MYLIB_VIS_OVERLOADABLE_FUNC const char* greeting();

//	A small helper that stays in the header and isn’t exported. The decorator
//	supplies `inline` itself, so the declaration doesn’t repeat it.
MYLIB_VIS_INLINE_FUNC int
doubled(int value) {
  return value * 2;
}

}  // namespace mylib

//! [decorated-api]
