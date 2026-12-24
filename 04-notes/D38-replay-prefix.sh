set +e
set -o pipefail
grep 'motion=on' motion.log 2>read.err | wc -l > draft.txt
search=${PIPESTATUS[0]} count=${PIPESTATUS[1]}
printf 'search=%s count=%s\n' "$search" "$count"
