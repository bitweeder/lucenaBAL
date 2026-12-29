#!/usr/bin/env bash
#
# Lucena Build Abstraction Library
# “tools/settings/apply.sh”
# Copyright © 2018 Lucena
#
# Applies this repository’s GitHub settings with lucenaWorkflows’
# `tools/settings/apply-settings.sh`; see that script’s header for what it
# does and for every option. Besides its standard rulesets and shared
# repository settings, this passes the repository’s description,
# and turns on Pages with its URL as the website.
#
# What applies depends on the visibility and the owner’s plan, which the
# script reads each time: a private repository gets no Pages site (it would
# be public, and `docs.yml` never deploys a private repository’s docs), and on
# the Free plan no rulesets or `release` environment, and never secret
# scanning in a personal account. To make the repository public or private, run
# this with `--visibility public` or `--visibility private`, which changes it
# and then applies what fits. Extra arguments are passed on. Run it by hand
# from this repository once it’s on GitHub, as an administrator, with
# `--dry-run` first. It’s idempotent.
#
# The release workflows need the App’s credentials, which go in the `release`
# environment, where only the default branch’s runs can read them, e.g.:
#
#   tools/settings/apply.sh --env-secret RELEASE_APP_CLIENT_ID=<client-id> \
#     --env-secret RELEASE_APP_PRIVATE_KEY=@<app>.private-key.pem
#
# Keep `--secret`, which makes a repository secret, for low-privilege tokens
# that CI needs on every branch: a workflow on any branch can read those.
#
# The rulesets let only the release App push to the main branch; it’s named
# below by its numeric App ID (on its settings page), which never changes. A private App
# usually can’t be looked up by slug with `gh`’s own login. An `--app-id` or
# `--app-slug` argument overrides it.
#
# The script is downloaded at lucenaWorkflows v3 (override with
# LUCENA_WORKFLOWS_REF), or taken from a local checkout in
# LUCENA_WORKFLOWS_DIR.

set -euo pipefail

if [ -n "${LUCENA_WORKFLOWS_DIR:-}" ]; then
	script="${LUCENA_WORKFLOWS_DIR}/tools/settings/apply-settings.sh"
else
	script="$(mktemp)"
	trap 'rm -f "${script}"' EXIT
	gh api -H "Accept: application/vnd.github.raw+json" \
		"repos/bitweeder/lucenaWorkflows/contents/tools/settings/apply-settings.sh?ref=${LUCENA_WORKFLOWS_REF:-v3}" \
		> "${script}"
fi

args=()

# The App, unless the arguments name it already.
named=false

for arg in "$@"; do
	case "${arg}" in
		--app-id | --app-slug) named=true ;;
	esac
done

if [ "${named}" = "false" ]; then
	args+=(--app-id "6029695")
fi
# shellcheck disable=SC2016 # the description is literal text
args+=(--description 'C++ utility library providing build platform, compiler, and Standard Library feature detection')
args+=(--pages)
args+=(--pages-homepage)

bash "${script}" "${args[@]+"${args[@]}"}" "$@"
