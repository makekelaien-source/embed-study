#!/usr/bin/env bash
set +e
set -o pipefail
cat motion.log 2>read.err | grep 'motion=on' | wc -l
printf 'total=%s stages=%s\n' "$?" "${PIPESTATUS[*]}"
