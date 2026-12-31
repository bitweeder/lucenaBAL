---
paths:
  - "**/CMakeLists.txt"
  - "cmake/**"
  - "CMakePresets.json"
  - "tests/**/*.cmake"
---

# Build, packaging and compiler settings

Configure options: `LBAL_BUILD_DOCS`, `LBAL_BUILD_FALSE_POSITIVE_TESTS` and `LBAL_BUILD_FALSE_NEGATIVE_TESTS` (both off by default; `LBAL_BUILD_ALL_FEATURE_TESTS` turns on both), `LBAL_FALSE_POSITIVE_TEST_STANDARDS` and `LBAL_FALSE_NEGATIVE_TEST_STANDARDS` (default `latest`), `LBAL_FALSE_NEGATIVE_BATCH` (default `ON`), `LBAL_CONFIG_DISABLE_PEDANTIC_WARNINGS` (see `.claude/rules/tests.md`).

`cmake/LucenaBootstrap.cmake` fetches the shared modules before `project()`, because `LucenaFlagDefaults` only works there.

## The library target

- Requires `cxx_std_26`, or `/std:c++latest` for MSVC-style front ends (MSVC and clang-cl), chosen by generator expression in the consuming project. A build that sets `CMAKE_CXX_STANDARD` (or `LUCENA_CXX_STANDARD`) gets that version instead, through lucenaWorkflows’ `lucena_target_cxx_standard`; it has no minimum here, since the headers support C++11. The root `CMakeLists.txt` defaults `CMAKE_CXX_STANDARD` to 26 for its own targets (`lucena_project_defaults(MSVC_LATEST)`), except with MSVC-style front ends, where a newer CMake turns that into `/std:c++23` and MSVC warns (D9025) when the interface’s `/std:c++latest` overrides it. For the same reason, `lucena_fetch_googletest` clears `INTERFACE_COMPILE_FEATURES` on the GoogleTest targets for those front ends: their `cxx_std_17` would otherwise add `/std:c++17` to `lbalTest`.
- Gets `LBAL_TARGET_OS_*` and `LBAL_PACKAGING_API` from `lucena_target_platform` (lucenaWorkflows’ `LucenaTargetPlatform.cmake`, applied by `lucena_install_package(PLATFORM_PREFIX LBAL)`), using `CMAKE_SYSTEM_NAME`: tvOS, watchOS and visionOS report as `LBAL_TARGET_OS_IOS`, and a sysroot containing `simulator` (e.g. `-DCMAKE_OSX_SYSROOT=iphonesimulator`) also sets `LBAL_TARGET_OS_IOS_SIM`. Configuring with `-DLUCENA_TARGET_PLATFORM=EMPTY` sets `LBAL_TARGET_OS_EMPTY` instead, on any host. In the build tree they’re wrapped in `$<BUILD_INTERFACE:…>`, so they aren’t exported; an installed `lucenaBALConfig.cmake` calls the same function on the imported target with the consumer’s own `CMAKE_SYSTEM_NAME` and sysroot. That keeps the install, and the package, the same for every platform: never put anything platform- or compiler-specific into the exported target except as a generator expression. Anything reading the target’s definitions at configure time must unwrap `$<BUILD_INTERFACE:…>`, as `tests/lbalFalseNegative.cmake` does. Non-CMake consumers must define a platform themselves, or `lbalDefinitionTests.hpp` will `#error`.
- Has the include directory `include/` (installed: `${CMAKE_INSTALL_INCLUDEDIR}`), so clients write `<lucenaBAL/lucenaBAL.hpp>`.
- Defines the `LBAL_PACKAGING_*` strings; no header reads them. A consumer that sets the target property `LBAL_PACKAGING_OVERRIDE` gets no product identifier, signature, prefix or description, and defines its own (`lbalTest` does). Defining the same macro twice with different values would warn.

The install tree is the distributable package (`lucena_install_package` in the root `CMakeLists.txt`): the headers (`*.hpp` and `*.inc` only), `lucenaBALConfig.cmake`, its version file (architecture independent), the targets file and `LucenaTargetPlatform.cmake` in `share/lucenaBAL/cmake`, and `LICENSE.md` in `share/doc/lucenaBAL`. `cpack` packs it as `lucenaBAL-<version>.tar.xz` and `.zip`; configure with `-DBUILD_TESTING=OFF` to skip GoogleTest. GoogleTest is fetched with `INSTALL_GTEST` off, so a test build installs, and packs, the same files; the `lbalInstall.FindPackage` test fails if anything else gets installed.

## Compiler settings

Every target that builds code gets the settings of the maintainer’s hand-made Xcode project (`tools/proj/Xcode`, built on Lucena’s shared xcconfigs in `share/Xcode/Configs`, neither in this repository), on every platform and with every generator: `lbalTest`, the examples, the visibility tests, and both feature-test suites. They come from lucenaWorkflows’ `LucenaTargetDefaults` (`lucena_target_defaults`) and `LucenaFlagDefaults`, whose headers list every setting, what isn’t carried over, and why. `tools/proj` is the maintainer’s reference and isn’t edited. What matters here:

- An existing build directory keeps its old optimization flags until it’s configured with `--fresh`.
- `lbalFalseNegativeTest-*` gets no Standard Library hardening (`NO_HARDENING`): its forced tokens come from configure-time `try_compile`s without it, and a forced `HARDENED_*` death test would then pass and report a false negative.
- libc++ doesn’t yet report `__cpp_lib_hardened_*`, so the `HARDENED_*` tokens are `0` there. When it does, the `fast` mode in Release may not check every precondition a probe tests (libc++ checks some only in extensive mode).
- The compile-only probes skip the warning set (`NO_WARNINGS`), since they build with warnings as errors.
- GoogleTest gets none of the settings except the optimization levels.
- `lbalTest` and the examples also get `LUCENA_BASE_OPTIONS` (`-Wall -pedantic`, or `/W4 /utf-8 /Zc:__cplusplus`), from the same module, chosen by front end so that Apple Clang and clang-cl each get the right set.

`cmake/lbalTargets.cmake` adds what’s specific to lucenaBAL:
- `lbalTest`’s precompiled prefix header (`lbalTestConfig.hpp` and `lucenaBAL.hpp`, as `lbalTest-prefix-macOS.hpp` does), with every generator
- its packaging identity

## Xcode project

`cmake --preset xcode` (macOS only) generates `build/xcode/lucenaBAL.xcodeproj`. It behaves like the hand-made project in `tools/proj/Xcode` (see “Compiler settings”), plus an IDE-only `lbalSources` target that lists the repository’s files in the navigator (lucenaWorkflows’ `LucenaIdeSources`). Build and test with the `xcode-debug`, `xcode-release`, `xcode-relwithdebinfo` and `xcode-minsizerel` presets: `cmake --workflow --preset xcode-<config>` configures, builds and tests in one step, or run `cmake --build --preset xcode-<config>` and then `ctest --preset xcode-<config>`. A test preset doesn’t build anything, so running `ctest --preset` on a configuration that hasn’t been built yet reports every executable test as “Not Run” and lbalTest as the `gtest_discover_tests` placeholder `lbalTest_NOT_BUILT`. Under Xcode, `LucenaTargetDefaults` sets `CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE` to `PRE_TEST`, so CTest lists each gtest executable’s tests when it runs rather than after the build: Xcode signs an executable only after its post-build scripts, and Apple silicon kills an unsigned one, which failed the build. The preset sets `CMAKE_OSX_DEPLOYMENT_TARGET` to `macOS.xcconfig`’s 27.2. Nothing else sets it, because a target newer than the build machine makes executables that can’t run there (CI’s runner is macOS 26).

To compare it with the hand-made project, name the target: `xcodebuild -showBuildSettings -project build/xcode/lucenaBAL.xcodeproj -target lbalTest -configuration Debug` against `-project tools/proj/Xcode/lucenaBAL.xcodeproj -target lbalTest-macOS-d -configuration Default`. Without `-target`, `xcodebuild` lists `ALL_BUILD`, CMake’s aggregate target, which has none of these settings.
