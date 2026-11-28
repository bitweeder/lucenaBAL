/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “shared_library_client.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  A client of the example shared library in `shared_library_api.hpp`. It
  uses the exported class and function, and replaces the overloadable one.

------------------------------------------------------------------------------*/

//	example
#include "shared_library_api.hpp"

//	std
#include <cstdio>
#include <cstring>

//! [replace-function]
//	The client’s replacement for the library’s `mylib::greeting()`. With
//	`MYLIB_VIS_OVERLOADABLE_FUNC` on the declaration this links on every
//	platform; with a plain import it would be an error on Windows (defining a
//	`dllimport` function).
namespace mylib {

const char*
greeting() {
  return "hello from the client";
}

}  // namespace mylib

//! [replace-function]

int
main() {
  mylib::counter count(1);
  count.next();

  bool ok = (count.next() == 2);
  ok = ok && (mylib::library_version() == 1);
  ok = ok && (mylib::doubled(21) == 42);
  ok = ok && (std::strcmp(mylib::greeting(), "hello from the client") == 0);

  std::printf("%s: %s\n", mylib::greeting(), ok ? "ok" : "FAILED");

  return ok ? 0 : 1;
}
