#!/usr/bin/env bash
#
# Lucena Build Abstraction Library
# “tools/copier-update.sh”
# Copyright © 2018 Lucena
#
# Runs `copier update` with this project’s answers file. The template
# records its answers in `tools/.copier-answers.yml`, but `copier update`
# reads only `.copier-answers.yml` at the project root unless it is given
# `--answers-file`, so this passes the first of the two that exists; a
# project set up before the move keeps its answers at the root. Every
# argument is passed on, e.g.:
#
#   tools/copier-update.sh --data workflows_ref=v2
#
# Set COPIER to run Copier some other way, e.g. COPIER='pipx run copier'.

set -euo pipefail

cd "$(dirname "$0")/.."

for answers in tools/.copier-answers.yml .copier-answers.yml; do
	if [ -f "${answers}" ]; then
		# shellcheck disable=SC2086 # COPIER may hold a command and its arguments.
		exec ${COPIER:-copier} update --answers-file "${answers}" "$@"
	fi
done

echo "copier-update.sh: found neither tools/.copier-answers.yml nor .copier-answers.yml" >&2
exit 1
