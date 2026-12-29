---
name: import-fragments
description: Import regenerated fragments into lucenaBAL from a directory, replacing and formatting the local copies in `include/lucenaBAL/details/fragments/` and `tests/fragments/lbalFeatureTest-*.inc`. Use when asked to import, update or sync the generated `.inc` files, e.g. from sd6-import’s output.
argument-hint: <directory holding the generated .inc files>
---

The argument is the directory that holds the generated `lbal*.inc` files, e.g. `data/include` in a checkout of sd6-import. If it wasn’t given, ask for it; never guess where it is.

1. Run `git status --short -- include/lucenaBAL/details/fragments tests/fragments`. The import overwrites uncommitted edits to generated files, so if there are any, ask before going on.
2. Run the script, from any directory:

   ```sh
   .claude/skills/import-fragments/scripts/import-fragments.sh <directory>
   ```

   It formats each file with this repository’s `.clang-format`, then replaces the local copies that differ and lists them. `--dry-run` only lists them. If a file isn’t recognized or can’t be formatted, it changes nothing and says why. A new kind of generated file has to be added to the script’s list of names. If clang-format rejects `.clang-format` itself, it’s too old for it: the link at its top names the version it’s written for, and `CLANG_FORMAT_EXE` chooses another executable.
3. Review `git diff`. A large change in layout alone usually means the wrong clang-format version, so sort that out first.
4. For each file reported as `new`, add its `#include` beside those of its siblings (`grep -rn 'fragments/<prefix>' include tests`).
5. For each one reported as `missing`, tell the maintainer. The script never deletes a fragment, because the source may be incomplete. If the generator really dropped it, delete it together with its `#include`.
6. If anything changed, continue with `.claude/skills/import-generated/SKILL.md`, which brings the handwritten side up to date. Then run the tests and `format-dry` (“Commands” in `AGENTS.md`).

Then commit to a branch of your own and open a pull request for the maintainer to review, as “Conventions” in `AGENTS.md` says.
