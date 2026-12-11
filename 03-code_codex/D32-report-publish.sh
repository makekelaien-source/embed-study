# 教师准备：复用已讲的搜索、状态保存及计数命令。
# 本文件是交给 Bash 逐行执行的命令文本。
cd /home/box/d32-reports

grep DEBUG events > matches
status=$?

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
