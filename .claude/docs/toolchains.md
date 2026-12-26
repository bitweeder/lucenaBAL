# Toolchains: expected results, and checking the ones you don’t have

## Expected local results

Both suites have passed in every mode, and every compile-only probe has built, with these toolchains on Linux (aarch64). The sandbox doesn’t always have them all (see “Checking platforms you don’t have”):
- GCC 15 and 16, each with its own libstdc++
- Clang 19–22 with libstdc++ 16
- Clang 17–22, each with the libc++ of the same version (flags below)

Earlier sessions also passed with GCC 14 (libstdc++ 14) and with Clang 23 with libstdc++ 15 and with libc++ 23. Clang with libstdc++ used to fail `LIBCPP20_CONSTEXPR_COMPLEX` and `LIBCPP26_FORMAT_TYPE_CHECK`; the first is still `0` there, and the second only before libstdc++ 16 (see the VERME fixups in `lbalStandardLibraryLibStdCppPostInitialization.hpp`). Clang 17 and 18 can’t parse libstdc++ 15’s `<format>` in C++26 mode, nor libstdc++ 16’s headers at all, so they’re only tested with libc++.

These results aren’t local, but they’re the reference for the other toolchains:
- **Xcode 27.2 (Apple Clang 21 with Apple libc++):** the maintainer reports no failures, warnings or notes from lucenaBAL.
- **CI:** all four entries pass both suites in all four modes, build every compile-only probe and run the examples, with no warnings: Xcode on macOS 26, GCC on Ubuntu 26.04, and MSVC and clang-cl (Clang 22, with the MSVC STL) on Windows Server 2025.

`latest` is the newest mode CMake knows for the compiler. For MSVC that depends on the CMake version: CMake 4.3 maps C++23 to `/std:c++latest` and knows nothing newer, so the tests are named `cxx23.*` and cover the C++26 tokens; CI’s newer CMake maps C++23 to `/std:c++23`, so its `23` mode is true C++23, and if it knows C++26, `latest` is `cxx26` with `/std:c++latest`. clang-cl’s `latest` is C++26 (`cxx26.*`).

## Checking platforms you don’t have

MSVC, libc++ and Apple aren’t usually available locally. These techniques check the preprocessor logic only; say so when reporting, and leave confirmation to CI.

The agent sandbox can’t install packages during a session. Its image comes from docker-claude, and normally has `g++-15`, `g++-16`, `clang-22` and libc++ 22 (in `/usr/lib/llvm-22`). Other Clang versions, and their libc++ copies under `/opt/lib/libc++-NN/usr/lib/llvm-NN/` (`include/c++/v1` and `lib`), are there only if the maintainer built the image with them (`test_versions` in docker-claude’s `dockerenv/install-clang-tooling.sh`), so check with `ls /usr/bin/clang++-* /opt/lib` first. To build against one of the `/opt/lib` copies with `P=/opt/lib/libc++-NN/usr/lib/llvm-NN`:
- `CMAKE_CXX_FLAGS="-nostdinc++ -isystem $P/include/c++/v1"`, without `-stdlib=libc++`: with `-nostdinc++`, Clang reports `-stdlib=libc++` as unused, and under the probes’ `-Werror` every compile-only probe then fails, which reads as a false-negative pass. Check `_LIBCPP_VERSION` with `-E -dM` first.
- For 19–21: `CMAKE_{EXE,SHARED,MODULE}_LINKER_FLAGS="-nostdlib++ -L$P/lib -Wl,-rpath,$P/lib"` and `CMAKE_CXX_STANDARD_LIBRARIES="-lc++ -lc++abi"` (libraries there, not in the linker flags, which come before the objects).
- For 17 and 18, whose `libc++.so.1` is missing: `-nostdlib++` and `CMAKE_CXX_STANDARD_LIBRARIES="$P/lib/libc++.a $P/lib/libc++abi.a -lpthread"`.
- Clang 17 and 18 have no `clang-scan-deps`, which is fine: lucenaBAL turns `CMAKE_CXX_SCAN_FOR_MODULES` off for its tests and examples and for every false-negative `try_compile` and batch project. Keep it off: with scanning, clang-cl also builds the MSVC STL’s `std` module, with hundreds of warnings.

For anything not installed, such as libstdc++ 13–14, Clang 23+ and libc++ 23+, simulate the gates:
- **MSVC:** preprocess with GCC or Clang using `-U__clang__ -U__llvm__ -U__GNUC__ -D_MSC_VER=… -D_MSC_FULL_VER=… -D_WIN32=1 -D_MSVC_LANG=<value> -DLBAL_TARGET_OS_WINAPI=1`. Set the mode through `_MSVC_LANG`; `LBAL_cpp_version` can’t be defined externally (`lbalConfig.hpp` `#error`s).
- **clang-cl / the MSVC ABI:** `clang++ --target=x86_64-pc-windows-msvc -fsyntax-only` (or `-E`), with stub `<version>` and other standard headers ahead on the include path, since the MSVC headers aren’t there; `x86_64-w64-mingw32` does the same for MinGW. CI’s clang-cl entry is the real test. Test-build options must key on `CMAKE_CXX_COMPILER_FRONTEND_VARIANT` (or `$<CXX_COMPILER_FRONTEND_VARIANT:…>`), not the compiler ID: clang-cl reports `Clang` but takes MSVC-style options, reads `-Wall` as `-Weverything`, and accepts `-pedantic-errors` only as `/clang:-pedantic-errors`.
- **libc++ and Apple libc++:** put stub headers (`<version>`, `<Availability.h>`, and whichever others the logic reads) defining the version and `_LIBCPP_AVAILABILITY_HAS_*` macros ahead on the include path. Follow up with a mutation check: flip the gating condition and confirm the result changes.
- **Older libstdc++:** a wrapper `<version>` that `#include_next`s the real one, then redefines `_GLIBCXX_RELEASE`.

## Gates nothing has run

These fixups have only been checked by preprocessing or simulation, as above. Treat a failure on one as a finding to fix in the headers. Everything here concerns releases below the support floor, so it’s low priority.

- **Still simulated on Linux:** libstdc++ 13 and 14.1–14.2, Clang 23+ and libc++ 23+. GCC 14 and Clang 23 / libc++ 23 passed in an earlier session, but the fixups added since haven’t run on them. That includes the 14.3 date check (`__GLIBCXX__`) for the ranges defect reports and `FORMAT_BASIC_FORMAT_STRING` from 13.
- **Apple-specific logic** is unchecked below CI’s Xcode 26.x and the maintainer’s 27.2: deployment-target and availability gates (`<charconv>`, `<format>`, `<print>`, the synchronization library), `HARDWARE_INTERFERENCE_SIZE` before Apple clang 17, and every Clang and libc++ fixup mirrored to an older Apple clang or Apple libc++.
- **MSVC before CI’s toolset.** The older-mode language fixups are gated from `_MSC_VER >= 1950` and the STL ones from `_MSVC_STL_VERSION >= 145`; older toolsets keep those tokens `0`. The version-gated tokens in `lbalMSVCPostInitialization.hpp` with lower bounds below CI’s:

  | Token | Value | Condition |
  |---|---|---|
  | `CPP20_CONSTEXPR_IN_DECLTYPE` | `201711L` | `_MSC_VER >= 1931`, every mode |
  | `CPP20_DEFAULT_MEMBER_INITIALIZERS_FOR_BIT_FIELDS` | `1L` | C++20, `>= 1925` |
  | `CPP20_INIT_STATEMENTS_FOR_RANGE_BASED_FOR` | `1L` | C++20, `>= 1925` |
  | `CPP23_CONSTEXPR_NON_LITERAL_VARIABLES` | `202110L` | C++23, `>= 1944` |
  | `CPP23_AUTO_CAST` | `202110L` | C++23, `>= 1950` |
  | `CPP23_CONSTEXPR_PERMIT_STATIC_CONSTEXPR` | `202211L` | C++23, `>= 1951` |
  | `CPP23_CONSTEXPR_RELAX_RESTRICTIONS` | `202207L` | C++23, `>= 1951` |
  | `CPP23_NAMED_CHARACTER_ESCAPES` | `202207L` | C++23, `>= 1951` |

  Microsoft’s conformance page (December 2026) lists P2448R2 and P2071R2 from Build Tools 14.51, which matches these gates, and CI’s MSVC passes both probes at C++23.
- **MinGW GCC.** The `_WIN32` branch of the visibility macros in `lbalGCCInitialization.hpp` was checked by preprocessing with GCC, and by compiling with `clang++ --target=x86_64-w64-mingw32`, posing as GCC, and reading the object’s export directives. No MinGW GCC has built a DLL with it, and no CI job uses MinGW.
- **MSVC’s true C++23 mode.** Since the probes stopped adding `/std:c++latest`, CI’s CMake tests MSVC’s `23` mode as `/std:c++23` rather than `latest`. It passed; if a later failure appears only there, suspect a fixup that was only ever checked under `/std:c++latest`.
- **Apple OS mapping:** tvOS, watchOS and visionOS as `LBAL_TARGET_OS_IOS`, and simulator sysroots as `LBAL_TARGET_OS_IOS_SIM`, were checked with a CMake script and a stub `<Availability.h>` only; no CI job builds for those platforms.
