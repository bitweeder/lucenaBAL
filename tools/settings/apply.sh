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
# by every Lucena project; override its slug with `LBAL_RELEASE_APP_SLUG`, or
# give its numeric App ID with `LBAL_RELEASE_APP_ID` instead (both are on the
# App's settings page; the ID survives renaming the App, the slug doesn't).
# Its bot signs the bump commits as `<slug>[bot]`. Its credentials are already
# stored as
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

if [ -n "${LBAL_RELEASE_APP_ID:-}" ]; then
	args+=(--app-id "${LBAL_RELEASE_APP_ID}")
else
	args+=(--app-slug "${LBAL_RELEASE_APP_SLUG:-lucena-release}")
fi

bash "${script}" "${args[@]}" "$@"
