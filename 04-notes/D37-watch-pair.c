volatile unsigned pulse[2] = {1500, 1500};

int main(void)
{
    unsigned pitch = 1200;
    unsigned roll = 1500;
    pulse[0] = pitch;
    pulse[1] = roll;
    pulse[1] = pitch;
    return 0;
}
