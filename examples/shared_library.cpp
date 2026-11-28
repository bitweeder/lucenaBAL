/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “shared_library.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  The example shared library declared in `shared_library_api.hpp`. It’s
  built with `MYLIB_BUILDING` defined, so the decorators there export these
  definitions.

------------------------------------------------------------------------------*/

//	example
#include "shared_library_api.hpp"

namespace mylib {

counter::counter(int start)
  : value_(start) { }

int
counter::next() {
  return value_++;
}

int
library_version() {
  return 1;
}

const char*
greeting() {
  return "hello from the library";
}

}  // namespace mylib
