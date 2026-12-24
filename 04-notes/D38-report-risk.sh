set +e
set -o pipefail
grep 'motion=on' 2>read.err < motion.log | wc -l > report.txt
printf 'total=%s stages=%s\n' "$?" "${PIPESTATUS[*]}"
