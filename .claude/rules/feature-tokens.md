---
paths:
  - "include/**"
---

# Feature tokens

The layers behind `lucenaBAL.hpp`, in order. The first definition of a token wins.

1. **`details/lbalDefinitionTests.hpp`**: `#error`s if any `LBAL_*` token was defined externally. The exceptions are `LBAL_TARGET_OS_*` (but not `LBAL_TARGET_OS_BSD`, which is detected) and `LBAL_TARGET_API_*`, which the build system supplies. Every new token must be added to this list. The per-Standard checks live in `details/fragments/`: `lbalDefinitionTests-cppNN.inc` for `LBAL_CPPNN_*` and `lbalDefinitionTests-headers-cppNN.inc` for `LBAL_HAS_HEADER_*`. Tokens that aren’t tied to a Standard (`LBAL_TARGET_*`, `LBAL_CPPTS_*`, `LBAL_DIAGNOSTIC_*` etc.) stay in the `.hpp`. `LBAL_LIBCPP*` tokens are deliberately not checked, because platform and compiler code may set them.
2. **`details/lbalCompilerSetup.hpp`**: does detection (`lbalDetectCompiler.hpp`), then includes `compilers/lbal<Compiler>Initialization.hpp`. It maps SD-6 language macros, and `__has_cpp_attribute` results, to `LBAL_CPPxx_*` through one fragment per Standard, `details/fragments/lbalCompilerSetup-definitions-cppNN.inc`. Each fragment holds that Standard’s features followed by its attributes. It then includes `compilers/lbal<Compiler>PostInitialization.hpp`. Version-gated per-compiler overrides and fixups live in the Initialization and PostInitialization files, e.g. `LBAL_GCC_VERSION >= 40900`.

   Clang accepts many later-Standard features as extensions and predefines their SD-6 macros and `__has_cpp_attribute` values in every mode. The Clang and AppleClang PostInitialization headers therefore `#undef` those tokens and define them as `0` when both of these hold:
   - Extensions are errors. Under `-pedantic-errors`, `__has_extension` matches `__has_feature`, so this is detected with `!__has_extension(c_static_assert)`. Narrower flags such as `-Werror=c++26-extensions` can’t be seen by the preprocessor.
   - The mode is older than the token’s Standard. This is written as `LBAL_cpp_version <= LBAL_CPP<previous>_VERSION`, never `< LBAL_CPP<own>_VERSION`, because preview modes report a lower `__cplusplus`: Clang 23’s `-std=c++26` gives `202400L`, below `LBAL_CPP26_VERSION` (`202611L`).
3. **`details/lbalLibrarySetup.hpp`** (large): applies the same pattern to Standard Library tokens (`LBAL_LIBCPPxx_*`), using `lbalDetectStandardLibrary.hpp` and `libraries/lbalStandardLibrary<Impl>{,Post}Initialization.hpp`. Most of its content lives in per-Standard fragments in `details/fragments/`, included in this order:
   - `lbalLibrarySetup-definitions-libcppNN.inc`: maps SD-6 library macros to `LBAL_LIBCPPxx_*`. Included before the PostInitialization overrides.
   - `lbalLibrarySetup-headers-cppNN.inc`: sets `LBAL_HAS_HEADER_*` with `__has_include`.
   - `lbalLibrarySetup-header-tests-libcppNN.inc`: resets a token to `0`, with a warning, when a header it needs is missing.

   Where a fixup gets its version or its condition from (`_GLIBCXX_RELEASE`, `__GLIBCXX__`, compiler-predefined macros, Apple deployment targets), and the patterns to follow, are in `.claude/docs/fixup-patterns.md`. Read it before editing an Initialization or PostInitialization header.

4. **`details/lbalPlatformSetup.hpp`**: includes `platforms/lbalPlatform{Apple,POSIX,WinAPI}.hpp`. Platform headers describe the platform; they don’t configure system headers for the client. Since 3.0, `lbalPlatformWinAPI.hpp` no longer defines `WIN32_LEAN_AND_MEAN` or `NOMINMAX`: lucenaBAL never includes `<windows.h>`, so they only changed client code, and differently depending on include order. Don’t reintroduce them.
5. **`lbalFeatureSetup.hpp`**: the documented public surface. It holds the Doxygen group docs and the non-feature tokens: build environment, platform, compiler control (`LBAL_DIAGNOSTIC_*`), builtins and decorators (`LBAL_VIS_*`, `LBAL_CLASS_*`, `LBAL_NO_UNIQUE_ADDRESS` etc.). Compiler Initialization headers define a decorator’s compiler-specific form, and `lbalFeatureSetup.hpp` documents it and supplies the fallback; `LBAL_NO_UNIQUE_ADDRESS` uses `[[msvc::no_unique_address]]` for the MSVC ABI (MSVC and clang-cl), which ignores the standard spelling. `LBAL_VIS_INLINE_FUNC` and `LBAL_VIS_INLINE_TEMPLATE_MEMBER_FUNC` include `inline` on every platform (`__forceinline` for the MSVC ABI), so users don’t write it themselves; keep every compiler’s definition and the fallback that way. It also includes one `details/fragments/lbalFeatureSetup-overview-{cpp,libcpp}NN.inc` per Standard. Each `overview-*.inc` is self-contained for Doxygen. It has:
   - the license header
   - an `@addtogroup lbal_compiler` wrapper, or `lbal_library` for `libcpp*`
   - its own `@name LBAL_CPPxx` / `LBAL_LIBCPPxx` member group, holding each token’s `@def` docs (the SD-6 equivalent, proposal papers and values) and its fallback `#ifndef TOKEN / #define TOKEN 0`

The overview files’ Doxygen constraints are in `.claude/rules/docs.md`.

## Policy

Supported floor: lucenaBAL is regularly tested only with Clang 21 and Apple Clang 21, GCC 14, and Visual Studio 2026 (`_MSC_VER` 1950) or newer (also stated in `README.md`). Below that, fixups and known absences are still fine when the implementer documents them and they’re cheap, as for Clang and libc++ 17–18. Don’t add Apple clang or Apple libc++ mappings, or simulation work, for releases below the floor, and treat open items that concern only such releases as low priority.

Token policy: a feature counts as available in a mode if it compiles there without an error or a default-on warning, even under `-pedantic-errors`. So retroactive fixes (DRs) and silently accepted extensions are reported in older modes too (e.g. `LBAL_CPP20_CONSTEXPR_IN_DECLTYPE` on GCC 9+, `LBAL_CPP20_VA_OPT` on Clang 12+). `LBAL_CPP11_MINIMAL_GARBAGE_COLLECTION` means real garbage collection (strict pointer safety), which no implementation offers, so it is always `0`.

## Adding or updating a token

**Adding or updating a feature token** usually touches several places. Most are generated files (see `AGENTS.md`), so the change usually belongs in the generator:
- the SD-6 mapping in `fragments/lbalCompilerSetup-definitions-cppNN.inc`, or for library tokens in `fragments/lbalLibrarySetup-definitions-libcppNN.inc`
- for library tokens that need specific headers, a check in `fragments/lbalLibrarySetup-header-tests-libcppNN.inc` (plus a `LBAL_HAS_HEADER_*` in `fragments/lbalLibrarySetup-headers-cppNN.inc` if the header is new)
- any per-compiler or per-library overrides
- the external-definition guard in `fragments/lbalDefinitionTests-cppNN.inc` for language tokens, and in `fragments/lbalDefinitionTests-headers-cppNN.inc` for any new `LBAL_HAS_HEADER_*`
- the docs (a `@def` inside the file’s `@name` group) and `0`-default in the matching `fragments/lbalFeatureSetup-overview-*.inc`
- a `LBAL_DIAGNOSTIC_TEST(...)` line in `tests/fragments/lbalFeatureTest-{cpp,libcpp}NN.inc`
- a false-positive probe, which should fail when the feature is missing so the false-negative tests can use it (otherwise tag it `LBAL_FP_SMOKE`): an `LBAL_FP_TEST` in `tests/fragments/lbalFalsePositiveTest-{cpp,libcpp}NN.inc` and/or a file in `tests/probes/{cpp,libcpp}NN/`. See `.claude/rules/tests.md`.

The `lbalTokenCoverage` test fails if a token declared in an `overview-*.inc` is missing its `LBAL_DIAGNOSTIC_TEST` line, its false-positive probe or, for a language token, its external-definition guard. It also fails if a header uses a `LBAL_(LIB)CPPnn_*` name that no overview declares (see `.claude/rules/tests.md`). It doesn’t check SD-6 mappings, because some tokens legitimately have none.

Fragments under `include/` are included as `<lucenaBAL/details/fragments/…>`, the same way as other headers. Never use `<include/lucenaBAL/…>`: it only resolves when the repository root is on the include path, so the CMake build and installed copies fail.

Other headers:
- `lbalConfig.hpp`: user config knobs (`LBAL_CONFIG_*`).
- `details/lbalKnownVersions.hpp`: `LBAL_CPPnn_VERSION` constants.
- `details/lbalVersionSetup.hpp`: sets `LBAL_cpp_version` and pulls in `<version>`.
- `details/lbalGenerated.hpp`: **generated** from `cmake/lbalGenerated.hpp.in` (listed in `LUCENA_GENERATED_FILES`) by `lucena_generate_files` on every configure, and by lucenaWorkflows’ `LucenaSetVersion.cmake`. It’s tracked, because `lbalConfig.hpp` includes it and consumers without CMake need it. Don’t edit it by hand. The version is in `cmake/Version.cmake`, which CI maintains (see `.claude/rules/ci.md`): don’t change it in a pull request, except `LBAL_ABI_VERSION`. To change it locally, after a configure, run `cmake -DLUCENA_VERSION_FILE=cmake/Version.cmake -DLUCENA_BUMP=major|minor|patch -P build/_deps/lucenaworkflows-src/cmake/LucenaSetVersion.cmake` (or `-DLUCENA_SET_VERSION=X.Y.Z[.T]`, or `-DLUCENA_SHOW=ON` to print it), which also regenerates the header.
