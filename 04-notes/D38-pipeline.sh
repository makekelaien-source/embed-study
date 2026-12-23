#!/usr/bin/env bash
set +e
set +o pipefail
printf '%s\n' 'motion=off' | grep 'motion=on' | wc -l
printf 'total=%s stages=%s\n' "$?" "${PIPESTATUS[*]}"
set -o pipefail
printf '%s\n' 'motion=off' | grep 'motion=on' | wc -l
printf 'total=%s stages=%s\n' "$?" "${PIPESTATUS[*]}"
