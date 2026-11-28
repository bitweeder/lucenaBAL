/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “platform_example.cpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Platform and target properties: the OS and its APIs (`LBAL_TARGET_OS_*`,
  `LBAL_TARGET_API_*`), byte order (`LBAL_TARGET_RT_*`), native types
  (`LBAL_TYPE_*`), platform features (`LBAL_FEATURE_*`) and SIMD instruction
  sets (`LBAL_TARGET_VEC_*`). Each section has a portable fallback.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//	std
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

//! [os-api]
//	lucenaBAL never includes `<windows.h>` or configures it; that’s up to the
//	client, ideally in its build flags so every translation unit agrees.
#if LBAL_TARGET_API_WIN32 || LBAL_TARGET_API_WIN64
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #ifndef NOMINMAX
    #define NOMINMAX
  #endif
  #include <windows.h>
#elif LBAL_TARGET_API_POSIX
  #include <unistd.h>
#endif

inline unsigned long
process_id() {
#if LBAL_TARGET_API_WIN32 || LBAL_TARGET_API_WIN64
  return static_cast<unsigned long>(GetCurrentProcessId());
#elif LBAL_TARGET_API_POSIX
  return static_cast<unsigned long>(getpid());
#else
  return 0;
#endif
}

//! [os-api]

//! [byte-order]
#if LBAL_LIBCPP23_BYTESWAP
  #include <bit>
#endif

inline std::uint32_t
swap_bytes(std::uint32_t value) {
#if LBAL_LIBCPP23_BYTESWAP
  return std::byteswap(value);
#else
  return ((value & 0x0000'00FFu) << 24)
       | ((value & 0x0000'FF00u) << 8)
       | ((value & 0x00FF'0000u) >> 8)
       | ((value & 0xFF00'0000u) >> 24);
#endif
}

//	Read a big-endian (network order) 32-bit value from a byte buffer.
inline std::uint32_t
read_big_endian(const unsigned char* bytes) {
  std::uint32_t value;
  std::memcpy(&value, bytes, sizeof(value));

#if LBAL_TARGET_RT_LITTLE_ENDIAN
  value = swap_bytes(value);
#endif

  return value;
}

//! [byte-order]

//! [native-types]
//	The high 64 bits of a 64 × 64-bit product.
inline std::uint64_t
multiply_high(std::uint64_t a, std::uint64_t b) {
#if LBAL_TYPE_HAS_INT128
  return static_cast<std::uint64_t>(
      (static_cast<__uint128_t>(a) * static_cast<__uint128_t>(b)) >> 64
  );
#else
  std::uint64_t a_lo = a & 0xFFFF'FFFFu, a_hi = a >> 32;
  std::uint64_t b_lo = b & 0xFFFF'FFFFu, b_hi = b >> 32;
  std::uint64_t lo_lo = a_lo * b_lo, hi_lo = a_hi * b_lo;
  std::uint64_t lo_hi = a_lo * b_hi, hi_hi = a_hi * b_hi;
  std::uint64_t middle = (lo_lo >> 32) + (hi_lo & 0xFFFF'FFFFu) + lo_hi;

  return hi_hi + (hi_lo >> 32) + (middle >> 32);
#endif
}

//	File names in the platform’s native encoding.
#if LBAL_FEATURE_UTF16_FILE_SYSTEM
using native_path = std::wstring;
#else
using native_path = std::string;
#endif
//! [native-types]

//! [simd]
#if LBAL_TARGET_VEC_SSE2
  #include <emmintrin.h>
#endif

//	Add two arrays of four 32-bit integers.
inline void
add4(const std::int32_t* a, const std::int32_t* b, std::int32_t* out) {
#if LBAL_TARGET_VEC_SSE2
  __m128i sum = _mm_add_epi32(
      _mm_loadu_si128(reinterpret_cast<const __m128i*>(a)),
      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b))
  );
  _mm_storeu_si128(reinterpret_cast<__m128i*>(out), sum);
#else
  for (int i = 0; i < 4; ++i) {
    out[i] = a[i] + b[i];
  }
#endif
}

//! [simd]

int
main() {
  const unsigned char bytes[] = {0x12, 0x34, 0x56, 0x78};
  const std::int32_t a[] = {1, 2, 3, 4}, b[] = {10, 20, 30, 40};
  std::int32_t sum[4] = {};

  add4(a, b, sum);

  bool ok = (read_big_endian(bytes) == 0x1234'5678u);
  ok = ok && (multiply_high(0xFFFF'FFFF'FFFF'FFFFull, 2) == 1);
  ok = ok && (sum[0] == 11) && (sum[3] == 44);

  native_path name;
  static_cast<void>(name);

  std::printf("Process %lu: %s\n", process_id(), ok ? "ok" : "FAILED");

  return ok ? 0 : 1;
}
