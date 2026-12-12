/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “namespace_example.cpp”
  Copyright © 2019-2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  How the namespace macros in `lbalConfig.hpp` are used: the unversioned
  namespace `LBAL_` and the versioned, inline one `LBAL_v_`, which lets the
  ABI change without breaking source that names `LBAL_`.

------------------------------------------------------------------------------*/

#include <lucenaBAL/lucenaBAL.hpp>

// clang-format off: clang-format doesn’t know these macros open and close
// namespaces, and would run the declarations together, so this file is
// formatted by hand from here on.

//	This must be invoked from the global namespace scope. After this, our
//	namespace will be something like `::lucena::bal`.
LBAL_begin_namespace

inline int
A() {
  return 1;
}

//	This must be invoked from the unversioned namespace scope. After this, our
//	namespace will be something like `::lucena::bal::inline bal_2`.
LBAL_enter_v_namespace

inline int
B() {
  return 2;
}

//	After this, we’ll be back in `::lucena::bal`.
LBAL_exit_v_namespace

//	After this, we’re back at global namespace scope.
LBAL_end_namespace

//	This takes us straight to the versioned namespace scope from the global
//	namespace scope. Our current namespace will be something like
//	`::lucena::bal::inline bal_2`.
LBAL_begin_v_namespace

inline int
C() {
  return 3;
}

//	After this, we’re back at global namespace scope.
LBAL_end_v_namespace

int
main() {
  int a = LBAL_::A();  //	Invokes function A() from the unversioned namespace;
                       //	resolves to something like `::lucena::bal::A()`.

  int b = LBAL_v_::B();  //	Invokes functions B() and C() from a specific
  int c = LBAL_v_::C();  //	versioned namespace; these resolve to something
                         //	like `::lucena::bal::inline bal_2::B()` and
                         //	`::lucena::bal::inline bal_2::C()`.

  int b2 = LBAL_::B();  //	Invokes function B() from the regular namespace;
                        //	this will be whatever function B() is defined in
                        //	the current versioned namespace at the time of
                        //	compilation. It will behave as if it resolves to
                        //	something like `::lucena::bal::B()`, but the
                        //	actual fully qualified name will be like
                        //	`::lucena::bal::inline bal_2::B()`.

  return (a == 1 && b == 2 && c == 3 && b2 == 2) ? 0 : 1;
}
