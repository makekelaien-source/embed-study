/* Teacher demonstration only; not board firmware. */
unsigned int plain_notice = 0u;
volatile unsigned int irq_notice = 0u;

void wait_plain_notice(void)
{
    while (plain_notice == 0u) {
    }
}

void wait_irq_notice(void)
{
    while (irq_notice == 0u) {
    }
}
