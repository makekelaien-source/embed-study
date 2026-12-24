set +e
set -o pipefail
grep 'motion=on' motion.log 2>read.err | wc -l > draft.txt
total=$? stages="${PIPESTATUS[*]}"
printf 'total=%s stages=%s\n' "$total" "$stages"
exit "$total"
