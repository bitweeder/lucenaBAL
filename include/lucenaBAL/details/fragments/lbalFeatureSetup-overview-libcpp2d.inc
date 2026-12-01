/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalFeatureSetup-overview-libcpp2d.inc”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

------------------------------------------------------------------------------*/

/**
  @addtogroup lbal_library
  @{
*/

/**
  @name LBAL_LIBCPP2D

  @brief These are all taken from features that have been incorporated into
  the C++2d Draft Standard.

  @ref library_feature_example.cpp

  @{
*/

/**
  @def LBAL_LIBCPP2D_ANY_VIEW
  @brief `any_view`
  @details

  SD-6 equivalent: `__cpp_lib_any_view >= 202611L`. This token will have a value
  of `0` if the proposal described here is not supported.
  - `202611L` [P3411R7](https://wg21.link/P3411R7) `any_view`

  @sa `<ranges>`
*/
#ifndef LBAL_LIBCPP2D_ANY_VIEW
  #define LBAL_LIBCPP2D_ANY_VIEW 0
#endif

/**
  @def LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING
  @brief Better Shifting
  @details

  SD-6 equivalent: `__cpp_lib_bitops >= 202606L`. Note that `__cpp_lib_bitops`
  has multiple values associated with it from a number of different proposals,
  so this token will have the value of the latest supported proposal, or `0` if
  the proposal described here is not supported.
  - `202606L` [P3793R2](https://wg21.link/P3793R2) Better Shifting

  @sa `<bit>` `freestanding`
*/
#ifndef LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING
  #define LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING 0
#endif

/**
  @def LBAL_LIBCPP2D_BITOPS_PERMUTATIONS
  @brief Bit permutations
  @details

  SD-6 equivalent: `__cpp_lib_bitops >= 202607L`. Note that `__cpp_lib_bitops`
  has multiple values associated with it from a number of different proposals,
  so this token will have the value of the latest supported proposal, or `0` if
  the proposal described here is not supported.
  - `202607L` [P3104R6](https://wg21.link/P3104R6) Bit permutations

  @sa `<bit>` `freestanding`
*/
#ifndef LBAL_LIBCPP2D_BITOPS_PERMUTATIONS
  #define LBAL_LIBCPP2D_BITOPS_PERMUTATIONS 0
#endif

/**
  @def LBAL_LIBCPP2D_CLMUL
  @brief Carry-less product: `std::clmul`
  @details

  SD-6 equivalent: `__cpp_lib_clmul >= 202611L`. This token will have a value of
  `0` if the proposal described here is not supported.
  - `202611L` [P3642R8](https://wg21.link/P3642R8) Carry-less product:
  `std::clmul`

  @sa `<numeric>`
*/
#ifndef LBAL_LIBCPP2D_CLMUL
  #define LBAL_LIBCPP2D_CLMUL 0
#endif

/**
  @def LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING
  @brief Revert string support in `std::constant_wrapper`
  @details

  SD-6 equivalent: `__cpp_lib_constant_wrapper >= 202606L`. Note that
  `__cpp_lib_constant_wrapper` has multiple values associated with it from a
  number of different proposals, so this token will have the value of the latest
  supported proposal, or `0` if the proposal described here is not supported.
  - `202606L` [P4206R0](https://wg21.link/P4206R0) Revert string support in
  `std::constant_wrapper`

  @sa `freestanding` `<utility>`
*/
#ifndef LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING
  #define LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING 0
#endif

/**
  @def LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED
  @brief Early adoption of an always-enforced label
  @details

  SD-6 equivalent: `__cpp_lib_contracts >= 202611L`. Note that
  `__cpp_lib_contracts` has multiple values associated with it from a number of
  different proposals, so this token will have the value of the latest supported
  proposal, or `0` if the proposal described here is not supported.
  - `202611L` [P4451R2](https://wg21.link/P4451R2) **PDF** Early Adoption of an
  Always-Enforced Label

  @sa `<contracts>` `freestanding`
*/
#ifndef LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED
  #define LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED 0
#endif

/**
  @def LBAL_LIBCPP2D_DESTROY_AT
  @brief `std::(ranges::)destroy_at` destroys array elements in decreasing index
  order
  @details

  SD-6 equivalent: `__cpp_lib_destroy_at >= 202611L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202611L` [LWG3889](https://wg21.link/LWG3889) `std::(ranges::)destroy_at`
  should destroy array elements in the decreasing index order

  @sa `<memory>`
*/
#ifndef LBAL_LIBCPP2D_DESTROY_AT
  #define LBAL_LIBCPP2D_DESTROY_AT 0
#endif

/**
  @def LBAL_LIBCPP2D_EXPECTED_UEXPECTED
  @brief The unexpected in `std::expected`
  @details

  SD-6 equivalent: `__cpp_lib_expected >= 202606L`. Note that
  `__cpp_lib_expected` has multiple values associated with it from a number of
  different proposals, so this token will have the value of the latest supported
  proposal, or `0` if the proposal described here is not supported.
  - `202606L` [P3798R1](https://wg21.link/P3798R1) The unexpected in
  `std::expected`

  @sa `<expected>`
*/
#ifndef LBAL_LIBCPP2D_EXPECTED_UEXPECTED
  #define LBAL_LIBCPP2D_EXPECTED_UEXPECTED 0
#endif

/**
  @def LBAL_LIBCPP2D_FORMAT_ERROR_CODE
  @brief A formatter for `std::error_code`
  @details

  SD-6 equivalent: `__cpp_lib_format_error_code >= 202606L`. This token will
  have a value of `0` if the proposal described here is not supported.
  - `202606L` [LWG4605](https://wg21.link/LWG4605) Feature test macro for
  `error_code` formatting
  - `202606L` [P3395R6](https://wg21.link/P3395R6) Fix encoding issues and add a
  formatter for std::error_code

  @sa `<system_error>`
*/
#ifndef LBAL_LIBCPP2D_FORMAT_ERROR_CODE
  #define LBAL_LIBCPP2D_FORMAT_ERROR_CODE 0
#endif

/**
  @def LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES
  @brief Hazard Pointer Batches
  @details

  SD-6 equivalent: `__cpp_lib_hazard_pointer >= 202606L`. Note that
  `__cpp_lib_hazard_pointer` has multiple values associated with it from a
  number of different proposals, so this token will have the value of the latest
  supported proposal, or `0` if the proposal described here is not supported.
  - `202606L` [P3428R4](https://wg21.link/P3428R4) **PDF** Hazard Pointer
  Batches

  @sa `<hazard_pointer>`
*/
#ifndef LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES
  #define LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES 0
#endif

/**
  @def LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION
  @brief Hazard pointer synchronous reclamation
  @details

  SD-6 equivalent: `__cpp_lib_hazard_pointer >= 202611L`. Note that
  `__cpp_lib_hazard_pointer` has multiple values associated with it from a
  number of different proposals, so this token will have the value of the latest
  supported proposal, or `0` if the proposal described here is not supported.
  - `202611L` [P3427R9](https://wg21.link/P3427R9) **PDF** Hazard Pointer
  Synchronous Reclamation

  @sa `<hazard_pointer>`
*/
#ifndef LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION
  #define LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION 0
#endif

/**
  @def LBAL_LIBCPP2D_MAP_LOOKUP
  @brief Better Lookups for `map`, `unordered_map`, and `flat_map`
  @details

  SD-6 equivalent: `__cpp_lib_map_lookup >= 202606L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202606L` [P3091R6](https://wg21.link/P3091R6) Better Lookups for `map`,
  `unordered_map`, and `flat_map`

  @sa `<flat_map>` `<map>` `<unordered_map>`
*/
#ifndef LBAL_LIBCPP2D_MAP_LOOKUP
  #define LBAL_LIBCPP2D_MAP_LOOKUP 0
#endif

/**
  @def LBAL_LIBCPP2D_MDSPAN_COPY
  @brief Copy and fill for `mdspan`
  @details

  SD-6 equivalent: `__cpp_lib_mdspan_copy >= 202606L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202606L` [P3242R4](https://wg21.link/P3242R4) Copy and fill for `mdspan`

  @sa `<mdspan>`
*/
#ifndef LBAL_LIBCPP2D_MDSPAN_COPY
  #define LBAL_LIBCPP2D_MDSPAN_COPY 0
#endif

/**
  @def LBAL_LIBCPP2D_OPTIONAL_GET
  @brief `get()`ing the pointer from `std::optional`
  @details

  SD-6 equivalent: `__cpp_lib_optional >= 202611L`. Note that
  `__cpp_lib_optional` has multiple values associated with it from a number of
  different proposals, so this token will have the value of the latest supported
  proposal, or `0` if the proposal described here is not supported.
  - `202611L` [P4189R0](https://wg21.link/P4189R0) get()ing the pointer from
  optional

  @sa `<optional>`
*/
#ifndef LBAL_LIBCPP2D_OPTIONAL_GET
  #define LBAL_LIBCPP2D_OPTIONAL_GET 0
#endif

/**
  @def LBAL_LIBCPP2D_POINTER_TAG_PAIR
  @brief `constexpr` pointer tagging
  @details

  SD-6 equivalent: `__cpp_lib_pointer_tag_pair >= 202606L`. This token will have
  a value of `0` if the proposal described here is not supported.
  - `202606L` [P3125R6](https://wg21.link/P3125R6) `constexpr` pointer tagging

  @sa `<memory>`
*/
#ifndef LBAL_LIBCPP2D_POINTER_TAG_PAIR
  #define LBAL_LIBCPP2D_POINTER_TAG_PAIR 0
#endif

/**
  @def LBAL_LIBCPP2D_RANGES_SLICE
  @brief `views::slice`
  @details

  SD-6 equivalent: `__cpp_lib_ranges_slice >= 202611L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202611L` [P3216R6](https://wg21.link/P3216R6) `views::slice`

  @sa `<ranges>`
*/
#ifndef LBAL_LIBCPP2D_RANGES_SLICE
  #define LBAL_LIBCPP2D_RANGES_SLICE 0
#endif

/**
  @def LBAL_LIBCPP2D_SIMD_BITOPS
  @brief `std::simd` overloads for `bit` permutations
  @details

  SD-6 equivalent: `__cpp_lib_simd_bitops >= 202607L`. Note that
  `__cpp_lib_simd_bitops` has multiple values associated with it from a number
  of different proposals, so this token will have the value of the latest
  supported proposal, or `0` if the proposal described here is not supported.
  - `202607L` [P3772R2](https://wg21.link/P3772R2) `std::simd` overloads for
  `bit` permutations

  @sa `<simd>`
*/
#ifndef LBAL_LIBCPP2D_SIMD_BITOPS
  #define LBAL_LIBCPP2D_SIMD_BITOPS 0
#endif

/**
  @def LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING
  @brief Better Shifting
  @details

  SD-6 equivalent: `__cpp_lib_simd_bitops >= 202606L`. Note that
  `__cpp_lib_simd_bitops` has multiple values associated with it from a number
  of different proposals, so this token will have the value of the latest
  supported proposal, or `0` if the proposal described here is not supported.
  - `202606L` [P3793R2](https://wg21.link/P3793R2) Better Shifting

  @sa `<simd>`
*/
#ifndef LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING
  #define LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING 0
#endif

/**
  @def LBAL_LIBCPP2D_SIMD_CLMUL
  @brief `std::simd` overloads for carry-less product
  @details

  SD-6 equivalent: `__cpp_lib_simd_clmul >= 202611L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202611L` [P3642R8](https://wg21.link/P3642R8) Carry-less product:
  `std::clmul`

  @sa `<simd>`
*/
#ifndef LBAL_LIBCPP2D_SIMD_CLMUL
  #define LBAL_LIBCPP2D_SIMD_CLMUL 0
#endif

/**
  @def LBAL_LIBCPP2D_SIMD_IOTA
  @brief Add an `iota` object for `simd` (and more)
  @details

  SD-6 equivalent: `__cpp_lib_simd >= 202606L`. Note that `__cpp_lib_simd` has
  multiple values associated with it from a number of different proposals, so
  this token will have the value of the latest supported proposal, or `0` if the
  proposal described here is not supported.
  - `202606L` [P3319R6](https://wg21.link/P3319R6) **PDF** Add an `iota` object
  for `simd` (and more)

  @sa `<simd>`
*/
#ifndef LBAL_LIBCPP2D_SIMD_IOTA
  #define LBAL_LIBCPP2D_SIMD_IOTA 0
#endif

/**
  @def LBAL_LIBCPP2D_STRUCTURAL_TYPES
  @brief Pragmatic approach to standard structural types
  @details

  SD-6 equivalent: `__cpp_lib_structural_types >= 202611L`. This token will have
  a value of `0` if the proposal described here is not supported.
  - `202611L` [P3861R1](https://wg21.link/P3861R1) **PDF** Pragmatic approach to
  standard structural types

  @sa `<optional>` `<span>` `<string_view>` `<tuple>` `<variant>`
*/
#ifndef LBAL_LIBCPP2D_STRUCTURAL_TYPES
  #define LBAL_LIBCPP2D_STRUCTURAL_TYPES 0
#endif

/**
  @def LBAL_LIBCPP2D_THREAD_ATTRIBUTES
  @brief Thread attributes
  @details

  SD-6 equivalent: `__cpp_lib_thread_attributes >= 202606L`. This token will
  have a value of `0` if the proposal described here is not supported.
  - `202606L` [P2019R9](https://wg21.link/P2019R9) **PDF** Thread attributes

  @sa `<thread>`
*/
#ifndef LBAL_LIBCPP2D_THREAD_ATTRIBUTES
  #define LBAL_LIBCPP2D_THREAD_ATTRIBUTES 0
#endif

/**
  @def LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT
  @brief Fix the default floating-point representation in `std::format`
  @details

  SD-6 equivalent: `__cpp_lib_to_chars >= 202606L`. Note that
  `__cpp_lib_to_chars` has multiple values associated with it from a number of
  different proposals, so this token will have the value of the latest supported
  proposal, or `0` if the proposal described here is not supported.
  - `202606L` [P3505R4](https://wg21.link/P3505R4) Fix the default
  floating-point representation in `std::format`

  @sa `<charconv>`
*/
#ifndef LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT
  #define LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT 0
#endif

/**
  @def LBAL_LIBCPP2D_VIEW_INTERFACE
  @brief `view_interface::at()`
  @details

  SD-6 equivalent: `__cpp_lib_view_interface >= 202606L`. This token will have a
  value of `0` if the proposal described here is not supported.
  - `202606L` [P3052R2](https://wg21.link/P3052R2) `view_interface::at()`

  @sa `<ranges>`
*/
#ifndef LBAL_LIBCPP2D_VIEW_INTERFACE
  #define LBAL_LIBCPP2D_VIEW_INTERFACE 0
#endif

///	@}	LBAL_LIBCPP2D

///	@}	lbal_library
