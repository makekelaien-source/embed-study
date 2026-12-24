set +e
set -o pipefail
grep 'motion=on' motion.log 2>read.err | wc -l > draft.txt
printf 'total=%s stages=%s\n' "$?" "${PIPESTATUS[*]}"
