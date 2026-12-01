/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalStandardLibraryLibStdCppPostInitialization.hpp”
  Copyright © 2019-2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  See `lbalFeatureSetup.hpp` for descriptions of the various tokens.

------------------------------------------------------------------------------*/

#pragma once

//	lbal
#include <lucenaBAL/lbalConfig.hpp>

#include <lucenaBAL/details/lbalDetectStandardLibrary.hpp>
#include <lucenaBAL/details/lbalKnownVersions.hpp>

/*------------------------------------------------------------------------------
  libstdc++ Standard Library

  SEEME - bitweeder
  One source of aggravation in libstdc++ is that there is no simple way to
  figure out what version of the library you are using. `__GLIBCXX__` is a
  release date, which can be interleaved across versions of the library
  depending on whether there are minor releases and bug fixes. Since gcc 7,
  `_GLIBCXX_RELEASE` gives the library’s major version, which is correct
  whichever compiler is in use; clang, in particular, reports `__GNUC__` as
  4.2.1. Older libraries fall back to `__GNUC__` as a proxy.
*/

#if LBAL_TARGET_STANDARD_LIBRARY_LIBSTDCPP
  //	Convenience macro
  #if defined(LBAL_GCC_VERSION)
    #error "Don’t define LBAL_GCC_VERSION outside of this header"
  #endif

  //	The minor version isn’t available from the library, so we assume x.1,
  //	the first release of each major version; every check below is written
  //	against an x.0 or x.1 release.
  #if defined(_GLIBCXX_RELEASE)
    #define LBAL_GCC_VERSION (_GLIBCXX_RELEASE * 10000 + 100)
  #else
    #define LBAL_GCC_VERSION                                                   \
      (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
  #endif

  //	C++14 Library Features
  #if LBAL_cpp_version > LBAL_CPP11_VERSION
    #if (LBAL_GCC_VERSION >= 50000)
      #if !defined(LBAL_LIBCPP14_CHRONO_UDLS)
        #define LBAL_LIBCPP14_CHRONO_UDLS 201304L
      #endif  //	LBAL_LIBCPP14_CHRONO_UDLS

      #if !defined(LBAL_LIBCPP14_COMPLEX_UDLS)
        #define LBAL_LIBCPP14_COMPLEX_UDLS 201309L
      #endif  //	LBAL_LIBCPP14_COMPLEX_UDLS

      #if !defined(LBAL_LIBCPP14_EXCHANGE_FUNCTION)
        #define LBAL_LIBCPP14_EXCHANGE_FUNCTION 201304L
      #endif  //	LBAL_LIBCPP14_EXCHANGE_FUNCTION

      #if !defined(LBAL_LIBCPP14_GENERIC_ASSOCIATIVE_LOOKUP)
        #define LBAL_LIBCPP14_GENERIC_ASSOCIATIVE_LOOKUP 201304L
      #endif  //	LBAL_LIBCPP14_GENERIC_ASSOCIATIVE_LOOKUP

      #if !defined(LBAL_LIBCPP14_INTEGER_SEQUENCE)
        #define LBAL_LIBCPP14_INTEGER_SEQUENCE 201304L
      #endif  //	LBAL_LIBCPP14_INTEGER_SEQUENCE

      #if !defined(LBAL_LIBCPP14_INTEGRAL_CONSTANT_CALLABLE)
        #define LBAL_LIBCPP14_INTEGRAL_CONSTANT_CALLABLE 201304L
      #endif  //	LBAL_LIBCPP14_INTEGRAL_CONSTANT_CALLABLE

      #if !defined(LBAL_LIBCPP14_IS_FINAL)
        #define LBAL_LIBCPP14_IS_FINAL 201402L
      #endif  //	LBAL_LIBCPP14_IS_FINAL

      #if !defined(LBAL_LIBCPP14_IS_NULL_POINTER)
        #define LBAL_LIBCPP14_IS_NULL_POINTER 201309L
      #endif  //	LBAL_LIBCPP14_IS_NULL_POINTER

      #if !defined(LBAL_LIBCPP14_MAKE_REVERSE_ITERATOR)
        #define LBAL_LIBCPP14_MAKE_REVERSE_ITERATOR 201402L
      #endif  //	LBAL_LIBCPP14_MAKE_REVERSE_ITERATOR

      #if !defined(LBAL_LIBCPP14_MAKE_UNIQUE)
        #define LBAL_LIBCPP14_MAKE_UNIQUE 201304L
      #endif  //	LBAL_LIBCPP14_MAKE_UNIQUE

      #if !defined(LBAL_LIBCPP14_NULL_ITERATORS)
        #define LBAL_LIBCPP14_NULL_ITERATORS 201304L
      #endif  //	LBAL_LIBCPP14_NULL_ITERATORS

      #if !defined(LBAL_LIBCPP14_QUOTED_STRING_IO)
        #define LBAL_LIBCPP14_QUOTED_STRING_IO 201304L
      #endif  //	LBAL_LIBCPP14_QUOTED_STRING_IO

      #if !defined(LBAL_LIBCPP14_RESULT_OF_SFINAE)
        #define LBAL_LIBCPP14_RESULT_OF_SFINAE 201210L
      #endif  //	LBAL_LIBCPP14_RESULT_OF_SFINAE

      #if !defined(LBAL_LIBCPP14_ROBUST_NONMODIFYING_SEQ_OPS)
        #define LBAL_LIBCPP14_ROBUST_NONMODIFYING_SEQ_OPS 201304L
      #endif  //	LBAL_LIBCPP14_ROBUST_NONMODIFYING_SEQ_OPS

      #if !defined(LBAL_LIBCPP14_SHARED_TIMED_MUTEX)
        #define LBAL_LIBCPP14_SHARED_TIMED_MUTEX 201402L
      #endif  //	LBAL_LIBCPP14_SHARED_TIMED_MUTEX

      #if !defined(LBAL_LIBCPP14_STRING_UDLS)
        #define LBAL_LIBCPP14_STRING_UDLS 201304L
      #endif  //	LBAL_LIBCPP14_STRING_UDLS

      #if !defined(LBAL_LIBCPP14_TRANSFORMATION_TRAIT_ALIASES)
        #define LBAL_LIBCPP14_TRANSFORMATION_TRAIT_ALIASES 201304L
      #endif  //	LBAL_LIBCPP14_TRANSFORMATION_TRAIT_ALIASES

      #if !defined(LBAL_LIBCPP14_TRANSPARENT_OPERATORS)
        #define LBAL_LIBCPP14_TRANSPARENT_OPERATORS 201210L
      #endif  //	LBAL_LIBCPP14_TRANSPARENT_OPERATORS

      #if !defined(LBAL_LIBCPP14_TUPLE_ELEMENT_T)
        #define LBAL_LIBCPP14_TUPLE_ELEMENT_T 201402L
      #endif  //	LBAL_LIBCPP14_TUPLE_ELEMENT_T

      #if !defined(LBAL_LIBCPP14_TUPLES_BY_TYPE)
        #define LBAL_LIBCPP14_TUPLES_BY_TYPE 201304L
      #endif  //	LBAL_LIBCPP14_TUPLES_BY_TYPE
    #endif    //	gcc 5
  #endif      //	LBAL_CPP14_VERSION

  //	C++17 Library Features
  #if LBAL_cpp_version > LBAL_CPP14_VERSION
    #if !defined(LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS)
      #define LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS 201505L
    #endif  //	LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS

    #if (LBAL_GCC_VERSION >= 60100)
      #if !defined(LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL)
        #define LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL 201411L
      #endif  //	LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL

      #if !defined(LBAL_LIBCPP17_BOOL_CONSTANT)
        #define LBAL_LIBCPP17_BOOL_CONSTANT 201505L
      #endif  //	LBAL_LIBCPP17_BOOL_CONSTANT

      #if !defined(LBAL_LIBCPP17_INVOKE)
        #define LBAL_LIBCPP17_INVOKE 201411L
      #endif  //	LBAL_LIBCPP17_INVOKE

      #if !defined(LBAL_LIBCPP17_LOGICAL_TRAITS)
        #define LBAL_LIBCPP17_LOGICAL_TRAITS 201510L
      #endif  //	LBAL_LIBCPP17_LOGICAL_TRAITS

      #if !defined(LBAL_LIBCPP17_MAP_TRY_EMPLACE)
        #define LBAL_LIBCPP17_MAP_TRY_EMPLACE 201411L
      #endif  //	LBAL_LIBCPP17_MAP_TRY_EMPLACE

      #if !defined(LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS)
        #define LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS 201411L
      #endif  //	LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS

      #if !defined(LBAL_LIBCPP17_SHARED_MUTEX)
        #define LBAL_LIBCPP17_SHARED_MUTEX 201505L
      #endif  //	LBAL_LIBCPP17_SHARED_MUTEX

      #if !defined(LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE)
        #define LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE 201411L
      #endif  //	LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE

      #if !defined(LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS)
        #define LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS 201411L
      #endif  //	LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS

      #if !defined(LBAL_LIBCPP17_VOID_T)
        #define LBAL_LIBCPP17_VOID_T 201411L
      #endif  //	LBAL_LIBCPP17_VOID_T
    #endif    //	gcc 6.1

    #if (LBAL_GCC_VERSION >= 70000)
      #if !defined(LBAL_LIBCPP17_IS_SWAPPABLE)
        #define LBAL_LIBCPP17_IS_SWAPPABLE 201603L
      #endif  //	LBAL_LIBCPP17_IS_SWAPPABLE
    #endif    //	gcc 7.0

    #if (LBAL_GCC_VERSION >= 70100)
      #if !defined(LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR)
        #define LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR 201603L
      #endif  //	LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR

      #if !defined(LBAL_LIBCPP17_ANY)
        #define LBAL_LIBCPP17_ANY 201603L
      #endif  //	LBAL_LIBCPP17_ANY

      #if !defined(LBAL_LIBCPP17_ANY_INTERFACE)
        #define LBAL_LIBCPP17_ANY_INTERFACE 201606L
      #endif  //	LBAL_LIBCPP17_ANY_INTERFACE

      #if !defined(LBAL_LIBCPP17_APPLY)
        #define LBAL_LIBCPP17_APPLY 201603L
      #endif  //	LBAL_LIBCPP17_APPLY

      #if !defined(LBAL_LIBCPP17_ARRAY_CONSTEXPR)
        #define LBAL_LIBCPP17_ARRAY_CONSTEXPR 201603L
      #endif  //	LBAL_LIBCPP17_ARRAY_CONSTEXPR

      #if !defined(LBAL_LIBCPP17_AS_CONST)
        #define LBAL_LIBCPP17_AS_CONST 201510L
      #endif  //	LBAL_LIBCPP17_AS_CONST

      #if !defined(LBAL_LIBCPP17_ATOMIC_IS_ALWAYS_LOCK_FREE)
        #define LBAL_LIBCPP17_ATOMIC_IS_ALWAYS_LOCK_FREE 201603L
      #endif  //	LBAL_LIBCPP17_ATOMIC_IS_ALWAYS_LOCK_FREE

      #if !defined(LBAL_LIBCPP17_BOYER_MOORE_SEARCHER)
        #define LBAL_LIBCPP17_BOYER_MOORE_SEARCHER 201603L
      #endif  //	LBAL_LIBCPP17_BOYER_MOORE_SEARCHER

      #if !defined(LBAL_LIBCPP17_BYTE)
        #define LBAL_LIBCPP17_BYTE 201603L
      #endif  //	LBAL_LIBCPP17_BYTE

      #if !defined(LBAL_LIBCPP17_CHRONO)
        #define LBAL_LIBCPP17_CHRONO 201510L
      #endif  //	LBAL_LIBCPP17_CHRONO

      #if !defined(LBAL_LIBCPP17_CHRONO_CONSTEXPR)
        #define LBAL_LIBCPP17_CHRONO_CONSTEXPR 201611L
      #endif  //	LBAL_LIBCPP17_CHRONO_CONSTEXPR

      #if !defined(LBAL_LIBCPP17_CLAMP)
        #define LBAL_LIBCPP17_CLAMP 201603L
      #endif  //	LBAL_LIBCPP17_CLAMP

      #if !defined(LBAL_LIBCPP17_ENABLE_SHARED_FROM_THIS)
        #define LBAL_LIBCPP17_ENABLE_SHARED_FROM_THIS 201603L
      #endif  //	LBAL_LIBCPP17_ENABLE_SHARED_FROM_THIS

      #if !defined(LBAL_LIBCPP17_GCD_LCM)
        #define LBAL_LIBCPP17_GCD_LCM 201606L
      #endif  //	LBAL_LIBCPP17_GCD_LCM

      #if !defined(LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS)
        #define LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS 201606L
      #endif  //	LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS

      #if !defined(LBAL_LIBCPP17_HYPOT)
        #define LBAL_LIBCPP17_HYPOT 201603L
      #endif  //	LBAL_LIBCPP17_HYPOT

      //	SEEME Technically, this is only conditionally available.
      #if !defined(LBAL_LIBCPP17_IS_AGGREGATE)
        #define LBAL_LIBCPP17_IS_AGGREGATE 201703L
      #endif  //	LBAL_LIBCPP17_IS_AGGREGATE

      //	SEEME This trait spent a portion of its life with the original name
      //	`is_callable`; gcc had this straightened out by 7.1
      #if !defined(LBAL_LIBCPP17_IS_INVOCABLE)
        #define LBAL_LIBCPP17_IS_INVOCABLE 201703L
      #endif  //	LBAL_LIBCPP17_IS_INVOCABLE

      #if !defined(LBAL_LIBCPP17_LAUNDER)
        #define LBAL_LIBCPP17_LAUNDER 201606L
      #endif  //	LBAL_LIBCPP17_LAUNDER

      #if !defined(LBAL_LIBCPP17_MAKE_FROM_TUPLE)
        #define LBAL_LIBCPP17_MAKE_FROM_TUPLE 201606L
      #endif  //	LBAL_LIBCPP17_MAKE_FROM_TUPLE

      #if !defined(LBAL_LIBCPP17_MATH_SPECIAL_FUNCTIONS)
        #define LBAL_LIBCPP17_MATH_SPECIAL_FUNCTIONS 201603L
      #endif  //	LBAL_LIBCPP17_MATH_SPECIAL_FUNCTIONS

      #if !defined(LBAL_LIBCPP17_NODE_EXTRACT)
        #define LBAL_LIBCPP17_NODE_EXTRACT 201606L
      #endif  //	LBAL_LIBCPP17_NODE_EXTRACT

      #if !defined(LBAL_LIBCPP17_NOT_FN)
        #define LBAL_LIBCPP17_NOT_FN 201603L
      #endif  //	LBAL_LIBCPP17_NOT_FN

      #if !defined(LBAL_LIBCPP17_OPTIONAL)
        #define LBAL_LIBCPP17_OPTIONAL 201603L
      #endif  //	LBAL_LIBCPP17_OPTIONAL

      #if !defined(LBAL_LIBCPP17_OPTIONAL_GREATER_EQUAL)
        #define LBAL_LIBCPP17_OPTIONAL_GREATER_EQUAL 201606L
      #endif  //	LBAL_LIBCPP17_OPTIONAL_GREATER_EQUAL

      #if !defined(LBAL_LIBCPP17_OPTIONAL_INTERFACE)
        #define LBAL_LIBCPP17_OPTIONAL_INTERFACE 201606L
      #endif  //	LBAL_LIBCPP17_OPTIONAL_INTERFACE

      #if !defined(LBAL_LIBCPP17_RAW_MEMORY_ALGORITHMS)
        #define LBAL_LIBCPP17_RAW_MEMORY_ALGORITHMS 201606L
      #endif  //	LBAL_LIBCPP17_RAW_MEMORY_ALGORITHMS

      #if !defined(LBAL_LIBCPP17_SAMPLE)
        #define LBAL_LIBCPP17_SAMPLE 201603L
      #endif  //	LBAL_LIBCPP17_SAMPLE

      #if !defined(LBAL_LIBCPP17_SCOPED_LOCK)
        #define LBAL_LIBCPP17_SCOPED_LOCK 201703L
      #endif  //	LBAL_LIBCPP17_SCOPED_LOCK

      #if !defined(LBAL_LIBCPP17_SHARED_PTR_ARRAYS)
        #define LBAL_LIBCPP17_SHARED_PTR_ARRAYS 201611L
      #endif  //	LBAL_LIBCPP17_SHARED_PTR_ARRAYS

      #if !defined(LBAL_LIBCPP17_SHARED_PTR_WEAK_TYPE)
        #define LBAL_LIBCPP17_SHARED_PTR_WEAK_TYPE 201606L
      #endif  //	LBAL_LIBCPP17_SHARED_PTR_WEAK_TYPE

      #if !defined(LBAL_LIBCPP17_STRING_VIEW)
        #define LBAL_LIBCPP17_STRING_VIEW 201603L
      #endif  //	LBAL_LIBCPP17_STRING_VIEW

      #if !defined(LBAL_LIBCPP17_STRING_VIEW_INTERFACE)
        #define LBAL_LIBCPP17_STRING_VIEW_INTERFACE 201606L
      #endif  //	LBAL_LIBCPP17_STRING_VIEW_INTERFACE

      #if !defined(LBAL_LIBCPP17_TRANSPARENT_OPERATORS)
        #define LBAL_LIBCPP17_TRANSPARENT_OPERATORS 201510L
      #endif  //	LBAL_LIBCPP17_TRANSPARENT_OPERATORS

      #if !defined(LBAL_LIBCPP17_TYPE_TRAIT_VARIABLE_TEMPLATES)
        #define LBAL_LIBCPP17_TYPE_TRAIT_VARIABLE_TEMPLATES 201510L
      #endif  //	LBAL_LIBCPP17_TYPE_TRAIT_VARIABLE_TEMPLATES

      #if !defined(LBAL_LIBCPP17_VARIANT)
        #define LBAL_LIBCPP17_VARIANT 201606L
      #endif  //	LBAL_LIBCPP17_VARIANT
    #endif    //	gcc 7.1

    #if (LBAL_GCC_VERSION >= 80100)
      #if !defined(LBAL_LIBCPP17_CONSTEXPR_STRING)
        #define LBAL_LIBCPP17_CONSTEXPR_STRING 201611L
      #endif  //	LBAL_LIBCPP17_CONSTEXPR_STRING

      #if !defined(LBAL_LIBCPP17_CONSTEXPR_STRING_VIEW)
        #define LBAL_LIBCPP17_CONSTEXPR_STRING_VIEW 201611L
      #endif  //	LBAL_LIBCPP17_CONSTEXPR_STRING_VIEW

      #if !defined(LBAL_LIBCPP17_FILESYSTEM)
        #define LBAL_LIBCPP17_FILESYSTEM 201603L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM

      #if !defined(LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED)
        #define LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED 201606L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED

      #if !defined(LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING)
        #define LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING 201703L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING
    #endif    //	gcc 8.1

  //	SEEME Any C++17 library feature that requires gcc 9+ is detected
  //	correctly by `<version>`, so we don’t bother with redundant
  //	testing.
  #endif  //	LBAL_CPP17_VERSION

  //	C++20 Library Features
  //	SEEME Support for most C++20 library features is detected correctly by
  //	`<version>`, so we only track features that were _not_ detected
  //	correctly in at least one shipping version of gcc.
  #if LBAL_cpp_version > LBAL_CPP17_VERSION
    #if (LBAL_GCC_VERSION >= 80100)
      #if !defined(LBAL_LIBCPP20_ENDIAN)
        #define LBAL_LIBCPP20_ENDIAN 201907L
      #endif  //	LBAL_LIBCPP20_ENDIAN

      #if !defined(LBAL_LIBCPP20_TO_ADDRESS)
        #define LBAL_LIBCPP20_TO_ADDRESS 201711L
      #endif  //	LBAL_LIBCPP20_TO_ADDRESS
    #endif    //	gcc 8.1

    #if (LBAL_GCC_VERSION >= 90100)
      #if !defined(LBAL_LIBCPP20_REMOVE_CVREF)
        #define LBAL_LIBCPP20_REMOVE_CVREF 201711
      #endif  //	LBAL_LIBCPP20_REMOVE_CVREF
    #endif    //	gcc 9.1

    #if (LBAL_GCC_VERSION >= 100100)
      #if !defined(LBAL_LIBCPP20_SHARED_PTR_ARRAYS)
        #define LBAL_LIBCPP20_SHARED_PTR_ARRAYS 201707L
      #endif  //	LBAL_LIBCPP20_SHARED_PTR_ARRAYS
    #endif    //	gcc 10.1
  #endif      //	LBAL_CPP20_VERSION

  //	SEEME `LBAL_LIBCPP17_HARDWARE_INTERFERENCE_SIZE` needs no fixup: libstdc++
  //	(gcc 12+) defines `__cpp_lib_hardware_interference_size` and the two
  //	constants only when the compiler predefines `__GCC_DESTRUCTIVE_SIZE`,
  //	which gcc 12+ and clang 19+ do, so its report is right with either.
  //
  //	The values depend on the target and on `-mtune`/`-mcpu`, and change
  //	between compilers and versions, so they aren’t ABI-stable. gcc warns
  //	(`-Winterference-size`) when the destructive size is used outside the
  //	main source file; pin it with `--param destructive-interference-size=N`
  //	or silence it with `-Wno-interference-size`. clang doesn’t warn, but its
  //	documentation gives the same advice against using them in headers.

  //	C++23 Library Features
  //	libstdc++ implements P2417R2, but reports it as `202202L` (the value
  //	from an earlier revision) rather than `202207L`.
  #if !defined(LBAL_LIBCPP23_CONSTEXPR_BITSET)                                 \
      && (__cpp_lib_constexpr_bitset >= 202202L)
    #define LBAL_LIBCPP23_CONSTEXPR_BITSET 202207L
  #endif

  //	SEEME `LBAL_LIBCPP23_FORMATTERS_THREAD_ID` has no generated SD-6
  //	mapping. libstdc++ (gcc 14+) declares `formatter<thread::id>` only
  //	`#ifdef __cpp_lib_formatters`, and implements both parts of P2693R1
  //	together, so the token follows that macro.
  #if !defined(LBAL_LIBCPP23_FORMATTERS_THREAD_ID)                             \
      && (__cpp_lib_formatters >= 202302L)
    #if __has_include(<format>) && __has_include(<thread>)
      #define LBAL_LIBCPP23_FORMATTERS_THREAD_ID 202302L
    #endif
  #endif

  //	SEEME libstdc++ 13 defines `__cpp_lib_reference_from_temporary` without
  //	the `std::tuple` changes from P2255R2; 14 completes it. The traits token,
  //	`LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY_TRAITS`, keeps its value.
  #if (LBAL_GCC_VERSION < 140000) && LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY
    #undef LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY
    #define LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY 0
  #endif

  //	SEEME libstdc++ applies P2602R2 (poison pills), P2609R3 (relaxed
  //	indirect callable concepts) and P2655R3 (`common_reference` for plain
  //	references) in C++20 mode too, as defect reports, but only raises
  //	`__cpp_lib_ranges` and `__cpp_lib_common_reference` in C++23. Its status
  //	page lists P2609R3 from 14.3 and P2655R3 from 15.3, and doesn’t list
  //	P2602R2. `LBAL_GCC_VERSION` only knows the major version, so 14.3 is
  //	recognized by `__GLIBCXX__`, the library’s date stamp, from 14.3’s
  //	release date (2025-05-23). The first two were checked against
  //	libstdc++ 14 (dated 2026-03-16) and 15, and P2655R3 against 15 (14 fails
  //	its probe).
  //	Digit separators would break C++11 mode, so keep clang-format from
  //	adding them to the date.
  // clang-format off
  #if (                                                                        \
      (LBAL_GCC_VERSION >= 150000)                                             \
      || ((LBAL_GCC_VERSION >= 140000) && (__GLIBCXX__ >= 20250523))           \
  ) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
  // clang-format on
    #if !defined(LBAL_LIBCPP23_RANGES_REMOVE_POISON_PILLS)
      #define LBAL_LIBCPP23_RANGES_REMOVE_POISON_PILLS 202211L
    #endif
    #if !defined(LBAL_LIBCPP23_RANGES_RELAXED)
      #define LBAL_LIBCPP23_RANGES_RELAXED 202302L
    #endif
  #endif

  #if (LBAL_GCC_VERSION >= 150000) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    #if !defined(LBAL_LIBCPP23_COMMON_REFERENCE)
      #define LBAL_LIBCPP23_COMMON_REFERENCE 202302L
    #endif
  #endif

  //	SEEME libstdc++ holds `__cpp_lib_format` at `202110L` until 15.1, so
  //	these `<format>` papers go unreported before then. Its status page lists
  //	P2508R1 (`basic_format_string::get`) from 13.1 and P2510R3 (formatting
  //	pointers) from 13.2. libstdc++ 14 also has P2918R2’s `runtime_format`,
  //	which the status page doesn’t list. Pointer formatting and
  //	`runtime_format` are only declared in C++26 (or without
  //	`__STRICT_ANSI__`). Checked against libstdc++ 14; 15 reports all three.
  #if (LBAL_GCC_VERSION >= 130000)                                             \
      && (LBAL_GCC_VERSION < 150000)                                           \
      && LBAL_LIBCPP20_FORMAT
    #if !defined(LBAL_LIBCPP23_FORMAT_BASIC_FORMAT_STRING)
      #define LBAL_LIBCPP23_FORMAT_BASIC_FORMAT_STRING 202207L
    #endif

    #if (LBAL_GCC_VERSION >= 140000) && (LBAL_cpp_version > LBAL_CPP23_VERSION)
      #if !defined(LBAL_LIBCPP26_FORMAT_POINTERS)
        #define LBAL_LIBCPP26_FORMAT_POINTERS 202304L
      #endif
      #if !defined(LBAL_LIBCPP26_FORMAT_RUNTIME)
        #define LBAL_LIBCPP26_FORMAT_RUNTIME 202311L
      #endif
    #endif
  #endif

  //	SEEME libstdc++ ships these in C++26 without defining their SD-6
  //	macros: `<stdbit.h>` and `<stdckdint.h>` (P3370R1), listed in the GCC 15
  //	release notes, and `ranges::find_last` with a braced value (P3217R0),
  //	while `__cpp_lib_algorithm_default_value_type` stays at P2248R8’s
  //	`202403L`. The headers are also in Ubuntu’s libstdc++ 14 (dated
  //	2026-03-16), though no GCC 14 release note mentions them, so they’re set
  //	from 14 wherever `__has_include` finds them; P3217R0 is checked against
  //	15 (14 fails its probe).
  #if (LBAL_GCC_VERSION >= 140000) && (LBAL_cpp_version > LBAL_CPP23_VERSION)
    #if !defined(LBAL_LIBCPP26_STDBIT_H) && __has_include(<stdbit.h>)
      #define LBAL_LIBCPP26_STDBIT_H 202603L
    #endif
    #if !defined(LBAL_LIBCPP26_STDCKDINT_H) && __has_include(<stdckdint.h>)
      #define LBAL_LIBCPP26_STDCKDINT_H 202603L
    #endif
  #endif

  #if (LBAL_GCC_VERSION >= 150000) && (LBAL_cpp_version > LBAL_CPP23_VERSION)
    #if !defined(LBAL_LIBCPP26_ALGORITHM_DEFAULT_VALUE_TYPE)
      #define LBAL_LIBCPP26_ALGORITHM_DEFAULT_VALUE_TYPE 202603L
    #endif
  #endif

  //	SEEME With clang, libstdc++ 15’s P2757R3 checks don’t compile: in C++26,
  //	`basic_format_parse_context::check_dynamic_spec` calls a `consteval`
  //	member template that’s defined out of line, and clang treats it as
  //	undefined during constant evaluation. Every dynamic width or precision,
  //	e.g. `std::format("{:{}}", 1, 3)`, then fails to compile; C++20 and C++23
  //	modes are unaffected. Only the P2757R3 token is turned off, since the rest
  //	of `<format>` works.
  //	VERME Clang 23 with libstdc++ 15; a newer version of either is tested
  //	again.
  #if LBAL_TARGET_COMPILER_VANILLA_CLANG                                       \
      && (__clang_major__ < 24)                                                \
      && (LBAL_GCC_VERSION < 160000)                                           \
      && LBAL_LIBCPP26_FORMAT_TYPE_CHECK
    #undef LBAL_LIBCPP26_FORMAT_TYPE_CHECK
    #define LBAL_LIBCPP26_FORMAT_TYPE_CHECK 0
  #endif

  //	SEEME libstdc++ 16’s `submdspan` calls `static_extent` through a
  //	reference parameter inside `if constexpr`, which needs P2280R4 (unknown
  //	references in constant expressions); clang implements it from 20, so
  //	every `submdspan` call fails to compile with clang 19 and older. Checked
  //	against clang 19–22 with libstdc++ 16. The padded layouts themselves
  //	work, but P2642R6 also covers slicing them, so `SUBMDSPAN_PADDED` goes
  //	too.
  #if LBAL_TARGET_COMPILER_VANILLA_CLANG && (__clang_major__ < 20)
    #if LBAL_LIBCPP26_SUBMDSPAN
      #undef LBAL_LIBCPP26_SUBMDSPAN
      #define LBAL_LIBCPP26_SUBMDSPAN 0
    #endif
    #if LBAL_LIBCPP26_SUBMDSPAN_FIX
      #undef LBAL_LIBCPP26_SUBMDSPAN_FIX
      #define LBAL_LIBCPP26_SUBMDSPAN_FIX 0
    #endif
    #if LBAL_LIBCPP26_SUBMDSPAN_FUTURE_PROOF
      #undef LBAL_LIBCPP26_SUBMDSPAN_FUTURE_PROOF
      #define LBAL_LIBCPP26_SUBMDSPAN_FUTURE_PROOF 0
    #endif
    #if LBAL_LIBCPP26_SUBMDSPAN_PADDED
      #undef LBAL_LIBCPP26_SUBMDSPAN_PADDED
      #define LBAL_LIBCPP26_SUBMDSPAN_PADDED 0
    #endif
    #if LBAL_LIBCPP26_SUBMDSPAN_UPDATE
      #undef LBAL_LIBCPP26_SUBMDSPAN_UPDATE
      #define LBAL_LIBCPP26_SUBMDSPAN_UPDATE 0
    #endif
  #endif

  //	SEEME libstdc++ 16 reports `__cpp_lib_exception_ptr_cast` as `202506L`
  //	whatever the compiler, but at compile time its `exception_ptr_cast`
  //	rethrows the exception and catches it, and `make_exception_ptr` needs a
  //	`constexpr` exception object. Both need the compiler’s P3068R6
  //	(`__cpp_constexpr_exceptions`), which gcc 16 has and clang 22 doesn’t,
  //	so P3748R0 is only usable with it. The compiler’s macro decides, not the
  //	library version.
  #if !LBAL_CPP26_CONSTEXPR_EXCEPTIONS                                         \
      && LBAL_LIBCPP26_EXCEPTION_PTR_CAST_CONSTEXPR
    #undef LBAL_LIBCPP26_EXCEPTION_PTR_CAST_CONSTEXPR
    #define LBAL_LIBCPP26_EXCEPTION_PTR_CAST_CONSTEXPR 0
  #endif

  //	SEEME libstdc++’s `std::complex<float>`, `<double>` and `<long double>`
  //	store a GCC `__complex__` value, and their `operator*=` and `operator/=`
  //	use its built-in arithmetic, which clang can’t evaluate at compile time.
  //	So P0415R1 isn’t complete with clang, whatever the libstdc++ version.
  //	VERME Clang 23; a newer clang is tested again.
  #if LBAL_TARGET_COMPILER_VANILLA_CLANG                                       \
      && (__clang_major__ < 24)                                                \
      && LBAL_LIBCPP20_CONSTEXPR_COMPLEX
    #undef LBAL_LIBCPP20_CONSTEXPR_COMPLEX
    #define LBAL_LIBCPP20_CONSTEXPR_COMPLEX 0
  #endif

  #if !defined(LBAL_LIBCPP17_TO_CHARS)                                         \
      && LBAL_LIBCPP17_TO_CHARS_INTEGER                                        \
      && LBAL_LIBCPP17_TO_CHARS_FP
    #define LBAL_LIBCPP17_TO_CHARS LBAL_LIBCPP17_TO_CHARS_FP
  #endif

  //	We get rid of this since it isn’t an officially supported feature.
  #undef LBAL_GCC_VERSION
#else
  #error                                                                       \
      "lbalStandardLibraryLibStdCppPostInitialization.hpp was directly included with the incorrect Standard Library implementation"
#endif
