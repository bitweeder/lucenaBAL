/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalClangInitialization.hpp”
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
//	Implement some cross-platform `#pragma` handling

  #define LBAL_DIAGNOSTIC_DISABLE_UNKNOWN_PRAGMAS                              \
    _Pragma("clang diagnostic ignored \"-Wunknown-pragmas\"")

  #define LBAL_DIAGNOSTIC_DISABLE_DEPRECATION                                  \
    _Pragma("clang diagnostic ignored \"-Wdeprecated-declarations\"")

  #define LBAL_DIAGNOSTIC_PUSH _Pragma("clang diagnostic push")
  #define LBAL_DIAGNOSTIC_POP _Pragma("clang diagnostic pop")

  #define LBAL_PRAGMA(LBAL_PRAGMA_pragma) _Pragma(#LBAL_PRAGMA_pragma)

  //	Implement a cross-platform `#warning` substitute
  #define LBAL_CPP_WARNING(LBAL_CPP_WARNING_message)                           \
    LBAL_DIAGNOSTIC_PUSH                                                       \
    LBAL_DIAGNOSTIC_DISABLE_UNKNOWN_PRAGMAS                                    \
    LBAL_PRAGMA(GCC warning LBAL_CPP_WARNING_message)                          \
    LBAL_DIAGNOSTIC_POP

  //	Identify processor and characteristics.
  //	Note that AMD64 and x86_64 both trigger each other’s identifiers. We
  //	simply refer to all of them as LBAL_TARGET_CPU_X86_64.
  #if __x86_64__ or __amd64__
    #define LBAL_TARGET_CPU_X86_64 1
    #define LBAL_TARGET_CPU_FAMILY_X86 1
  #elif __i386__
    #define LBAL_TARGET_CPU_X86 1
    #define LBAL_TARGET_CPU_FAMILY_X86 1
  #elif __aarch64__
    #define LBAL_TARGET_CPU_ARM_64 1
    #define LBAL_TARGET_CPU_FAMILY_ARM 1
  #elif __arm__
    #define LBAL_TARGET_CPU_ARM 1
    #define LBAL_TARGET_CPU_FAMILY_ARM 1
  #else
    #error "Processor unknown. Update lbalCompilerSetup.hpp."
  #endif

  #if __LITTLE_ENDIAN__
    #define LBAL_TARGET_RT_LITTLE_ENDIAN 1
  #elif __BIG_ENDIAN__
    #define LBAL_TARGET_RT_BIG_ENDIAN 1
  #endif

  //	64-bit Windows doesn’t define `__LP64__`, because its `long` has 32 bits.
  #if __SIZEOF_POINTER__ == 8
    #define LBAL_TARGET_RT_64_BIT 1
  #else
    #define LBAL_TARGET_RT_32_BIT 1
  #endif

  #if __SIZEOF_DOUBLE__ > __SIZEOF_FLOAT__
    #define LBAL_TYPE_DOUBLE_GT_FLOAT 1
  #endif

  #if __SIZEOF_LONG_DOUBLE__ > __SIZEOF_DOUBLE__
    #define LBAL_TYPE_LONG_DOUBLE_GT_DOUBLE 1
  #endif

  //	Identify vector instruction sets, if any.
  #ifdef __SSE__
    #define LBAL_TARGET_VEC_SSE 1
  #endif

  #ifdef __SSE2__
    #define LBAL_TARGET_VEC_SSE2 1
  #endif

  #ifdef __SSE3__
    #define LBAL_TARGET_VEC_SSE3 1
  #endif

  #ifdef __SSE4_1__
    #define LBAL_TARGET_VEC_SSE41 1
  #endif

  #ifdef __SSE4_2__
    #define LBAL_TARGET_VEC_SSE42 1
  #endif

  #ifdef __AVX__
    #define LBAL_TARGET_VEC_AVX 1
  #endif

  #ifdef __AVX2__
    #define LBAL_TARGET_VEC_AVX2 1
  #endif

  //	Identify executable file fromat
  #if defined(__ELF__)
    #define LBAL_TARGET_RT_ELF 1
  #elif defined(_WIN32)
    #define LBAL_TARGET_RT_COFF 1
  #elif defined(__MACH__)
    #define LBAL_TARGET_RT_MACHO 1
  #elif defined(__wasm__)
    #define LBAL_TARGET_RT_WASM 1
  #else
    #error "Unknown executable file format"
  #endif

  #if __SIZEOF_LONG_LONG__ == 8
    #define LBAL_TYPE_HAS_INT64 1
  #endif

  #if __SIZEOF_INT128__ == 16
    #define LBAL_TYPE_HAS_INT128 1
  #endif

  #define LBAL_TYPE_EXACT_WIDTH_INTEGERS 1

  //	This depends on the target and on `-fshort-wchar`, not on the compiler.
  #if __SIZEOF_WCHAR_T__ == 2
    #define LBAL_TYPE_WCHAR_T_IS_16_BITS 1
  #endif

  //	C99 features

  //	SEEME - bitweeder
  //	Apparently, `__STDC_VERSION__` only gets set if we’re using the C
  //	compiler, so this test doesn’t work. Since we’re requiring C++11 or
  //	greater, we assume the following C99 features are available.
  #define LBAL_C99_PREPROCESSOR 1

  //	C++11 features

  //	SEEME - bitweeder
  //	There is no `LBAL_cpp_version` check since this can be conditionally
  //	disabled. We explicitly disable this if we don’t get a hit on the SD-6
  //	macro, as otherwise there’s no way to detect it—in particular, there is
  //	no `__has_extension()` value that can detect it.
  #if (__cpp_threadsafe_static_init >= 200806L)
    #define LBAL_CPP11_THREADSAFE_STATIC_INIT __cpp_threadsafe_static_init
  #else
    #define LBAL_CPP11_THREADSAFE_STATIC_INIT 0
  #endif

  //	C++14 features

  //	As of vanilla clang 8, this is disabled by default in order to avoid
  //	ABI-breaking changes. It’s unclear when it will be enabled by default (it
  //  has not been re-enabled by default as of clang 18).
  //
  //	SEEME - bitweeder
  //	This explicit test is here for documentation, but could actually be
  //	dropped as the common test will serve just as well.
  #if (__cpp_sized_deallocation >= 201309L)
    #define LBAL_CPP14_SIZED_DEALLOCATION __cpp_sized_deallocation
  #else
    #define LBAL_CPP14_SIZED_DEALLOCATION 0
  #endif

  //	C++17 features

  //	As of vanilla clang 8, this is disabled by default in order to avoid
  //  breaking code which was previously legal but is now malformed (thereby
  //  perpetuating the defect for over a decade in order to support a few
  //  months worth of bad code). To enable the DR fix, it is necessary to pass
  //  in `-frelaxed-template-template-args` to the compiler.
  //
  //	SEEME - bitweeder
  //	This explicit test is here for documentation, but could actually be
  //	dropped as the common test will serve just as well.
  #if (__cpp_template_template_args >= 201611L)
    #define LBAL_CPP17_TEMPLATE_TEMPLATE_ARGS __cpp_template_template_args
  #else
    #define LBAL_CPP17_TEMPLATE_TEMPLATE_ARGS 0
  #endif

  //	C++20 features

  //	clang has supported SD-6 macros since 3.4, so we can generally rely on
  //	those for feature detection. Ironically, there is no way to detect this
  //	support.
  #define LBAL_CPP20_INTEGRATING_OUR_FEATURE_TEST_MACROS 1L

  // Newer `clang`s support this, including for `float`-type arguments, but
  // there is no “partial support” value to qualify their “experimental”
  // support. Specifically, in the case of the `clang`s, reference-type
  // template arguments referring to instantiation-dependent objects and
  // subobjects (declared inside a template, but neither type- nor
  // value-dependent) are not yet fully supported. Since `float` types are
  // useful on their own, we provide a proxy to detect support.
  #if !(__cpp_nontype_template_args >= 201911L)                                \
      && __has_extension(cxx_generalized_nttp)
    #undef LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS
    #define LBAL_CPP20_NONTYPE_TEMPLATE_ARGS_FLOATS 1
  #endif

  //	Like MSVC, clang targeting the MSVC ABI (clang-cl) ignores
  //	`[[no_unique_address]]` and honours `[[msvc::no_unique_address]]`,
  //	which it only reports for those targets.
  #if defined(_MSC_VER) && __has_cpp_attribute(msvc::no_unique_address)
    #define LBAL_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
  #endif

  //	intrinsic functions
  #define LBAL_HINT_likely(LBAL_expr_) __builtin_expect(LBAL_expr_, true)
  #define LBAL_HINT_unlikely(LBAL_expr_) __builtin_expect(LBAL_expr_, false)

  //	Symbol visibility macros
  #if defined(_WIN32)
    //	SEEME - bitweeder
    //	Clang targeting Windows (clang-cl, or the MinGW targets) produces COFF
    //	objects, which have no symbol visibility: exports come from
    //	`__declspec(dllexport)` and imports from `__declspec(dllimport)`, as
    //	with MSVC. These mirror `lbalMSVCInitialization.hpp`; the visibility
    //	attributes below would leave a DLL exporting nothing.
    #define LBAL_VIS_HIDDEN

    #define LBAL_VIS_ENUM

    #define LBAL_VIS_CLASS_TEMPLATE

    #define LBAL_VIS_CLASS_EXPORT __declspec(dllexport)
    #define LBAL_VIS_CLASS_IMPORT __declspec(dllimport)

    //	SEEME (claude) For MinGW, unlike the MSVC ABI, clang follows GCC and
    //	ignores `dllexport` on an explicit instantiation that follows an
    //	`extern template` declaration, with a warning, so the declaration has
    //	to carry the export. libc++ does the same.
    #if defined(_MSC_VER)
      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_EXPORT
      #define LBAL_VIS_CLASS_TEMPLATE_INSTANTIATION_EXPORT __declspec(dllexport)
    #else
      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_EXPORT __declspec(dllexport)
      #define LBAL_VIS_CLASS_TEMPLATE_INSTANTIATION_EXPORT
    #endif

    #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_IMPORT __declspec(dllimport)
    #define LBAL_VIS_CLASS_TEMPLATE_INSTANTIATION_IMPORT

    #define LBAL_VIS_MEMBER_CLASS_TEMPLATE

    #define LBAL_VIS_MEMBER_FUNCTION_TEMPLATE

    #define LBAL_VIS_FUNC_EXPORT __declspec(dllexport)
    #define LBAL_VIS_FUNC_IMPORT __declspec(dllimport)

    //	MinGW has no `__forceinline` keyword unless its headers define it.
    #if defined(_MSC_VER)
      #define LBAL_VIS_INLINE_FUNC __forceinline
      #define LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC __forceinline
    #else
      #define LBAL_VIS_INLINE_FUNC inline __attribute__((__always_inline__))
      #define LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC                             \
        inline __attribute__((__always_inline__))
    #endif

    //	Undecorated on import so a client can define its own replacement; see
    //	`LBAL_VIS_OVERLOADABLE_FUNC_IMPORT` in `lbalFeatureSetup.hpp`.
    #define LBAL_VIS_OVERLOADABLE_FUNC_EXPORT __declspec(dllexport)
    #define LBAL_VIS_OVERLOADABLE_FUNC_IMPORT

    #define LBAL_VIS_EXTERN_EXPORT __declspec(dllexport)
    #define LBAL_VIS_EXTERN_IMPORT __declspec(dllimport)

    #define LBAL_VIS_EXCEPTION_EXPORT __declspec(dllexport)
    #define LBAL_VIS_EXCEPTION_IMPORT __declspec(dllimport)

    //	`__declspec(empty_bases)` is an MSVC-ABI layout feature.
    #if defined(_MSC_VER)
      #define LBAL_CLASS_FORCE_EBCO __declspec(empty_bases)
    #endif

    #define LBAL_FUNC_CALL_C(LBAL_func_name_) __cdecl LBAL_func_name_
    #define LBAL_FUNC_CALL_STD(LBAL_func_name_) __stdcall LBAL_func_name_
    #define LBAL_FUNC_CALLBACK_C(LBAL_func_name_) (__cdecl * LBAL_func_name_)
    #define LBAL_FUNC_CALLBACK_STD(LBAL_func_name_)                            \
      (__stdcall * LBAL_func_name_)
  #else
    #define LBAL_VIS_HIDDEN __attribute__((__visibility__("hidden")))

    #define LBAL_VIS_CLASS_EXPORT __attribute__((__visibility__("default")))
    #define LBAL_VIS_CLASS_IMPORT __attribute__((__visibility__("default")))

    #if __has_attribute(__type_visibility__)
      #define LBAL_VIS_ENUM __attribute__((__type_visibility__("default")))

      #define LBAL_VIS_CLASS_TEMPLATE                                          \
        __attribute__((__type_visibility__("default")))

      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_EXPORT                            \
        __attribute__((__visibility__("default")))
      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_IMPORT                            \
        __attribute__((__visibility__("default")))
    #else
      #define LBAL_VIS_ENUM

      #define LBAL_VIS_CLASS_TEMPLATE __attribute__((__visibility__("default")))

      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_EXPORT
      #define LBAL_VIS_EXTERN_CLASS_TEMPLATE_IMPORT
    #endif

    #define LBAL_VIS_CLASS_TEMPLATE_INSTANTIATION_EXPORT
    #define LBAL_VIS_CLASS_TEMPLATE_INSTANTIATION_IMPORT

    #define LBAL_VIS_MEMBER_CLASS_TEMPLATE                                     \
      __attribute__((__visibility__("hidden")))

    #define LBAL_VIS_MEMBER_FUNCTION_TEMPLATE                                  \
      inline __attribute__((__visibility__("hidden")))
  //	SEEME - bitweeder
  //	The “inline” declaration is extraneous, but required due to a clang
  //	defect: hidden visibility on a member function template is ignored when
  //	its class template is explicitly instantiated with default visibility
  //	(llvm/llvm-project#31462, formerly PR32114). Still present in Clang 23.

    #define LBAL_VIS_FUNC_EXPORT __attribute__((__visibility__("default")))
    #define LBAL_VIS_FUNC_IMPORT __attribute__((__visibility__("default")))

  //	SEEME - bitweeder
  //	The first definition is a fallback if it turns out I’ve misunderstood the
  //	requirements on general inline functions.
  //	#define LBAL_VIS_INLINE_FUNC LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC
    #define LBAL_VIS_INLINE_FUNC                                               \
      inline __attribute__((__visibility__("hidden")))

    //	SEEME - bitweeder
    //	Using the internal_linkage attribute is equivalent to using the static
    //	keyword in C, and is semantically preferrable to inlining. However, what
    //	we -really- want is be able to strip this down to just LBAL_VIS_HIDDEN,
    //	but this requires linker support we don’t have, yet. See
    //	<http://lists.llvm.org/pipermail/cfe-dev/2018-July/058450.html> and
    //	<https://reviews.llvm.org/D49240?id=155185> for details.
    #if __has_attribute(internal_linkage)
      #define LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC                             \
        inline __attribute__((__visibility__("hidden"), internal_linkage))
    #else
      #define LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC                             \
        inline __attribute__((__visibility__("hidden"), __always_inline__))
    #endif

    #define LBAL_VIS_OVERLOADABLE_FUNC_EXPORT                                  \
      __attribute__((__visibility__("default")))
    #define LBAL_VIS_OVERLOADABLE_FUNC_IMPORT                                  \
      __attribute__((__visibility__("default")))

    #define LBAL_VIS_EXTERN_EXPORT
    #define LBAL_VIS_EXTERN_IMPORT

    #define LBAL_VIS_EXCEPTION_EXPORT __attribute__((__visibility__("default")))
    #define LBAL_VIS_EXCEPTION_IMPORT __attribute__((__visibility__("default")))

    #define LBAL_FUNC_CALL_C(LBAL_func_name_) LBAL_func_name_
    #define LBAL_FUNC_CALL_STD(LBAL_func_name_) LBAL_func_name_
    #define LBAL_FUNC_CALLBACK_C(LBAL_func_name_) (*LBAL_func_name_)
    #define LBAL_FUNC_CALLBACK_STD(LBAL_func_name_) (*LBAL_func_name_)
  #endif
#else
  #error                                                                       \
      "lbalClangInitialization.hpp was directly included while using the wrong compiler"
#endif
