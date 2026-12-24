current=0
longest=0
while read sample
do
    if test "$sample" -eq 1
    then
        current=$((current+1))
        if test "$current" -gt "$longest"
        then
            longest=$current
        fi
    elif test "$sample" -eq 0
    then
        current=0
    fi
    printf 'current=%s longest=%s' "$current" "$longest"
done
printf 'result=%s' "$longest"