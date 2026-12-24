---
name: import-generated
description: Bring lucenaBAL’s hand-written side up to date after the maintainer imports regenerated files (the fragments in `include/lucenaBAL/details/fragments/` and `tests/fragments/lbalFeatureTest-*.inc`). Use after an SD-6 import or when `lbalTokenCoverage` fails.
---

This is the work after an import; `.claude/skills/import-fragments/SKILL.md` does the import itself.

The generator isn’t in this repository, so report a mistake in a generated file as a generator follow-up rather than fixing it here (see “Generated files” in `AGENTS.md`). `.claude/rules/feature-tokens.md` and `.claude/rules/tests.md` describe the tokens and probes.

- Run `lbalTokenCoverage` (`ctest --test-dir build -R lbalTokenCoverage`). It reports new tokens without probes, and probes left behind by renamed, retired or moved tokens.
- When a token moves to another Standard (e.g. `LIBCPP26_SIMD_IOTA` became `LIBCPP2D_SIMD_IOTA`), move its probe to that Standard’s fragment or directory, along with any `#include` guard that names it.
- Re-read the changed `@def`s. A recurring generator mistake is listing one paper under two SD-6 values; usually the later value belongs to a later paper with its own token. Report it as a generator follow-up.
- Check that probes and fixups still match changed mapping thresholds.
- A value that isn’t a meeting month isn’t necessarily a mistake. When a fix for an earlier Standard is adopted after a feature for a later one that shares its macro, SD-6 bumps the later feature’s value so that the values keep the order of the Standards. Otherwise a check for the later feature would also match the earlier fix alone. For example, `__cpp_contracts` is `202612L` for P3097R3 (C++2d, virtual functions) because P4451R2 (C++26) took `202611L`.
- Check removed tokens: a token can disappear because it was a duplicate whose SD-6 macro was misspelled (`LIBCPP26_SMART_POINTER_OWNER_EQUALITY` for `__cpp_lib_smart_ptr_owner_equality`). Fold anything useful from its probe into the surviving token’s probe before deleting it.
- Make sure every probe whose comment says it doesn’t isolate its paper carries `LBAL_FP_SMOKE` and is in `LBAL_COVERAGE_SMOKE`. An untagged one passes locally and then fails the false-negative test on the first library that ships the base feature without the newer paper.
- Files the `import-fragments` skill imported are already formatted. If they were copied by hand, run the `format` target, or ask the maintainer to.
