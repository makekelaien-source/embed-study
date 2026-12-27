#include "sample.h"

typedef enum { IDLE, WAITING, RECOVERING, FAULT } SampleState;
typedef enum { NONE, START, PUBLISH, DISCARD } Action;
typedef enum { PENDING, DRAIN, EXPIRED } Recovery;

typedef struct {
    SampleState state;
    uint32_t since_ms;
} Sampler;

Recovery decide_recovery(uint32_t since_ms, uint32_t now_ms, int ready);
Action sample_step(Sampler *s, uint32_t now_ms, int request, int ready);
