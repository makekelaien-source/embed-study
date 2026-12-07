/* Teacher observation example; task: build and locate ELF/map. */
volatile unsigned int count = 5u;
volatile unsigned int faults;
int main(void)
{
    count = 9u;
    faults = 3u;
    for (;;) {
    }
}
