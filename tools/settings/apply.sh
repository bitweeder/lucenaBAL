#!/usr/bin/env bash
#
# Lucena Build Abstraction Library
# “tools/settings/apply.sh”
# Copyright © 2026 Lucena
# All Rights Reserved
#
# This file is distributed under the University of Illinois Open Source
# License. See LICENSE.md for details.
#
# Applies lucenaBAL’s GitHub settings with lucenaWorkflows’
# `tools/settings/apply-settings.sh` (see its header for what it does and for
# every option; extra arguments are passed on). Run it by hand from this
# repository, as an administrator, with `--dry-run` first; it’s idempotent.
#
#   - the `version:major`, `version:minor` and `version:none` labels
#   - "Merge Hygiene" on `main`: signed commits, `CI Result` from GitHub
#     Actions (not required to be up to date, since every merge is followed by
#     a bump commit), and a pull request with an approval; the release App and
#     admins bypass it
#   - "No force pushes or deletions" on `main`, which nobody bypasses
#   - "Release Tags" on `v*`: only the App and admins may create them, and
#     nobody may move or delete them
#   These are lucenaBAL's original rulesets, now the standard for every
#   project; see `apply-settings.sh`'s header for why each rule is there.
#   - Pages built from Actions (`doxygen.yml`), and the Pages URL as the
#     repository's website, with its description
#   lucenaBAL is public. The base script reads the visibility and the owner's
#   plan each time and applies only what GitHub offers, so on a private
#   repository it would skip Pages (unpublishing the site), secret scanning
#   and, on the Free plan, the rulesets; see "Public and private
#   repositories" in its header. `--visibility public|private` changes the
#   visibility and applies what fits in one run.
#   - lucenaWorkflows' shared repository settings (since its v2): head
#     branches deleted once merged; no wiki or Projects; Dependabot alerts
#     and security updates, and secret scanning with push protection; and a
#     read-only `GITHUB_TOKEN` by default that can't approve pull requests.
#     Every workflow here states the permissions it needs.
#
# The rulesets let the release App bypass them. It's `lucena-release`, shared
# by every Lucena project, named here by its App ID, 6029695 (on the App's
# settings page). The ID never changes, and a private App's slug usually can't
# be looked up with `gh`'s own login, even by its owner. Override the ID with
# `LBAL_RELEASE_APP_ID`, or name the App by slug with `LBAL_RELEASE_APP_SLUG`;
# an `--app-id` or `--app-slug` argument overrides both. Its credentials are
# already stored as
# `LBAL_RELEASE_APP_CLIENT_ID` and `LBAL_RELEASE_APP_PRIVATE_KEY`; to replace
# them, add `--secret LBAL_RELEASE_APP_PRIVATE_KEY=@<file>.pem` and the like.
# The test-mode variables for `main.yml` go in the same way, e.g.
# `--var LBAL_FALSE_POSITIVE_TEST_STANDARDS='17;20;23;latest'`.
#
# After it runs, remove the classic branch protection on `main`, which the
# ruleset replaces: classic protection can't let an App bypass required
# checks.
#
# The script is downloaded at lucenaWorkflows v2 (override with
# LUCENA_WORKFLOWS_REF), or taken from a local checkout in
# LUCENA_WORKFLOWS_DIR.

set -euo pipefail

if [ -n "${LUCENA_WORKFLOWS_DIR:-}" ]; then
	script="${LUCENA_WORKFLOWS_DIR}/tools/settings/apply-settings.sh"
else
	script="$(mktemp)"
	trap 'rm -f "${script}"' EXIT
	gh api -H "Accept: application/vnd.github.raw+json" \
		"repos/bitweeder/lucenaWorkflows/contents/tools/settings/apply-settings.sh?ref=${LUCENA_WORKFLOWS_REF:-v2}" \
		> "${script}"
fi

args=(
	--pages
	--description "C++ utility library providing build platform, compiler, and Standard Library feature detection"
	--pages-homepage
)

# The App, unless the arguments name it already.
named=false

for arg in "$@"; do
	case "${arg}" in
		--app-id | --app-slug) named=true ;;
	esac
done

if [ "${named}" = "false" ]; then
	if [ -n "${LBAL_RELEASE_APP_SLUG:-}" ] && [ -z "${LBAL_RELEASE_APP_ID:-}" ]; then
		args+=(--app-slug "${LBAL_RELEASE_APP_SLUG}")
	else
		args+=(--app-id "${LBAL_RELEASE_APP_ID:-6029695}")
	fi
fi

bash "${script}" "${args[@]}" "$@"
