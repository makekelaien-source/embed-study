if test "$count" -eq 1 && test "$search" -eq 2
then
    exit 4
elif test "$search" -eq 2
then
    exit 2
elif test "$count" -eq 1 && test "$search" -eq 1
then
    exit 3
elif test "$search" -eq 0 || test "$search" -eq 1
then
    exit 0
fi