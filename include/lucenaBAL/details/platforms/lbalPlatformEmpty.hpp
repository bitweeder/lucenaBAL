/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalPlatformEmpty.hpp”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  See `lbalFeatureSetup.hpp` for descriptions of the various tokens.

------------------------------------------------------------------------------*/

#pragma once

//	lbal
#include <lucenaBAL/lbalConfig.hpp>

/*------------------------------------------------------------------------------
  Empty Platform

  This is a placeholder which can be built on any host. No LBAL_TARGET_API_xxx
  token is set, since a client can’t assume that any platform API is available.
  What remains are facts about the host’s compiler and Standard Library that
  the other platform headers would otherwise have provided.
*/

//	This duplicates the test performed to include this file in the first place.
#if LBAL_TARGET_OS_EMPTY
  #if defined(_WIN64)
    #define LBAL_TARGET_RT_64_BIT 1
    #define LBAL_FEATURE_UTF16_FILE_SYSTEM 1
  #elif defined(_WIN32)
    #define LBAL_TARGET_RT_32_BIT 1
    #define LBAL_FEATURE_UTF16_FILE_SYSTEM 1
  #endif

  #define LBAL_NAME_TARGET_OS u8"Empty"
#else
  #error "lbalPlatformEmpty.hpp was directly included by a non-Empty platform"
#endif
