/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalFeatureTest”
  Copyright © 2015-2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

------------------------------------------------------------------------------*/

//	lbal
#include <lucenaBAL/lucenaBAL.hpp>

//  gtest
#include <gtest/gtest.h>

//	std
#include <cstring>
#include <iostream>

/*------------------------------------------------------------------------------
  Declarations
*/

#define LBAL_DIAGNOSTIC_LOG_ALL_STATUS false
#define LBAL_DIAGNOSTIC_LOG_ALL_UNSUPPORTED true

#if LBAL_DIAGNOSTIC_LOG_ALL_STATUS
  #define LBAL_DIAGNOSTIC_LOG_SUPPORTED(LBAL_DIAGNOSTIC_feature_)              \
    std::cerr << LBAL_DIAGNOSTIC_feature_ " is supported" << std::endl;
#else
  #define LBAL_DIAGNOSTIC_LOG_SUPPORTED(LBAL_DIAGNOSTIC_feature_)
#endif

#if LBAL_DIAGNOSTIC_LOG_ALL_STATUS || LBAL_DIAGNOSTIC_LOG_ALL_UNSUPPORTED
  #define LBAL_DIAGNOSTIC_LOG_UNSUPPORTED(LBAL_DIAGNOSTIC_feature_)            \
    std::cerr << LBAL_DIAGNOSTIC_feature_ " is UNSUPPORTED" << std::endl;
#elif
  #define LBAL_DIAGNOSTIC_LOG_UNSUPPORTED(LBAL_DIAGNOSTIC_feature_)
#endif

#if LBAL_CPP17_IF_CONSTEXPR
  #define LBAL_IF_CONSTEXPR if constexpr
#else
  #define LBAL_IF_CONSTEXPR if
#endif

#define LBAL_DIAGNOSTIC_TEST(LBAL_DIAGNOSTIC_feature_)                         \
  do {                                                                         \
    LBAL_IF_CONSTEXPR (0 == LBAL_DIAGNOSTIC_feature_) {                        \
      LBAL_DIAGNOSTIC_LOG_UNSUPPORTED(#LBAL_DIAGNOSTIC_feature_)               \
    } else {                                                                   \
      LBAL_DIAGNOSTIC_LOG_SUPPORTED(#LBAL_DIAGNOSTIC_feature_)                 \
    }                                                                          \
  } while (false)

using namespace LBAL_;

/*------------------------------------------------------------------------------
  `LBAL_NO_UNIQUE_ADDRESS` always compiles; where it has an effect, an empty
  member takes up no space.
*/

namespace lbal_test {

struct Empty { };

struct Packed {
  int value;
  LBAL_NO_UNIQUE_ADDRESS Empty empty;
};

#if LBAL_CPP20_ATTRIBUTE_NO_UNIQUE_ADDRESS                                     \
    || (defined(_MSC_VER) && (_MSC_VER >= 1929))
static_assert(sizeof(Packed) == sizeof(int));
#endif

}  // namespace lbal_test

/*------------------------------------------------------------------------------
  Exactly one address size is reported, and it’s the size of a pointer.
*/

static_assert(
    (LBAL_TARGET_RT_32_BIT ? 1 : 0) + (LBAL_TARGET_RT_64_BIT ? 1 : 0) == 1,
    "exactly one of LBAL_TARGET_RT_32_BIT and _64_BIT must be set"
);

static_assert(
    sizeof(void*) == (LBAL_TARGET_RT_64_BIT ? 8 : 4),
    "LBAL_TARGET_RT_64_BIT must match the size of a pointer"
);

/*------------------------------------------------------------------------------
  Exactly one byte order is reported, and it’s the one the target uses.
*/

static_assert(
    (LBAL_TARGET_RT_LITTLE_ENDIAN ? 1 : 0) + (LBAL_TARGET_RT_BIG_ENDIAN ? 1 : 0)
        == 1,
    "exactly one of LBAL_TARGET_RT_LITTLE_ENDIAN and _BIG_ENDIAN must be set"
);

GTEST_TEST(lbalTest, ByteOrder) {
  const unsigned int one = 1;
  unsigned char first_byte = 0;

  std::memcpy(&first_byte, &one, 1);

  EXPECT_EQ(first_byte == 1, LBAL_TARGET_RT_LITTLE_ENDIAN != 0);
  EXPECT_EQ(first_byte == 0, LBAL_TARGET_RT_BIG_ENDIAN != 0);
}

/*------------------------------------------------------------------------------
  `wchar_t` is reported as the size it really is.
*/

static_assert(
    sizeof(wchar_t) == (LBAL_TYPE_WCHAR_T_IS_16_BITS ? 2 : 4),
    "LBAL_TYPE_WCHAR_T_IS_16_BITS must match the size of wchar_t"
);

/*------------------------------------------------------------------------------
 */

GTEST_TEST(lbalTest, Validation) {
  /*
    Report the results of the various feature tests; depending on your IDE, you
    may not even need to explicitly compile to see the test results.
  */

#include "fragments/lbalFeatureTest-cpp03.inc"
#include "fragments/lbalFeatureTest-cpp11.inc"
#include "fragments/lbalFeatureTest-cpp14.inc"
#include "fragments/lbalFeatureTest-cpp17.inc"
#include "fragments/lbalFeatureTest-cpp20.inc"
#include "fragments/lbalFeatureTest-cpp23.inc"
#include "fragments/lbalFeatureTest-cpp26.inc"
#include "fragments/lbalFeatureTest-cpp2d.inc"
#include "fragments/lbalFeatureTest-libcpp14.inc"
#include "fragments/lbalFeatureTest-libcpp17.inc"
#include "fragments/lbalFeatureTest-libcpp20.inc"
#include "fragments/lbalFeatureTest-libcpp23.inc"
#include "fragments/lbalFeatureTest-libcpp26.inc"
#include "fragments/lbalFeatureTest-libcpp2d.inc"

  EXPECT_TRUE(true);
}

#undef LBAL_IF_CONSTEXPR
