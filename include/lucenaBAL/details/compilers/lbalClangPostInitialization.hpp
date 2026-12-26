/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalAppleClangPostInitialization.hpp”
  Copyright © 2019-2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  See `lbalFeatureSetup.hpp` for descriptions of the various tokens.

------------------------------------------------------------------------------*/

#pragma once

//	lbal
#include <lucenaBAL/lbalConfig.hpp>

#include <lucenaBAL/details/lbalDetectCompiler.hpp>
#include <lucenaBAL/details/lbalKnownVersions.hpp>

/*------------------------------------------------------------------------------
  llvm/clang compiler
*/

#if LBAL_TARGET_COMPILER_VANILLA_CLANG
//	C++98 features
//
//	These can be conditionally disabled. The older-style feature tests are
//	used in case the newer-style is unsupported, so they are checked after
//	the SD-6 checks have been performed.

  #if !defined(LBAL_CPP03_EXCEPTIONS) && __has_feature(__cxx_exceptions__)
    #define LBAL_CPP03_EXCEPTIONS 199711L
  #endif

  #if !defined(LBAL_CPP03_RTTI) && __has_feature(__cxx_exceptions__)
    #define LBAL_CPP03_RTTI 199711L
  #endif

//	C++20 features

  #if (__clang_major__ >= 6) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
  //	SEEME - bitweeder
  //	None of these have SD-6 macros, so we rely on a compiler version check
  //	and a language test. This will miss back-ported extensions, but will
  //	pick up preview implementations.

    #if !defined(LBAL_CPP20_ALLOW_LAMBDA_CAPTURE_EQUALS_THIS)
      #define LBAL_CPP20_ALLOW_LAMBDA_CAPTURE_EQUALS_THIS 1L
    #endif

    #if !defined(LBAL_CPP20_CONST_REF_QUALIFIED_POINTERS_TO_MEMBERS)
      #define LBAL_CPP20_CONST_REF_QUALIFIED_POINTERS_TO_MEMBERS 1L
    #endif

    #if !defined(LBAL_CPP20_DEFAULT_MEMBER_INITIALIZERS_FOR_BIT_FIELDS)
      #define LBAL_CPP20_DEFAULT_MEMBER_INITIALIZERS_FOR_BIT_FIELDS 1L
    #endif
  #endif

  #if (__clang_major__ >= 8) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME - bitweeder
    //	None of these have SD-6 macros, so we rely on a compiler version check
    //	and a language test. This will miss back-ported extensions, but will
    //	pick up preview implementations.

    //	SEEME - bitweeder
    //	There is no SD-6 token for this.
    #if !defined(                                                              \
        LBAL_CPP20_DEFAULT_CONSTRUCTIBLE_AND_ASSIGNABLE_STATELESS_LAMBDAS      \
    )
      #define LBAL_CPP20_DEFAULT_CONSTRUCTIBLE_AND_ASSIGNABLE_STATELESS_LAMBDAS \
        1L
    #endif

    #if !defined(LBAL_CPP20_INIT_STATEMENTS_FOR_RANGE_BASED_FOR)
      #define LBAL_CPP20_INIT_STATEMENTS_FOR_RANGE_BASED_FOR 1L
    #endif
  #endif

  #if (__clang_major__ >= 9) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME - bitweeder
    //	This did not have a proper SD-6 token value until Dec 2019.
    #if !defined(LBAL_CPP20_CONSTEXPR_VIRTUAL_FUNCTION)
      #if defined(__cpp_constexpr) && (__cpp_constexpr >= 201806L)
        #define LBAL_CPP20_CONSTEXPR_VIRTUAL_FUNCTION __cpp_constexpr
      #else
        #define LBAL_CPP20_CONSTEXPR_VIRTUAL_FUNCTION 201806L
      #endif
    #endif

    //	SEEME - bitweeder
    //	This did not have a proper SD-6 token value until Dec 2019.
    #if !defined(LBAL_CPP20_INIT_CAPTURES_PACK_EXPANSION)
      #if defined(__cpp_init_captures) && (__cpp_init_captures >= 201803L)
        #define LBAL_CPP20_INIT_CAPTURES_PACK_EXPANSION __cpp_init_captures
      #else
        #define LBAL_CPP20_INIT_CAPTURES_PACK_EXPANSION 201803L
      #endif
    #endif

    //	SEEME - bitweeder
    //	This did not have a proper SD-6 token value until Dec 2019.
    #if !defined(LBAL_CPP20_GENERIC_LAMBDAS_TEMPLATE_PARAMETER_LIST)
      #if defined(__cpp_generic_lambdas) && (__cpp_generic_lambdas >= 201707L)
        #define LBAL_CPP20_GENERIC_LAMBDAS_TEMPLATE_PARAMETER_LIST             \
          __cpp_generic_lambdas
      #else
        #define LBAL_CPP20_GENERIC_LAMBDAS_TEMPLATE_PARAMETER_LIST 201707L
      #endif
    #endif

    #if !defined(LBAL_CPP20_VA_OPT)
      #define LBAL_CPP20_VA_OPT 1L
    #endif
  #endif

  #if (__clang_major__ >= 10) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME (bitweeder) This did not have a proper SD-6 token value until Dec
    //	2019.
    #if !defined(LBAL_CPP20_DESIGNATED_INITIALIZERS)
      #if defined(__cpp_designated_initializers)                               \
          && (__cpp_designated_initializers >= 201707L)
        #define LBAL_CPP20_DESIGNATED_INITIALIZERS __cpp_designated_initializers
      #else
        #define LBAL_CPP20_DESIGNATED_INITIALIZERS 201707L
      #endif
    #endif
  #endif

  #if (__clang_major__ >= 16) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME (bitweeder) There is no SD-6 token for this.
    #if !defined(LBAL_CPP20_TYPENAME_OPTIONAL)
      #define LBAL_CPP20_TYPENAME_OPTIONAL 1L
    #endif
  #endif

  #if (__clang_major__ >= 17) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME clang 17+ implements P1816R0 and P2082R1 (CTAD for aggregates),
    //	but doesn’t raise `__cpp_deduction_guides` to `201907L`, since that
    //	value also covers P1814R0 (CTAD for alias templates).
    #if !defined(LBAL_CPP20_DEDUCTION_GUIDES_FOR_AGGREGATES)
      #define LBAL_CPP20_DEDUCTION_GUIDES_FOR_AGGREGATES 201907L
    #endif
  #endif

  #if (__clang_major__ >= 18) && (LBAL_cpp_version > LBAL_CPP17_VERSION)
    //	SEEME The `cxx_generalized_nttp` proxy in the Initialization header
    //	fails under `-pedantic-errors`, which makes `__has_extension` match
    //	`__has_feature`, and there is no matching feature check. See that
    //	header for why only the `float` part is reported.
    #if !LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS
      #undef LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS
      #define LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS 1
    #endif
  #endif

  #if (__clang_major__ >= 12)
    //	SEEME There is no SD-6 token for this. clang 12+ accepts `__VA_OPT__`,
    //	including `#__VA_OPT__` (P1042R1), in every language mode without a
    //	diagnostic, even under `-pedantic-errors`.
    #if !defined(LBAL_CPP20_VA_OPT)
      #define LBAL_CPP20_VA_OPT 1L
    #endif
  #endif

  #if (LBAL_cpp_version <= LBAL_CPP17_VERSION)
    //  This can be erroneously defined for C++17. Preview modes such as
    //  `-std=c++2a` report a `__cplusplus` below the final C++20 value, so
    //  only C++17 and earlier are excluded.
    #if LBAL_CPP20_DESTROYING_DELETE
      #undef LBAL_CPP20_DESTROYING_DELETE
      #define LBAL_CPP20_DESTROYING_DELETE 0
    #endif
  #endif

  //	SEEME clang 17 and 18 predefine `__cpp_constexpr` as `202211L`
  //	(P2647R1), but P2448R2 (relaxing `constexpr` restrictions) only from
  //	clang 19; see clang’s C++ status page. Before that, a `constexpr`
  //	function with a non-literal parameter or return type is still an error.
  //	Checked against clang 17–20.
  #if (__clang_major__ < 19) && LBAL_CPP23_CONSTEXPR_RELAX_RESTRICTIONS
    #undef LBAL_CPP23_CONSTEXPR_RELAX_RESTRICTIONS
    #define LBAL_CPP23_CONSTEXPR_RELAX_RESTRICTIONS 0
  #endif

  //	SEEME clang implements these earlier features without reporting them.
  //	P1330R0 (changing the active member of a union in a `constexpr`
  //	function) is listed as “Clang 10” on clang’s C++ status page, but in
  //	C++20 mode `__cpp_constexpr` stays at `201907L` until clang 21. P0847R7
  //	(deducing `this`) is listed as “Clang 18”, but
  //	`__cpp_explicit_this_parameter` is only predefined from clang 20. Both
  //	probes compile with clang 19 under `-pedantic-errors`.
  #if (LBAL_cpp_version > LBAL_CPP17_VERSION)                                  \
      && (__clang_major__ >= 10)                                               \
      && !LBAL_CPP20_CONSTEXPR_CHANGE_ACTIVE_UNION_MEMBER
    #undef LBAL_CPP20_CONSTEXPR_CHANGE_ACTIVE_UNION_MEMBER
    #define LBAL_CPP20_CONSTEXPR_CHANGE_ACTIVE_UNION_MEMBER 202002L
  #endif
  #if (LBAL_cpp_version > LBAL_CPP20_VERSION)                                  \
      && (__clang_major__ >= 18)                                               \
      && !LBAL_CPP23_EXPLICIT_THIS_PARAMETER
    #undef LBAL_CPP23_EXPLICIT_THIS_PARAMETER
    #define LBAL_CPP23_EXPLICIT_THIS_PARAMETER 202110L
  #endif

  //	SEEME clang implements these C++23 features before predefining their
  //	SD-6 values. P2266R3 (simpler implicit move) is listed as “Clang 13” on
  //	clang’s C++ status page, but `__cpp_implicit_move` stays at P1825R0’s
  //	`202011L` until clang 19; P0849R8 (`auto(x)`) is listed as “Clang 15”,
  //	but `__cpp_auto_cast` is only predefined from clang 18. Both probes pass
  //	with clang 17 and 18. The Apple clang releases concerned are below the
  //	supported floor (Apple clang 21), so they aren’t mapped in the AppleClang
  //	header.
  #if (LBAL_cpp_version > LBAL_CPP20_VERSION)
    #if (__clang_major__ >= 13) && (LBAL_CPP23_IMPLICIT_MOVE < 202207L)
      #undef LBAL_CPP23_IMPLICIT_MOVE
      #define LBAL_CPP23_IMPLICIT_MOVE 202207L
    #endif
    #if (__clang_major__ >= 15) && !LBAL_CPP23_AUTO_CAST
      #undef LBAL_CPP23_AUTO_CAST
      #define LBAL_CPP23_AUTO_CAST 202110L
    #endif
  #endif

  //	SEEME clang implements these C++26 features without predefining their
  //	SD-6 macros. P2963R3 (ordering of constraints involving fold
  //	expressions) is listed as “Clang 19” on clang’s C++ status page, but
  //	`__cpp_fold_expressions` stays at `201603L`. P2841R7 (concept and
  //	variable-template template-parameters) is listed as “No” there, but
  //	clang 22 and 23 accept it in C++26 under `-pedantic-errors`, and 17–21
  //	reject it.
  #if (LBAL_cpp_version > LBAL_CPP23_VERSION)
    #if (__clang_major__ >= 19)                                                \
        && !defined(LBAL_CPP26_FOLD_EXPRESSIONS_CONSTRAINTS)
      #define LBAL_CPP26_FOLD_EXPRESSIONS_CONSTRAINTS 202406L
    #endif
    //	SEEME (claude) clang’s Microsoft name mangler crashes on any template
    //	with a concept template parameter, so with the MSVC ABI (clang-cl, or a
    //	`*-windows-msvc` target) the feature’s main use doesn’t compile; the
    //	Itanium ABI is unaffected. Found by CI’s clang-cl 22.1.3, and reproduced
    //	with `clang++-22 --target=x86_64-pc-windows-msvc -c`.
    //	The code is the same in clang 23 and in `main` as of December 2026, and
    //	the open fix (llvm/llvm-project#192951) only replaces the crash with an
    //	“unsupported” error.
    //	VERME (claude) clang 24 with the MSVC ABI; clang 25 is tested again.
    #if (__clang_major__ >= 22)                                                \
        && !(defined(_MSC_VER) && (__clang_major__ < 25))                      \
        && !defined(LBAL_CPP26_TEMPLATE_PARAMETERS)
      #define LBAL_CPP26_TEMPLATE_PARAMETERS 202502L
    #endif
  #endif

//	SEEME
//	Clang accepts many later-Standard features in earlier modes as
//	extensions, and predefines their SD-6 macros and `__has_cpp_attribute`
//	values regardless of mode. When extensions are errors, those features
//	aren’t usable, so we turn the tokens off. `-pedantic-errors` is the only
//	such case the preprocessor can see: it makes `__has_extension` match
//	`__has_feature`, and `c_static_assert` is only ever an extension in C++.
//	Narrower flags such as `-Werror=c++26-extensions` can’t be detected.
//
//	The version checks use “at most the previous Standard” since a
//	preview mode reports a `__cplusplus` value below the final one.

  #if (LBAL_cpp_version <= LBAL_CPP17_VERSION)                                 \
      && !__has_extension(c_static_assert)
    //	C++20 features offered as extensions
    #if LBAL_CPP20_ATTRIBUTE_LIKELY
      #undef LBAL_CPP20_ATTRIBUTE_LIKELY
      #define LBAL_CPP20_ATTRIBUTE_LIKELY 0
    #endif

    #if LBAL_CPP20_ATTRIBUTE_UNLIKELY
      #undef LBAL_CPP20_ATTRIBUTE_UNLIKELY
      #define LBAL_CPP20_ATTRIBUTE_UNLIKELY 0
    #endif

    #if LBAL_CPP20_ATTRIBUTE_NODISCARD_EXPANDED
      #undef LBAL_CPP20_ATTRIBUTE_NODISCARD_EXPANDED
      #define LBAL_CPP20_ATTRIBUTE_NODISCARD_EXPANDED 0
    #endif
  #endif

  #if (LBAL_cpp_version <= LBAL_CPP20_VERSION)                                 \
      && !__has_extension(c_static_assert)
    //	C++23 features offered as extensions
    #if LBAL_CPP23_ATTRIBUTE_ASSUME
      #undef LBAL_CPP23_ATTRIBUTE_ASSUME
      #define LBAL_CPP23_ATTRIBUTE_ASSUME 0
    #endif

    #if LBAL_CPP23_NAMED_CHARACTER_ESCAPES
      #undef LBAL_CPP23_NAMED_CHARACTER_ESCAPES
      #define LBAL_CPP23_NAMED_CHARACTER_ESCAPES 0
    #endif

    #if LBAL_CPP23_STATIC_CALL_OPERATOR
      #undef LBAL_CPP23_STATIC_CALL_OPERATOR
      #define LBAL_CPP23_STATIC_CALL_OPERATOR 0
    #endif
  #endif

  #if (LBAL_cpp_version <= LBAL_CPP23_VERSION)                                 \
      && !__has_extension(c_static_assert)
    //	C++26 features offered as extensions
    #if LBAL_CPP26_DELETED_FUNCTION
      #undef LBAL_CPP26_DELETED_FUNCTION
      #define LBAL_CPP26_DELETED_FUNCTION 0
    #endif

    #if LBAL_CPP26_PACK_INDEXING
      #undef LBAL_CPP26_PACK_INDEXING
      #define LBAL_CPP26_PACK_INDEXING 0
    #endif

    #if LBAL_CPP26_PLACEHOLDER_VARIABLES
      #undef LBAL_CPP26_PLACEHOLDER_VARIABLES
      #define LBAL_CPP26_PLACEHOLDER_VARIABLES 0
    #endif

    #if LBAL_CPP26_STATIC_ASSERT_USER_MESSAGE
      #undef LBAL_CPP26_STATIC_ASSERT_USER_MESSAGE
      #define LBAL_CPP26_STATIC_ASSERT_USER_MESSAGE 0
    #endif

    #if LBAL_CPP26_STRUCTURED_BINDINGS_ATTRIBUTES
      #undef LBAL_CPP26_STRUCTURED_BINDINGS_ATTRIBUTES
      #define LBAL_CPP26_STRUCTURED_BINDINGS_ATTRIBUTES 0
    #endif

    #if LBAL_CPP26_STRUCTURED_BINDINGS_PACK
      #undef LBAL_CPP26_STRUCTURED_BINDINGS_PACK
      #define LBAL_CPP26_STRUCTURED_BINDINGS_PACK 0
    #endif

    #if LBAL_CPP26_VARIADIC_FRIEND
      #undef LBAL_CPP26_VARIADIC_FRIEND
      #define LBAL_CPP26_VARIADIC_FRIEND 0
    #endif
  #endif
#else
  #error                                                                       \
      "lbalClangPostInitialization.hpp was directly included while using the wrong compiler"
#endif
