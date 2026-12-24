
#ifndef COSMOMATH_BENCHMARK_TIMER_H
#define COSMOMATH_BENCHMARK_TIMER_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CM_BenchmarkTimer
{
    uint64_t start_ticks;
    uint64_t end_ticks;
    uint64_t ticks_per_second;

    bool is_running;
} CM_BenchmarkTimer;

/* Initializes the timer to a safe initial state. */
void CM_BenchmarkTimer_Init(CM_BenchmarkTimer* timer);

/* Starts the timer using a monotonic clock. */
bool CM_BenchmarkTimer_Start(CM_BenchmarkTimer* timer);

/* Stops the timer and records elapsed ticks. */
bool CM_BenchmarkTimer_Stop(CM_BenchmarkTimer* timer);

/* Returns elapsed time in seconds. */
double CM_BenchmarkTimer_GetElapsedSeconds(
    const CM_BenchmarkTimer* timer
);

#ifdef __cplusplus
}
#endif

#endif
