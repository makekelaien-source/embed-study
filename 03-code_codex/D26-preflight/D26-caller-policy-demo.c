#include <stdio.h>
enum CollectResult { COLLECT_OK, COLLECT_NO_DATA, COLLECT_INACTIVE, COLLECT_BAD_ARGUMENT };
struct SampleStats { int valid_count; int invalid_count; int sum; float average; };
int main(void)
{
    struct SampleStats report = {2, 1, 30, 15.0f};
    struct SampleStats empty = {0};
    enum CollectResult status = COLLECT_BAD_ARGUMENT;
    /* Deliberately obsolete caller policy; not the target solution. */
    if (status != COLLECT_OK) {
        report = empty;
    }
    printf("status=%d old_caller_sum=%d required_preserved_sum=30\n", status, report.sum);
    return !(status == 3 && report.sum == 0);
}
