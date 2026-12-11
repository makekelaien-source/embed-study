# D32｜输入输出判别题（未作答）

六题均为本次主动诊断，不自动等同延迟复测。每题独立从相同初态开始，不承接前题改动。采用本课Bash默认选项。source文件三行A、B、C；first一行old-first；second一行old-second；result与missing不存在。所有路径为当前目录，读写权限正常。空文件是没有正文，不等于一行数字0。以下每条都是待判断说法（可能错误），不是标准答案。判断每条说法对错；错的给正确结果，无须执行或改源文件。

1. wc -l < source > result。说法：source不变，result中是一行3，屏幕不显示计数。
2. echo hello > first > second。说法：first和second最终都保存一行hello。
3. echo hello > first | wc -l > result。说法：first中是一行hello，result中是一行1。
4. echo hello | wc -l < source > result。说法：result中是一行3，而不是1。
5. grep Z source > first 2> second。说法：没有找到Z，所以second中会保存一条“没有匹配”的错误说明。
6. grep A source missing > first 2> second。说法：first和second都可能有内容，本例退出状态仍为2。

教师六题独立临时目录预检通过，答案尚未展示，见D32-io-judgement-preflight.json（教师答案预检，不并为学生已学答案）。
