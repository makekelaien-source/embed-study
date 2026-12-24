current=0
longest=0
while read sample
do
    current=current+1
    if test "$current" -gt "$longest"
    then
        longest=current
    fi
    printf 'current=%s longest=%s'' "$current" "$longest"
done
printf 'result=%s' "$longest"