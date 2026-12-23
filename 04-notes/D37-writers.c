volatile unsigned pulse[2] = {1500, 1500};

void apply(unsigned pitch, unsigned roll)
{
    pulse[0] = pitch;
    pulse[1] = roll;
}

void roll_task(void)
{
    apply(pulse[0], 1700);
}

void pitch_task(unsigned saved_roll)
{
    apply(1200, saved_roll);
}

int main(void)
{
    unsigned saved_roll = pulse[1];
    roll_task();
    pitch_task(saved_roll);
    return 0;
}
