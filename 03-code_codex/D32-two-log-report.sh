# 教师准备：新题工作目录与学生上一题已通过的发布部分。
cd /home/box/d32-two-logs

# STUDENT BEGIN
grep WARN node-a.log node-b.log > matches 2> errors
status=$?
# STUDENT END

if test "$status" -eq 2
then
    echo read-error
    exit 2
else
    wc -l < matches > draft
    status2=$?
    if test "$status2" -eq 0
    then
    mv draft report
    else
    echo count-error
    exit 3
    fi
fi
