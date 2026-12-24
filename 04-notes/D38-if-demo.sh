day=3
hour=14
if test "$day" -eq 6 || test "$day" -eq 7
then
    echo WEEKEND
elif test "$day" -eq 3 && test "$hour" -eq 14
then
    echo MEETING
else
    echo WORK
fi
