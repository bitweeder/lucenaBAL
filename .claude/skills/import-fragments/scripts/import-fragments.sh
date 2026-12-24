#!/usr/bin/env bash
#
# Lucena Build Abstraction Library
# “.claude/skills/import-fragments/scripts/import-fragments.sh”
# Copyright © 2026 Lucena
# All Rights Reserved
#
# This file is distributed under the University of Illinois Open Source
# License. See LICENSE.md for details.
#
# Replace the generated fragments with those in a directory, formatted with
# this repository’s `.clang-format`. The directory is only read. Nothing is
# replaced unless every file in it is recognized and could be formatted, and
# files that wouldn’t change aren’t touched. A local fragment that the
# directory lacks is reported, never deleted, because a header still includes
# it.
#
# Set CLANG_FORMAT_EXE to use a clang-format other than the one on `PATH`.
#
# Exit status:
#   0  the fragments are up to date (with `--dry-run`: the report is complete)
#   1  the import failed
#   2  usage error

set -Euo pipefail
# set -x

# With CDPATH set, `cd` could resolve a relative path elsewhere.
unset CDPATH

declare repo_root=''
repo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../../.." && pwd)" || exit 1
declare -r repo_root

# Relative to the repository’s root.
declare -r header_fragments='include/lucenaBAL/details/fragments'
declare -r test_fragments='tests/fragments'

# The names the generator uses. `tests/fragments/` also holds handwritten files
# (`lbalFalsePositiveTest-*.inc`), so anything else is refused.
declare -r section_regex='(lib)?cpp[0-9][0-9a-z]\.inc'
declare -r header_regex="^lbal(CompilerSetup-definitions|DefinitionTests(-headers)?|FeatureSetup-overview|LibrarySetup-(definitions|header-tests|headers))-${section_regex}\$"
declare -r test_regex="^lbalFeatureTest-${section_regex}\$"

declare work_path=''

usage() {
  cat <<'USAGE'
Usage: import-fragments.sh [--dry-run] <directory>

  <directory>  Holds the generated `lbal*.inc` files. Its other files are
               ignored.
  --dry-run    Report what would change, without changing it.
USAGE
}

fail() {
  printf 'import-fragments.sh: %s\n' "$1" >&2
  exit 1
}

fail_usage() {
  printf 'import-fragments.sh: %s\n' "$1" >&2
  usage >&2
  exit 2
}

clean_up() {
  [[ -z "${work_path:+x}" ]] \
  || rm -rf -- "${work_path}"
}

# The directory a generated file belongs in, by its name; fails for any other.
destination() {
  if [[ "$1" =~ ${header_regex} ]]; then
    printf '%s\n' "${header_fragments}"
  elif [[ "$1" =~ ${test_regex} ]]; then
    printf '%s\n' "${test_fragments}"
  else
    return 1
  fi
}

main() {
  declare source_path=''
  declare dry_run=''
  while (( $# > 0 )); do
    case "$1" in
      --dry-run) dry_run='yes' ;;
      -h | --help)
        usage
        exit 0
        ;;
      -*) fail_usage "unknown option: $1" ;;
      *)
        [[ -z "${source_path:+x}" ]] \
        || fail_usage 'more than one directory given'
        [[ -n "$1" ]] \
        || fail_usage 'the directory is empty'
        source_path="$1"
        ;;
    esac
    shift
  done

  [[ -n "${source_path:+x}" ]] \
  || fail_usage 'no directory given'
  [[ -d "${source_path}" ]] \
  || fail "not a directory: ${source_path}"
  source_path="$(cd -- "${source_path}" && pwd)" \
  || fail "cannot open ${source_path}"

  declare -r clang_format="${CLANG_FORMAT_EXE:-clang-format}"
  command -v -- "${clang_format}" >/dev/null \
  || fail "clang-format not found: ${clang_format} (set CLANG_FORMAT_EXE)"

  # Recognize everything before formatting anything.
  shopt -s nullglob
  declare -a names=()
  declare -a unknown=()
  declare -A targets=()
  declare path=''
  for path in "${source_path}"/*.inc; do
    declare name="${path##*/}"
    declare directory=''
    if directory="$(destination "${name}")"; then
      names+=("${name}")
      targets["${name}"]="${directory}/${name}"
    else
      unknown+=("${name}")
    fi
  done

  (( ${#unknown[@]} == 0 )) \
  || fail "not generated fragments, so nothing was imported: ${unknown[*]}"
  (( ${#names[@]} > 0 )) \
  || fail "no generated fragments in ${source_path}"

  trap clean_up EXIT
  work_path="$(mktemp -d)" \
  || fail 'cannot make a temporary directory'

  for name in "${names[@]}"; do
    "${clang_format}" \
      "--style=file:${repo_root}/.clang-format" \
      "--assume-filename=${repo_root}/${targets["${name}"]}" \
      <"${source_path}/${name}" \
      >"${work_path}/${name}" \
    || fail "clang-format failed on ${name}, so nothing was imported"
  done

  declare -i unchanged=0
  declare -i updated=0
  declare -i added=0
  for name in "${names[@]}"; do
    declare target="${targets["${name}"]}"
    declare change=''
    if [[ ! -e "${repo_root}/${target}" ]]; then
      change='new'
      added+=1
    elif cmp -s -- "${work_path}/${name}" "${repo_root}/${target}"; then
      unchanged+=1
      continue
    else
      change='updated'
      updated+=1
    fi

    [[ -n "${dry_run:+x}" ]] \
    || cp -- "${work_path}/${name}" "${repo_root}/${target}" \
    || fail "cannot write ${target}; the import is incomplete"
    printf '%-8s %s\n' "${change}" "${target}"
  done

  declare -i missing=0
  for directory in "${header_fragments}" "${test_fragments}"; do
    for path in "${repo_root}/${directory}"/*.inc; do
      name="${path##*/}"
      [[ "$(destination "${name}")" == "${directory}" ]] \
      || continue
      [[ -z "${targets["${name}"]:+x}" ]] \
      || continue
      printf '%-8s %s\n' 'missing' "${directory}/${name}"
      missing+=1
    done
  done

  printf '%s%d updated, %d new, %d unchanged, %d missing from the source\n' \
    "${dry_run:+dry run: }" \
    "${updated}" \
    "${added}" \
    "${unchanged}" \
    "${missing}"
}

main "$@"
