/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalStandardLibraryLibCppPostInitialization.hpp”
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
  libc++ Standard Library
*/

#if LBAL_TARGET_STANDARD_LIBRARY_LIBCPP
  //	C++14 Library Features (these are all supported in all Apple clangs)
  #if LBAL_cpp_version > LBAL_CPP11_VERSION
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
  #endif    //	LBAL_CPP14_VERSION

  //	C++17 Library Features
  //
  //	SEEME - bitweeder
  //	Many of the features that only recently received SD-6 macros have not
  //	been fully validated, yet. However, features we know not to be available
  //	have been stripped out; similarly, we don’t contradict `<version>` when
  //	it explicitly says a feature is unsupported, though we occasionally
  //	contradict it when it claims support that isn’t there (e.g., for
  //	`__cpp_lib_hardware_interference_size`). If there are inaccuracies, they
  //	most likely affect clangs older than version 8.
  #if LBAL_cpp_version > LBAL_CPP14_VERSION
    #if !defined(LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR)
      #define LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR 201603L
    #endif  //	LBAL_LIBCPP17_ADDRESSOF_CONSTEXPR

    #if !defined(LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL)
      #define LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL 201411L
    #endif  //	LBAL_LIBCPP17_ALLOCATOR_TRAITS_IS_ALWAYS_EQUAL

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

    #if !defined(LBAL_LIBCPP17_BOOL_CONSTANT)
      #define LBAL_LIBCPP17_BOOL_CONSTANT 201505L
    #endif  //	LBAL_LIBCPP17_BOOL_CONSTANT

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

    #if !defined(LBAL_LIBCPP17_HYPOT)
      #define LBAL_LIBCPP17_HYPOT 201603L
    #endif  //	LBAL_LIBCPP17_HYPOT

    #if !defined(LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS)
      #define LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS 201505L
    #endif  //	LBAL_LIBCPP17_INCOMPLETE_CONTAINER_ELEMENTS

    #if !defined(LBAL_LIBCPP17_INVOKE)
      #define LBAL_LIBCPP17_INVOKE 201411L
    #endif  //	LBAL_LIBCPP17_INVOKE

    #if !defined(LBAL_LIBCPP17_IS_AGGREGATE)
      #define LBAL_LIBCPP17_IS_AGGREGATE 201703L
    #endif  //	LBAL_LIBCPP17_IS_AGGREGATE

    #if !defined(LBAL_LIBCPP17_IS_INVOCABLE)
      #define LBAL_LIBCPP17_IS_INVOCABLE 201703L
    #endif  //	LBAL_LIBCPP17_IS_INVOCABLE

    #if !defined(LBAL_LIBCPP17_IS_SWAPPABLE)
      #define LBAL_LIBCPP17_IS_SWAPPABLE 201603L
    #endif  //	LBAL_LIBCPP17_IS_SWAPPABLE

    #if !defined(LBAL_LIBCPP17_LOGICAL_TRAITS)
      #define LBAL_LIBCPP17_LOGICAL_TRAITS 201510L
    #endif  //	LBAL_LIBCPP17_LOGICAL_TRAITS

    #if !defined(LBAL_LIBCPP17_MAKE_FROM_TUPLE)
      #define LBAL_LIBCPP17_MAKE_FROM_TUPLE 201606L
    #endif  //	LBAL_LIBCPP17_MAKE_FROM_TUPLE

    #if !defined(LBAL_LIBCPP17_MAP_TRY_EMPLACE)
      #define LBAL_LIBCPP17_MAP_TRY_EMPLACE 201411L
    #endif  //	LBAL_LIBCPP17_MAP_TRY_EMPLACE

    #if !defined(LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS)
      #define LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS 201411L
    #endif  //	LBAL_LIBCPP17_NONMEMBER_CONTAINER_ACCESS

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

    #if !defined(LBAL_LIBCPP17_SHARED_MUTEX)
      #define LBAL_LIBCPP17_SHARED_MUTEX 201505L
    #endif  //	LBAL_LIBCPP17_SHARED_MUTEX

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

    #if !defined(LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS)
      #define LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS 201411L
    #endif  //	LBAL_LIBCPP17_UNCAUGHT_EXCEPTIONS

    #if !defined(LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE)
      #define LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE 201411L
    #endif  //	LBAL_LIBCPP17_UNORDERED_MAP_TRY_EMPLACE

    #if !defined(LBAL_LIBCPP17_VARIANT)
      #define LBAL_LIBCPP17_VARIANT 201606L
    #endif  //	LBAL_LIBCPP17_VARIANT

    #if !defined(LBAL_LIBCPP17_VOID_T)
      #define LBAL_LIBCPP17_VOID_T 201411L
    #endif  //	LBAL_LIBCPP17_VOID_T

    #if (_LIBCPP_VERSION >= 6000)
      #if !defined(LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS)
        #define LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS 201606L
      #endif  //	LBAL_LIBCPP17_HAS_UNIQUE_OBJECT_REPRESENTATIONS

      #if !defined(LBAL_LIBCPP17_LAUNDER)
        #define LBAL_LIBCPP17_LAUNDER 201606L
      #endif  //	LBAL_LIBCPP17_LAUNDER
    #endif    //	6000

    #if (_LIBCPP_VERSION >= 7000)
      #if !defined(LBAL_LIBCPP17_FILESYSTEM)
        #define LBAL_LIBCPP17_FILESYSTEM 201603L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM

      #if !defined(LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED)
        #define LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED 201606L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM_PATHS_EXPANDED

      #if !defined(LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING)
        #define LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING 201703L
      #endif  //	LBAL_LIBCPP17_FILESYSTEM_DIRECTORY_ENTRY_CACHING
    #endif    //	76000

    #if (_LIBCPP_VERSION >= 8000)
      #if !defined(LBAL_LIBCPP17_NODE_EXTRACT)
        #define LBAL_LIBCPP17_NODE_EXTRACT 201606L
      #endif  //	LBAL_LIBCPP17_NODE_EXTRACT
    #endif    //	76000
  #endif      //	LBAL_CPP17_VERSION

  //	C++20 Library Features
  //	These overrides are not exhaustive; we focus specifically on features
  //	which are known to have valid implementations, but missing or incorrect
  //	SD-6 values in `<version>` for at least some iterations of libc++.
  #if LBAL_cpp_version > LBAL_CPP17_VERSION
    #if (_LIBCPP_VERSION >= 6000)
      #if !defined(LBAL_LIBCPP20_REMOVE_CVREF)
        #define LBAL_LIBCPP20_REMOVE_CVREF 201711
      #endif  //	LBAL_LIBCPP20_REMOVE_CVREF

      #if !defined(LBAL_LIBCPP20_STARTS_ENDS_WITH)
        #define LBAL_LIBCPP20_STARTS_ENDS_WITH 201711L
      #endif  //	LBAL_LIBCPP20_STARTS_ENDS_WITH

      #if !defined(LBAL_LIBCPP20_TO_ADDRESS)
        #define LBAL_LIBCPP20_TO_ADDRESS 201711L
      #endif  //	LBAL_LIBCPP20_TO_ADDRESS
    #endif    //	6000

    #if (_LIBCPP_VERSION >= 7000)
      #if !defined(LBAL_LIBCPP20_ENDIAN)
        #define LBAL_LIBCPP20_ENDIAN 201907L
      #endif  //	LBAL_LIBCPP20_ENDIAN

      //	SEEME libc++ has had the P0355R7 calendar types since 7, but not
      //	the whole paper: as of LLVM 21 it has no `parse`/`from_stream` or
      //	`clock_cast`, and its time zone database is experimental. It
      //	reports `__cpp_lib_chrono` as `201611L`, so
      //	`LBAL_LIBCPP20_CHRONO_CALENDAR` and `LBAL_LIBCPP20_CHRONO_FIXES`
      //	stay `0`; the types get their own token.
      #if !defined(LBAL_LIBCPP20_CHRONO_CALENDAR_TYPES)
        #define LBAL_LIBCPP20_CHRONO_CALENDAR_TYPES 201611L
      #endif  //	LBAL_LIBCPP20_CHRONO_CALENDAR_TYPES
    #endif    //	7000

    #if (_LIBCPP_VERSION >= 8000)
      #if !defined(LBAL_LIBCPP20_TYPE_IDENTITY)
        #define LBAL_LIBCPP20_TYPE_IDENTITY 201806L
      #endif  //	LBAL_LIBCPP20_TYPE_IDENTITY
    #endif    //	8000
  #endif      //	LBAL_CPP20_VERSION

  //	SEEME libc++ has float and double `to_chars` from 14 and `from_chars`
  //	from 20, but never defines `__cpp_lib_to_chars`, as it has no long
  //	double `from_chars`. Its availability macros, which `<version>` pulls
  //	in, say whether both work for the deployment target: on Apple
  //	platforms they live in the OS’s dylib. The `from_chars` macro only
  //	exists from libc++ 20.
  #if !defined(LBAL_LIBCPP17_TO_CHARS_FP)                                      \
      && (LBAL_cpp_version > LBAL_CPP14_VERSION)                               \
      && defined(_LIBCPP_AVAILABILITY_HAS_FROM_CHARS_FLOATING_POINT)
    #if _LIBCPP_AVAILABILITY_HAS_TO_CHARS_FLOATING_POINT                       \
        && _LIBCPP_AVAILABILITY_HAS_FROM_CHARS_FLOATING_POINT
      #define LBAL_LIBCPP17_TO_CHARS_FP 201611L
    #endif
  #endif

  //	SEEME `LBAL_LIBCPP17_TO_CHARS` is the full feature, which includes long
  //	double. libc++ lacks long double `from_chars`, so the token is only set
  //	if libc++ defines `__cpp_lib_to_chars` itself.

  //	SEEME libc++ 17 and 18 ship a working `<format>` in C++20 and later
  //	(P0645R10 and the DRs P2216R3 and P2418R2, complete from 15), but their
  //	`<version>` leaves `__cpp_lib_format` commented out; libc++ 19 is the
  //	first to define it. We use `202106L`, the value libc++ left commented
  //	out, since P2372R3, which shares `202110L` with P2418R2, isn’t done
  //	until 21. P2418R2 is listed as complete from 15, but libc++ 17 and 18
  //	reject a format string whose argument’s formatter needs a non-`const`
  //	object, so `LBAL_LIBCPP23_FORMAT_GENERATOR` stays `0` there. Off Apple
  //	platforms, floating-point `to_chars` is always in the library, so
  //	there’s no availability check. See libc++’s
  //	`docs/Status/Cxx20Papers.csv`; checked against libc++ 17 and 18.
  #if (_LIBCPP_VERSION >= 170000)                                              \
      && (_LIBCPP_VERSION < 190000)                                            \
      && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    #if __has_include(<format>)
      #if !defined(LBAL_LIBCPP20_FORMAT)
        #define LBAL_LIBCPP20_FORMAT 202106L
      #endif
      #if !defined(LBAL_LIBCPP23_FORMAT)
        #define LBAL_LIBCPP23_FORMAT 202106L
      #endif
    #endif
  #endif

  //	SEEME libc++ 17 and 18 report `__cpp_lib_ranges` as `202207L` in C++20
  //	and later, but P2387R3 (`range_adaptor_closure`) is only complete from
  //	19, and P2494R2 (move-only types in range adaptors, listed as complete
  //	from 17) only applies in C++23 before 19. Checked against libc++ 17–19.
  #if (_LIBCPP_VERSION < 190000)
    #if LBAL_LIBCPP23_RANGES_USER_ADAPTOR_PIPES
      #undef LBAL_LIBCPP23_RANGES_USER_ADAPTOR_PIPES
      #define LBAL_LIBCPP23_RANGES_USER_ADAPTOR_PIPES 0
    #endif
    #if (LBAL_cpp_version <= LBAL_CPP20_VERSION)                               \
        && LBAL_LIBCPP23_RANGES_SUPPORT_MOVE_ONLY_TYPES
      #undef LBAL_LIBCPP23_RANGES_SUPPORT_MOVE_ONLY_TYPES
      #define LBAL_LIBCPP23_RANGES_SUPPORT_MOVE_ONLY_TYPES 0
    #endif
  #endif

  //	SEEME libc++ 19 and 20 report `__cpp_lib_format` as `202110L`, but
  //	P2372R3 (locale handling in chrono formatters), which shares that value,
  //	is only complete from libc++ 21.
  #if (_LIBCPP_VERSION < 210000) && LBAL_LIBCPP23_FORMAT_LOCALE
    #undef LBAL_LIBCPP23_FORMAT_LOCALE
    #define LBAL_LIBCPP23_FORMAT_LOCALE 0
  #endif

  //	SEEME libc++ ships these without reporting them, usually because a
  //	macro is held at a lower value until an unrelated paper that shares the
  //	next value is done. Versions are from libc++’s status pages
  //	(`docs/Status/Cxx{17,20,26}Papers.csv`).
  //
  //	C++17: P0426R1 (`constexpr` `char_traits` and `string_view`, libc++ 4)
  //	is reported only from C++20, as `__cpp_lib_constexpr_string{,_view}`.
  //	The `constexpr` iterators of `array` and `string_view` (P0031R0,
  //	libc++ 4, and P0858R0, libc++ 12) work in C++17 too, but
  //	`__cpp_lib_array_constexpr` and `__cpp_lib_string_view` stay at their
  //	C++17 values there.
  #if (LBAL_cpp_version > LBAL_CPP14_VERSION)
    #if !defined(LBAL_LIBCPP17_CONSTEXPR_STRING) && __has_include(<string>)
      #define LBAL_LIBCPP17_CONSTEXPR_STRING 201611L
    #endif
    #if !defined(LBAL_LIBCPP17_CONSTEXPR_STRING_VIEW) && __has_include(<string_view>)
      #define LBAL_LIBCPP17_CONSTEXPR_STRING_VIEW 201611L
    #endif
    #if (_LIBCPP_VERSION >= 12000)
      #if !defined(LBAL_LIBCPP20_ARRAY_CONSTEXPR_ITERATOR) && __has_include(<array>)
        #define LBAL_LIBCPP20_ARRAY_CONSTEXPR_ITERATOR 201803L
      #endif
      #if !defined(LBAL_LIBCPP20_STRING_VIEW_CONSTEXPR_ITERATOR)               \
          && __has_include(<string_view>)
        #define LBAL_LIBCPP20_STRING_VIEW_CONSTEXPR_ITERATOR 201803L
      #endif
    #endif
  #endif

  //	C++14 and C++17: before libc++ 20, `<barrier>`, `<latch>`, `<semaphore>`
  //	and `atomic::wait` (P1135R6, libc++ 11) are declared from C++14, but
  //	their macros only from C++20. libc++ 20 limits them to C++20. Checked
  //	against libc++ 19 and 20.
  #if (_LIBCPP_VERSION >= 11000)                                               \
      && (_LIBCPP_VERSION < 200000)                                            \
      && (LBAL_cpp_version > LBAL_CPP11_VERSION)                               \
      && (LBAL_cpp_version <= LBAL_CPP17_VERSION)
    #if !defined(LBAL_LIBCPP20_ATOMIC_WAIT) && __has_include(<atomic>)
      #define LBAL_LIBCPP20_ATOMIC_WAIT 201907L
    #endif
    #if !defined(_LIBCPP_HAS_NO_THREADS)                                       \
        && (!defined(_LIBCPP_HAS_THREADS) || _LIBCPP_HAS_THREADS)
      #if !defined(LBAL_LIBCPP20_BARRIER) && __has_include(<barrier>)
        #define LBAL_LIBCPP20_BARRIER 201907L
      #endif
      #if !defined(LBAL_LIBCPP20_LATCH) && __has_include(<latch>)
        #define LBAL_LIBCPP20_LATCH 201907L
      #endif
      #if !defined(LBAL_LIBCPP20_SEMAPHORE) && __has_include(<semaphore>)
        #define LBAL_LIBCPP20_SEMAPHORE 201907L
      #endif
    #endif
  #endif

  //	C++17: libc++ 17 declares `atomic_signed_lock_free` and
  //	`atomic_unsigned_lock_free` from C++17; 18 limits them to C++20.
  //	Versions before 17 aren’t checked.
  #if (_LIBCPP_VERSION >= 170000)                                              \
      && (_LIBCPP_VERSION < 180000)                                            \
      && (LBAL_cpp_version > LBAL_CPP14_VERSION)                               \
      && (LBAL_cpp_version <= LBAL_CPP17_VERSION)                              \
      && !defined(LBAL_LIBCPP20_ATOMIC_LOCK_FREE_TYPE_ALIASES)                 \
      && __has_include(<atomic>)
    #define LBAL_LIBCPP20_ATOMIC_LOCK_FREE_TYPE_ALIASES 201907L
  #endif

  //	C++20 and later: libc++ ships these before 20, but only sets their
  //	macros from 20; its status pages (`Cxx20Papers.csv`, `Cxx2cPapers.csv`
  //	on `release/20.x`) say so. P0020R6 (floating-point atomics, libc++ 18),
  //	P1020R1 and P1973R1 (`make_shared_for_overwrite` and friends, 16),
  //	P2231R1 (`constexpr` `optional` and `variant`, 19), and in C++23,
  //	P1206R7 (the containers’ range constructors and members, 17). In C++26,
  //	P2637R3 (member `visit`): `variant`’s is done in 18, and the status page
  //	lists the paper as partial there only because `basic_format_arg`’s isn’t,
  //	which the token doesn’t cover. libc++ 19 reports `__cpp_lib_optional` as
  //	`202110L` in C++23, which covers P2231R1 there. Checked against libc++
  //	17–20.
  #if (LBAL_cpp_version > LBAL_CPP17_VERSION) && (_LIBCPP_VERSION < 200000)
    #if (_LIBCPP_VERSION >= 180000)                                            \
        && !defined(LBAL_LIBCPP20_ATOMIC_FLOAT)                                \
        && __has_include(<atomic>)
      #define LBAL_LIBCPP20_ATOMIC_FLOAT 201711L
    #endif
    #if (_LIBCPP_VERSION >= 160000)                                            \
        && !defined(LBAL_LIBCPP20_SMART_PTR_FOR_OVERWRITE)                     \
        && __has_include(<memory>)
      #define LBAL_LIBCPP20_SMART_PTR_FOR_OVERWRITE 202002L
    #endif
    #if (_LIBCPP_VERSION >= 190000)
      #if !defined(LBAL_LIBCPP23_OPTIONAL_CONSTEXPR) && __has_include(<optional>)
        #define LBAL_LIBCPP23_OPTIONAL_CONSTEXPR 202106L
      #endif
      #if !defined(LBAL_LIBCPP23_VARIANT_CONSTEXPR) && __has_include(<variant>)
        #define LBAL_LIBCPP23_VARIANT_CONSTEXPR 202106L
      #endif
    #endif
    #if (_LIBCPP_VERSION >= 170000)                                            \
        && (LBAL_cpp_version > LBAL_CPP20_VERSION)                             \
        && !defined(LBAL_LIBCPP23_CONTAINERS_RANGES)                           \
        && __has_include(<vector>)
      #define LBAL_LIBCPP23_CONTAINERS_RANGES 202202L
    #endif
    #if (_LIBCPP_VERSION >= 180000)                                            \
        && (LBAL_cpp_version > LBAL_CPP23_VERSION)                             \
        && !defined(LBAL_LIBCPP26_VARIANT_VISITOR)                             \
        && __has_include(<variant>)
      #define LBAL_LIBCPP26_VARIANT_VISITOR 202306L
    #endif
  #endif

  //	C++20 and later: P2510R3 (formatting pointers, libc++ 17, a DR against
  //	C++20). `__cpp_lib_format` is held at `202110L`.
  #if (LBAL_cpp_version > LBAL_CPP17_VERSION)                                  \
      && (_LIBCPP_VERSION >= 170000)                                           \
      && LBAL_LIBCPP20_FORMAT                                                  \
      && !defined(LBAL_LIBCPP26_FORMAT_POINTERS)
    #define LBAL_LIBCPP26_FORMAT_POINTERS 202304L
  #endif

  //	C++20 and later, as defect reports: P2602R2 (poison pills, libc++ 19),
  //	P2609R3 (relaxed indirect callable concepts, 20) and P2655R3
  //	(`common_reference`, 21). `__cpp_lib_ranges` and
  //	`__cpp_lib_common_reference` only reach those values in C++23.
  #if (LBAL_cpp_version > LBAL_CPP17_VERSION)
    #if (_LIBCPP_VERSION >= 190000)                                            \
        && !defined(LBAL_LIBCPP23_RANGES_REMOVE_POISON_PILLS)
      #define LBAL_LIBCPP23_RANGES_REMOVE_POISON_PILLS 202211L
    #endif
    #if (_LIBCPP_VERSION >= 200000) && !defined(LBAL_LIBCPP23_RANGES_RELAXED)
      #define LBAL_LIBCPP23_RANGES_RELAXED 202302L
    #endif
    #if (_LIBCPP_VERSION >= 210000) && !defined(LBAL_LIBCPP23_COMMON_REFERENCE)
      #define LBAL_LIBCPP23_COMMON_REFERENCE 202302L
    #endif
  #endif

  //	C++26: P2637R3 (member `visit`, libc++ 19; `__cpp_lib_format` is
  //	blocked by P2419R2), P2918R2 (`runtime_format`, 18–22, also behind
  //	`__cpp_lib_format`), P3953R3 (renamed to `dynamic_format`, 23), P2592R3
  //(`chrono` hashing, libc++ 22), P2821R5
  //	(`span::at`, 18), P2497R0 (`to_chars` result testing, 18), P2819R2
  //	(tuple protocol for `complex`, 19) and P3379R0 (constrained `expected`
  //	equality, 21).
  #if (LBAL_cpp_version > LBAL_CPP23_VERSION)
    #if (_LIBCPP_VERSION >= 190000)                                            \
        && LBAL_LIBCPP20_FORMAT                                                \
        && !defined(LBAL_LIBCPP26_FORMAT_MEMBER_VISIT)
      #define LBAL_LIBCPP26_FORMAT_MEMBER_VISIT 202306L
    #endif
    //	SEEME libc++ 23 implements P3953R3, which renamed `runtime_format` to
    //	`dynamic_format`, so the old name is gone from 23 on. This upper bound
    //	is a removal, not a VERME; from 23, both tokens are set to the value
    //	`__cpp_lib_format` would have if libc++ reported P3953R3.
    #if (_LIBCPP_VERSION >= 180000)                                            \
        && (_LIBCPP_VERSION < 230000)                                          \
        && LBAL_LIBCPP20_FORMAT                                                \
        && !defined(LBAL_LIBCPP26_FORMAT_RUNTIME)
      #define LBAL_LIBCPP26_FORMAT_RUNTIME 202311L
    #endif
    #if (_LIBCPP_VERSION >= 230000) && LBAL_LIBCPP20_FORMAT
      #if !defined(LBAL_LIBCPP26_FORMAT_RUNTIME_RENAMING)
        #define LBAL_LIBCPP26_FORMAT_RUNTIME_RENAMING 202603L
      #endif
      #if !defined(LBAL_LIBCPP26_FORMAT_RUNTIME)
        #define LBAL_LIBCPP26_FORMAT_RUNTIME 202603L
      #endif
    #endif
    //	SEEME libc++ 21 completes P3379R0, but leaves
    //	`__cpp_lib_constrained_equality` commented out until 22, because
    //	P2944R3, which shares it, is listed as partial in 21.
    #if (_LIBCPP_VERSION >= 210000)                                            \
        && !defined(LBAL_LIBCPP26_CONSTRAINED_EQUALITY_EXPECTED)               \
        && __has_include(<expected>)
      #define LBAL_LIBCPP26_CONSTRAINED_EQUALITY_EXPECTED 202411L
    #endif
    #if (_LIBCPP_VERSION >= 220000)                                            \
        && !defined(LBAL_LIBCPP26_CHRONO_HASHING)                              \
        && __has_include(<chrono>)
      #define LBAL_LIBCPP26_CHRONO_HASHING 202306L
    #endif
    #if (_LIBCPP_VERSION >= 180000)                                            \
        && !defined(LBAL_LIBCPP26_SPAN_AT)                                     \
        && __has_include(<span>)
      #define LBAL_LIBCPP26_SPAN_AT 202311L
    #endif
    #if (_LIBCPP_VERSION >= 180000)                                            \
        && !defined(LBAL_LIBCPP26_TO_CHARS_BOOL_TEST)                          \
        && __has_include(<charconv>)
      #define LBAL_LIBCPP26_TO_CHARS_BOOL_TEST 202306L
    #endif
    #if (_LIBCPP_VERSION >= 190000)                                            \
        && !defined(LBAL_LIBCPP26_TUPLE_LIKE_COMPLEX)                          \
        && __has_include(<complex>)
      #define LBAL_LIBCPP26_TUPLE_LIKE_COMPLEX 202311L
    #endif
  #endif

  //	SEEME libc++ only partly implements P2693R1: `thread::id` has a
  //	formatter from libc++ 17, but there is no `<stacktrace>`, so it never
  //	defines `__cpp_lib_formatters` and `LBAL_LIBCPP23_FORMATTERS` stays `0`.
  //	The `thread::id` part gets its own token. It needs a usable `<format>`,
  //	which `LBAL_LIBCPP20_FORMAT` reflects, and thread support. No generated
  //	SD-6 mapping or header check covers this token, so we check the headers
  //	here too.
  #if !defined(LBAL_LIBCPP23_FORMATTERS_THREAD_ID)                             \
      && (LBAL_cpp_version > LBAL_CPP20_VERSION)                               \
      && (_LIBCPP_VERSION >= 170000)                                           \
      && LBAL_LIBCPP20_FORMAT                                                  \
      && !defined(_LIBCPP_HAS_NO_THREADS)                                      \
      && (!defined(_LIBCPP_HAS_THREADS) || _LIBCPP_HAS_THREADS)
    #if __has_include(<format>) && __has_include(<thread>)
      #define LBAL_LIBCPP23_FORMATTERS_THREAD_ID 202302L
    #endif
  #endif

  //	SEEME libc++ implements P2508R1 (`basic_format_string`) from 15, in C++20
  //	and later, but holds `__cpp_lib_format` at `202110L` because P2419R2,
  //	which shares `202207L`, isn’t done. `LBAL_LIBCPP20_FORMAT` says
  //	`<format>` is usable: libc++ only reports it when floating-point
  //	`to_chars` is available, since `std::format` doesn’t compile otherwise.
  #if !defined(LBAL_LIBCPP23_FORMAT_BASIC_FORMAT_STRING) && LBAL_LIBCPP20_FORMAT
    #define LBAL_LIBCPP23_FORMAT_BASIC_FORMAT_STRING 202207L
  #endif

  //	SEEME libc++ implements only the type traits from P2255R2 (from 21, when
  //	the compiler has both builtins), not the `pair`, `tuple` and `INVOKE<R>`
  //	changes, so it never defines `__cpp_lib_reference_from_temporary` and
  //	`LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY` stays `0`.
  #if !defined(LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY_TRAITS)                  \
      && (LBAL_cpp_version > LBAL_CPP20_VERSION)                               \
      && (_LIBCPP_VERSION >= 210000)                                           \
      && __has_builtin(__reference_constructs_from_temporary)                  \
      && __has_builtin(__reference_converts_from_temporary)
    #define LBAL_LIBCPP23_REFERENCE_FROM_TEMPORARY_TRAITS 202202L
  #endif

  //	SEEME libc++ only provides `std::hardware_destructive_interference_size`
  //	and `std::hardware_constructive_interference_size` when the compiler
  //	predefines `__GCC_DESTRUCTIVE_SIZE` and `__GCC_CONSTRUCTIVE_SIZE` (gcc
  //	12+, clang 19+). libc++ 17–19 define the feature macro under the same
  //	condition; newer versions use the macros unconditionally, and versions
  //	before 15 could claim the feature without providing it. So the
  //	compiler’s macros, not the library version, decide; gcc 12+ with
  //	libc++ 17 or 18 does have the feature.
  #if (                                                                        \
      (_LIBCPP_VERSION < 15000)                                                \
      || !defined(__GCC_DESTRUCTIVE_SIZE)                                      \
      || !defined(__GCC_CONSTRUCTIVE_SIZE)                                     \
  ) && LBAL_LIBCPP17_HARDWARE_INTERFERENCE_SIZE
    #undef LBAL_LIBCPP17_HARDWARE_INTERFERENCE_SIZE
    #define LBAL_LIBCPP17_HARDWARE_INTERFERENCE_SIZE 0
  #endif

  //  This was erroneously reported as implemented in previous versions.
  #if (_LIBCPP_VERSION < 230000)
    #if defined(LBAL_LIBCPP26_BIND_FRONT_NTTP_CALLABLES)
      #undef LBAL_LIBCPP26_BIND_FRONT_NTTP_CALLABLES
      #define LBAL_LIBCPP26_BIND_FRONT_NTTP_CALLABLES 0
    #endif  //	LBAL_LIBCPP26_BIND_FRONT_NTTP_CALLABLES
  #endif    //  230000

  #if (_LIBCPP_VERSION < 240000)
    //  `libc++` actually splits this between `std::priority_queue` (via
    //  `std::vector`) and `std::queue` (via `std::deque`) implementations, and
    //  at least as of Clang 23, only supports the former, which is split out
    //  into a proxy value as `LBAL_LIBCPP26_CONSTEXPR_QUEUE_PRIORITY_QUEUE`.
    //  VERME libc++ 23; libc++ 24 is tested again.
    #if defined(LBAL_LIBCPP26_CONSTEXPR_QUEUE)
      #undef LBAL_LIBCPP26_CONSTEXPR_QUEUE
      #define LBAL_LIBCPP26_CONSTEXPR_QUEUE 0
    #endif  //  LBAL_LIBCPP26_CONSTEXPR_QUEUE
  #endif    //  240000

  //	`std::result_of` was removed in C++20 (P0619R4), but
  //	`__cpp_lib_result_of_sfinae` is still advertised. libc++ only keeps
  //	it when `_LIBCPP_ENABLE_CXX20_REMOVED_TYPE_TRAITS` is defined.
  #if (LBAL_cpp_version > LBAL_CPP17_VERSION)                                  \
      && !defined(_LIBCPP_ENABLE_CXX20_REMOVED_TYPE_TRAITS)
    #if LBAL_LIBCPP14_RESULT_OF_SFINAE
      #undef LBAL_LIBCPP14_RESULT_OF_SFINAE
      #define LBAL_LIBCPP14_RESULT_OF_SFINAE 0
    #endif
  #endif
  //	SEEME libc++ declares `atomic_flag::test`, `atomic_flag_test` and
  //	`atomic_flag_test_explicit` in every mode; only `wait`/`notify` and the
  //	clearing default constructor are C++20-only. `__cpp_lib_atomic_flag_test`
  //	is defined from C++20, so the token is set in older modes here. Checked
  //	against the headers on `release/17.x` to `release/23.x`, and run with
  //	libc++ 17–22; found by CI’s C++17 run on macOS.
  #if (_LIBCPP_VERSION >= 170000) && !defined(LBAL_LIBCPP20_ATOMIC_FLAG_TEST)
    #define LBAL_LIBCPP20_ATOMIC_FLAG_TEST 201907L
  #endif
#else
  #error                                                                       \
      "lbalStandardLibraryLibCppPostInitialization.hpp was directly included with the incorrect Standard Library implementation"
#endif
