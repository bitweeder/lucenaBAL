# AGENTS.md

This file provides guidance to coding agents when working with code in this repository.

## What this is

lucenaBAL is a **header-only, preprocessor-only** C++ library (C++11+) that normalizes feature detection across compilers (AppleClang, Clang, GCC, MSVC), Standard Libraries (libc++, Apple libc++, libstdc++, MSVC STL), and platforms (Apple, POSIX/X11, WinAPI). It exposes `LBAL_*` macros, mostly modeled on SD-6 tokens with a Standard tag added (e.g. `__cpp_lib_optional` → `LBAL_LIBCPP17_OPTIONAL`, `__cpp_concepts` → `LBAL_CPP20_CONCEPTS`). Tokens are tracked up through C++26, plus accepted C++29 proposals under `CPP2D`/`LIBCPP2D` names. Consumers include `<lucenaBAL/lucenaBAL.hpp>`.

C++26 and C++2d tokens rely mostly on self-reporting via `<version>` and predefined macros, with fixups added as implementations are tested, so false positives and negatives are expected there. The optional false-positive and false-negative tests exist to find them.

The repository follows the [lucenaRepoT](https://github.com/bitweeder/lucenaRepoT) Copier template (answers in `tools/.copier-answers.yml`), and is meant to be its reference example. Its CI and CMake modules come from [lucenaWorkflows](https://github.com/bitweeder/lucenaWorkflows) at `v3`. The files in `.github/workflows/`, `.github/dependabot.yml`, `cmake/LucenaBootstrap.cmake`, `tools/settings/apply.sh`, `tools/copier-update.sh`, `.gitattributes`, `.shellcheckrc` and `.clang-format` are exactly what the template renders, so never edit them here: change the template, or the answers, and run `tools/copier-update.sh` (`--data <question>=<answer>` changes an answer). A change to how lucenaBAL builds, tests, packs or runs CI usually belongs in lucenaWorkflows, where every project gets it; keep only what’s specific to lucenaBAL here.

## Where the details are

Read the one that fits before working on:

| Working on | Read |
|---|---|
| headers in `include/`: how a token is resolved, adding or changing one | `.claude/rules/feature-tokens.md` |
| a fixup for a compiler or library that misreports a feature | `.claude/docs/fixup-patterns.md` |
| tests, probes and examples | `.claude/rules/tests.md` |
| writing or tightening a probe | `.claude/docs/probe-lessons.md` |
| how the false-negative tests work, and what they cost | `.claude/docs/false-negative-tests.md` |
| CMake, packaging, compiler settings, Xcode | `.claude/rules/build.md` |
| toolchains here, expected results, simulating other platforms | `.claude/docs/toolchains.md` |
| workflows, releases, repository settings | `.claude/rules/ci.md` |
| Doxygen | `.claude/rules/docs.md` |
| importing regenerated files from a directory | `.claude/skills/import-fragments/SKILL.md` |
| files the maintainer just regenerated | `.claude/skills/import-generated/SKILL.md` |

## Generated files

The maintainer generates some files with an external tool that isn’t in this repository:
- every `include/lucenaBAL/details/fragments/*.inc`
- `tests/fragments/lbalFeatureTest-*.inc`

Don’t hand-edit these as a lasting fix. Describe the change needed so it can be made in the generator; if a hand edit is unavoidable, say that it must also go upstream, or the next regeneration will undo it. The generator doesn’t format its output, so import it with the `import-fragments` skill, whose script does. Everything else is hand-written, including `tests/fragments/lbalFalsePositiveTest-*.inc` and `tests/probes/`.

## Commands

CMake ≥ 3.30. In-source builds are rejected; always use a separate `build/` dir.

The configure step fetches lucenaWorkflows’ CMake modules (functions `lucena_*`, documented in each module’s header) and GoogleTest. To configure offline, or to try unreleased modules from a local checkout, add `-DFETCHCONTENT_SOURCE_DIR_LUCENAWORKFLOWS=<path>`; `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=<path>` does the same for GoogleTest.

```sh
cmake -DCMAKE_BUILD_TYPE=Release -S . -B build      # configure (add -DLBAL_BUILD_DOCS=ON for Doxygen docs)
cmake --build build                                  # builds tests/lbalTest (fetches GoogleTest v1.18.0)
ctest --test-dir build                               # or: cmake --build build --target test
ctest --test-dir build -R <regex>                    # single test (names as `ctest -N` lists them, e.g. lbalTest.Validation)
./build/tests/lbalTest --gtest_filter='lbalTest.*'   # run the gtest binary directly
cmake --build build --target lucenaBALDocs           # docs, with -DLBAL_BUILD_DOCS=ON (output: build/docs/html)
ctest --test-dir build -R '^cxx'                     # optional false-positive and false-negative tests
cmake --build build --target lbalFalsePositiveProbes -- -k   # false-positive compile-only probes, keep going (-k 0 with Ninja)
cmake --build build --target format                  # clang-format every *.{hpp,inc} under include/ and *.{cpp,hpp,inc} under tests/
cmake --build build --target format-dry              # show the clang-format diff without applying it; fails if any file needs formatting
cmake --build build --target install                 # install headers + CMake config
```

Don’t configure two build directories at the same time: configure writes `include/lucenaBAL/details/lbalGenerated.hpp` into the source tree, so concurrent configures race on it.

With a multi-config generator (Visual Studio, Xcode, Ninja Multi-Config), pass the configuration to both steps, e.g. `cmake --build build --config Release` and `ctest --test-dir build -C Release`. Without `-C`, `ctest` reports `lbalTokenCoverage` as “not available without configuration” and no gtest tests are registered at all. CI passes `-C` on every platform.

## Tokens

The include chain is `lucenaBAL.hpp` → `lbalConfig.hpp` + `lbalFeatureSetup.hpp`. Resolution is layered (compiler, Standard Library, platform, then fallbacks), and **every layer guards with `#if !defined(TOKEN)`, so the first definition wins**. `.claude/rules/feature-tokens.md` describes the layers.

Token values are the SD-6 date value (e.g. `201707L`) when the feature is available and `0` otherwise. A few meta-tokens aggregate related tokens, e.g. `LBAL_CPP20_ATTRIBUTES_LIKELY_AND_UNLIKELY`.

## Conventions

- Commit only to branches you created (`lucena-bot/<topic>`), and open a pull request when the work is ready. Never commit to `main`, merge a pull request, push a tag, or add a `version:*` label: those are the maintainer’s.
- Source comment tags: `FIXME`, `APIME`, `OPTME`, `VERME`, `SEEME` (defined in `lucenaBAL.hpp`).
- A tagged comment an agent writes, or whose meaning it substantially changes, is attributed to `(claude)` (e.g. `FIXME (claude)`), never to a person such as `(bitweeder)`. Small edits (typos, quotes, wrapping) keep the existing attribution.
- Sources are UTF-8, and the license headers and comments use non-ASCII punctuation. MSVC reads files without a BOM in the system code page unless it’s given `/utf-8`, so every MSVC test target passes `/utf-8` (see `tests/CMakeLists.txt`). Put non-ASCII characters in string or character literals only where the encoding itself is under test; elsewhere use `\u` escapes.
- Style comes from `.clang-format`. Long `#if` conditions are wrapped with aligned trailing `\`.
- `.clang-format` inserts digit separators in integer literals, including in `#if` lines, where they break C++11 mode. Wrap such lines in `// clang-format off` / `// clang-format on`.
- `format-dry` fails when any lintable file needs formatting, generated fragments included, and CI runs it. The `import-fragments` skill formats what it imports; after copying generated files by hand, run `format` (or ask the maintainer to).
- Only WG21 proposals with SD-6 tokens are generally tracked. Proprietary tokens are added only where an official one is missing, and are deprecated once SD-6 assigns one.
- License: University of Illinois/NCSA. Keep the existing file header blocks.
