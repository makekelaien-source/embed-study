volatile unsigned int notice = 0u;

void wait_notice(void)
{
    while (notice == 0u) {
    }
}
