---
paths:
  - ".github/**"
  - "tools/settings/**"
  - "tools/.copier-answers.yml"
  - "tools/copier-update.sh"
  - "cmake/Version.cmake"
---

# CI, releases and repository settings

CI builds and tests with no warnings on every entry, in every mode; keep it that way. The workflows are thin callers of lucenaWorkflows’ at `v2`, rendered from the lucenaRepoT template: don’t edit them here. Their extra options are the `ci_*` answers in `tools/.copier-answers.yml`. The matrix entries, toolchain selection, the Windows setup, version bumps, tagging and the rulesets are documented in lucenaWorkflows (`README.md`, `AGENTS.md`, and each workflow’s header). What’s specific to lucenaBAL:

- `main.yml` (“Build Matrix”) runs on pushes to `main` and `v*` tags. It runs `cmake-matrix.yml` on the four default entries (macOS, Ubuntu/GCC, Windows/MSVC and Windows/clang-cl) at `latest` plus the modes in the repository variables `LBAL_FALSE_POSITIVE_TEST_STANDARDS` and `LBAL_FALSE_NEGATIVE_TEST_STANDARDS`, with both feature-test suites and, as an extra target, `lbalFalsePositiveProbes`. The Ubuntu entry also packs its install tree with `cpack`, builds `tests/install` against the unpacked `.tar.xz` (`-DLBAL_EXPECTED_API=X11`), and uploads both archives. When the commit is a release, a passing run on `main` tags it; the tag’s run skips the matrix and attaches that run’s archives to a draft release, which the maintainer reviews and publishes by hand. The README badge follows it on `main`.
- `develop.yml` runs the same matrix in all four modes (`17;20;23;latest`), without a package, on pushes to branches whose names start with `develop`, optionally after one prefix such as a user name (`develop**` and `*/develop**`; GitHub matches against the whole name, so `bitweeder/develop-examples` needs the second). A new push cancels the branch’s run still in progress. Pushes to other branches run no CI.
- Both also run `format-dry` on the Ubuntu entry, with a pinned clang-format (`check-format`), so an unformatted file, regenerated fragments included, fails CI. They lint the workflows and the `*.sh` scripts too (`lint.yml`: actionlint and shellcheck).
- `version.yml` and `release.yml` change `cmake/Version.cmake` and the regenerated `include/lucenaBAL/details/lbalGenerated.hpp`. Don’t change the version in a pull request, except `LBAL_ABI_VERSION`. An unlabeled merge only raises the patch number (the `default_bump` answer). A `version:major`, `version:minor` or `version:patch` label releases, so only the maintainer adds one. `release.yml` releases by hand (try `dry_run` first). A tag that doesn’t match the source’s version, or isn’t on `main`, fails, and so does any push whose configure changes a tracked file (a stale `lbalGenerated.hpp`).
- Both push as the shared release App, `lucena-release` (App ID 6029695), with the secrets `RELEASE_APP_CLIENT_ID` and `RELEASE_APP_PRIVATE_KEY`. `GITHUB_TOKEN`’s pushes would start no workflows.
- `.github/docs-only.txt` lists the paths whose changes skip the matrix and lint and, without a label, don’t bump the version. Deliberately not listed: `.gitattributes`, whose line-ending rules change what the Windows runners check out; `.clang-format`, which `format-dry` reads; the CMake files and `examples/` (the examples are built and run); `main.yml` and `develop.yml`, so a change to them is tested by its own run; the settings scripts, which are linted; and the list itself. If `version.yml` fails after a merge, run `main.yml` by hand, because the merge’s own run was left to the bump commit.
- `docs.yml` runs for pushes to `main` that change the headers, examples, `docs/`, the README or the CMake files (and by hand), and publishes the docs to GitHub Pages, whose source must be “GitHub Actions”; the old `gh-pages` branch is retired.
- `tools/settings/apply.sh` applies the repository’s settings; only the maintainer runs it. Pass `--var LBAL_FALSE_POSITIVE_TEST_STANDARDS='17;20;23;latest'` (and the `NEGATIVE` one) to change the modes `main.yml` tests.
- `CI Result` is the one check the “Merge Hygiene” ruleset requires.
- Failing tests’ output is printed inline, again together in `Failed Test Output`, and uploaded as a `test-log-<id>` artifact. CI’s Windows entries use Ninja, so nothing there exercises the Visual Studio generator.
