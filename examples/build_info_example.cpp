/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “build_info_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Describing the build: the `LBAL_NAME_*` strings identify the compiler,
  Standard Library, target OS and CPU, for an “about” box or a bug report;
  `LBAL_TARGET_COMPILER_*` and `LBAL_TARGET_STANDARD_LIBRARY_*` select code
  paths; and `LBAL_cpp_version` gives the language mode, with the
  `LBAL_CPPnn_VERSION` constants to compare it against.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <cstdio>

//	The `LBAL_NAME_*` strings are UTF-8 literals, which are `char8_t` arrays
//	from C++20 on; `std::printf` wants `char`.
inline const char*
as_text(const char* text) {
  return text;
}

#if LBAL_CPP20_CHAR8_T
inline const char*
as_text(const char8_t* text) {
  return reinterpret_cast<const char*>(text);
}
#endif

//! [language-mode]
//	`LBAL_cpp_version` is `__cplusplus`, or MSVC’s `_MSVC_LANG`, which MSVC
//	keeps accurate even without `/Zc:__cplusplus`.
inline const char*
language_mode() {
#if LBAL_cpp_version > LBAL_CPP23_VERSION
  return "C++26 or later";
#elif LBAL_cpp_version > LBAL_CPP20_VERSION
  return "C++23";
#elif LBAL_cpp_version > LBAL_CPP17_VERSION
  return "C++20";
#else
  return "C++17 or earlier";
#endif
}

//! [language-mode]

//! [toolchain]
inline const char*
compiler_family() {
#if LBAL_TARGET_COMPILER_APPLE_CLANG
  return "Apple clang";
#elif LBAL_TARGET_COMPILER_CLANG
  return "clang";
#elif LBAL_TARGET_COMPILER_GCC
  return "gcc";
#elif LBAL_TARGET_COMPILER_MSVC
  return "MSVC";
#else
  return "unknown";
#endif
}

inline const char*
library_family() {
#if LBAL_TARGET_STANDARD_LIBRARY_APPLE_LIBCPP
  return "Apple libc++";
#elif LBAL_TARGET_STANDARD_LIBRARY_LIBCPP
  return "libc++";
#elif LBAL_TARGET_STANDARD_LIBRARY_LIBSTDCPP
  return "libstdc++";
#elif LBAL_TARGET_STANDARD_LIBRARY_MSVC
  return "MSVC STL";
#else
  return "unknown";
#endif
}

//! [toolchain]

int
main() {
  //! [build-names]
  std::printf("Compiler:         %s\n", as_text(LBAL_NAME_COMPILER));
  std::printf("Standard Library: %s\n", as_text(LBAL_NAME_STANDARD_LIBRARY));
  std::printf("Target OS:        %s\n", as_text(LBAL_NAME_TARGET_OS));
  std::printf("Target CPU:       %s\n", as_text(LBAL_NAME_TARGET_CPU));
  //! [build-names]

  std::printf(
      "Families:         %s, %s\n", compiler_family(), library_family()
  );
  std::printf("Language mode:    %s\n", language_mode());

  //	`LBAL_version` packs the version as 0xMMmmPPPP.
  std::printf(
      "lucenaBAL:        %u.%u.%u\n",
      static_cast<unsigned>((LBAL_version >> 24) & 0xFF),
      static_cast<unsigned>((LBAL_version >> 16) & 0xFF),
      static_cast<unsigned>(LBAL_version & 0xFFFF)
  );

  return 0;
}
