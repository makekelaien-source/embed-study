current=0
longest=0
while read sample
do
    # STUDENT
    printf 'current=%s longest=%s\n' "$current" "$longest"
done
printf 'result=%s\n' "$longest"
