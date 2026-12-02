#!/usr/bin/env bash
#
# Lucena Build Abstraction Library
# “lbalDocsOnly.sh”
# Copyright © 2026 Lucena
# All Rights Reserved
#
# This file is distributed under the University of Illinois Open Source
# License. See LICENSE.md for details.
#
# Usage: lbalDocsOnly.sh <base> <head>
#
# Decides whether the changes from <base> to <head> need the tests. Prints
# `code=true` when they do and `code=false` when every changed file is
# documentation or repository metadata, the form `$GITHUB_OUTPUT` takes; the
# changed files go to stderr. Run it in a clone that has both commits.
#
# When in doubt it says `true`: an empty, all-zero (new branch) or unknown
# <base> can’t be diffed. An empty diff says `false`, since the content is the
# same as something already tested.
#
# Used by `.github/workflows/changes.yml` (whether `main.yml` and
# `develop.yml` run the matrix) and `version.yml` (whether a merge bumps the
# version). This is the only list of docs-only paths; keep it conservative.

set -euo pipefail

if [ $# -ne 2 ]; then
	echo "usage: $0 <base> <head>" >&2
	exit 2
fi

base="$1"
head="$2"

if ! git cat-file -e "${head}^{commit}" 2> /dev/null; then
	echo "Unknown head commit “${head}”" >&2
	exit 1
fi

if [ -z "${base}" ] || [[ "${base}" =~ ^0+$ ]] \
	|| ! git cat-file -e "${base}^{commit}" 2> /dev/null; then
	echo "No usable base (“${base}”); running the tests" >&2
	echo "code=true"
	exit 0
fi

# Files the tests don’t read. Anything not listed counts as code, including:
#   .gitattributes    line-ending rules change what the Windows runners check out
#   CMakeLists.txt, tools/**, examples/** (the examples are built and run)
#   ci-matrix.yml, changes.yml, main.yml, develop.yml: the workflows that run
#                     the tests, so a change to them is tested by its own run
docs_only() {
	case "$1" in
		*.md) return 0 ;;
		.github/workflows/doxygen.yml | .github/workflows/release.yml \
			| .github/workflows/version.yml) return 0 ;;
		.github/dependabot.yml | .github/ISSUE_TEMPLATE/*) return 0 ;;
		.gitignore | */.gitignore | .clang-format) return 0 ;;
		docs/*) return 0 ;;    # only built with LBAL_BUILD_DOCS; doxygen.yml covers it
		*) return 1 ;;
	esac
}

# Through a file, so a failing `git diff` stops the script (`set -e` can’t see
# into a process substitution).
list="$(mktemp)"
trap 'rm -f "${list}"' EXIT
git diff -z --name-only --no-renames "${base}" "${head}" -- > "${list}"

code=false
changed=0

while IFS= read -r -d '' file; do
	changed=$((changed + 1))

	if docs_only "${file}"; then
		echo "  docs: ${file}" >&2
	else
		echo "  code: ${file}" >&2
		code=true
	fi
done < "${list}"

echo "${changed} changed file(s) from ${base} to ${head}; code=${code}" >&2
echo "code=${code}"
