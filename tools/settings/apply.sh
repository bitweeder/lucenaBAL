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
#   - a ruleset on `main` requiring `CI Result`, with no deletion or
#     force-push, which the release App may bypass
#   - a ruleset on `v*` tags: only the App (and administrators) may create,
#     move or delete them
#   - Pages built from Actions (`doxygen.yml`)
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
# The script is downloaded at lucenaWorkflows v1 (override with
# LUCENA_WORKFLOWS_REF), or taken from a local checkout in
# LUCENA_WORKFLOWS_DIR.

set -euo pipefail

if [ -n "${LUCENA_WORKFLOWS_DIR:-}" ]; then
	script="${LUCENA_WORKFLOWS_DIR}/tools/settings/apply-settings.sh"
else
	script="$(mktemp)"
	trap 'rm -f "${script}"' EXIT
	gh api -H "Accept: application/vnd.github.raw+json" \
		"repos/bitweeder/lucenaWorkflows/contents/tools/settings/apply-settings.sh?ref=${LUCENA_WORKFLOWS_REF:-v1}" \
		> "${script}"
fi

args=(--pages --admin-bypass always)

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
