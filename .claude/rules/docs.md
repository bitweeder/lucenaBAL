---
paths:
  - "docs/**"
  - "examples/**"
  - "include/lucenaBAL/lbalFeatureSetup.hpp"
  - "include/lucenaBAL/details/fragments/lbalFeatureSetup-overview-*.inc"
---

# Docs (Doxygen)

- The `lucenaBALDocs` target builds the docs into `build/docs/html`, which `docs.yml` publishes as the site. `docs/redirect.html` is installed there as `html/index.html`, the home page’s address until December 2026, so old links to it still work.
- `docs/Doxyfile.in` scans `*.inc`. It needs `EXTENSION_MAPPING = inc=C++`, or Doxygen won’t parse the `.inc` files as C++.
- `EXAMPLE_PATH` is `examples/`, searched non-recursively, so keep examples flat. Each example gets exactly one `@example <file>` block, which creates its page; link to it elsewhere with `@ref <file>`, or embed a marked region with `@snippet <file> <name>`.
- `docs/CMakeLists.txt` globs `*.hpp` and `*.inc` under `${PROJECT_SOURCE_DIR}/include/lucenaBAL`. Don’t derive the glob from the target’s `INTERFACE_INCLUDE_DIRECTORIES`: that property holds generator expressions, which break the glob.
- Doxygen assigns groups per file and doesn’t carry a group across `#include`. That’s why each `overview-*.inc` has its own `@addtogroup` and `@name` wrappers. A new `overview-*.inc` must follow the same pattern. The docs glob is recursive, so it picks up `details/fragments/`. The root `CMakeLists.txt` lint glob uses `GLOB_RECURSE` with patterns such as `include/*.inc` and `tests/*.cpp`, which match every subdirectory too, so the `format` and `format-dry` targets cover `details/fragments/`, `tests/fragments/` and `tests/probes/`, along with `examples/`.
- In `lbalFeatureSetup.hpp`, every `overview-*.inc` `#include` is wrapped in `///	@cond LBAL_INTERNAL` … `///	@endcond`, with a SEEME comment explaining why. Keep this wrapping.
  - Doxygen guesses include guards: it treats an `#ifndef X` / `#define X` pair with an empty body (or `1`) as a guard and drops that define.
  - Every `#include` Doxygen resolves restarts that guessing.
  - Without the wrapping, the next empty fallback after the last `.inc` (`LBAL_DIAGNOSTIC_PUSH`, then POP, then `LBAL_VIS_*` and so on) loses its docs, and Doxygen reports “documentation for unknown define”.
  - Fallbacks with value `0` don’t trigger the guess.
  - Giving individual macros a placeholder body only moves the problem to the next empty fallback.
  - `ENABLED_SECTIONS` is empty, so `@cond LBAL_INTERNAL` content (including the TS section) is hidden from the docs on purpose.
- To debug what Doxygen’s preprocessor sees, run `doxygen -d preprocessor`.
