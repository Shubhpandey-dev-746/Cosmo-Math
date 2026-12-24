
#define _POSIX_C_SOURCE 200809L

#include "CosmoMathBenchmark/Timer.h"

#include <math.h>
#include <time.h>

/* ============================================================
 * Internal Clock
 * ============================================================ */

#define CM_BENCHMARK_NANOSECONDS_PER_SECOND 1000000000ULL

static bool CM_BenchmarkTimer_GetTicks(uint64_t* ticks)
{
    if (ticks == NULL)
        return false;

    struct timespec time;

    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0)
        return false;

    if (time.tv_sec < 0 || time.tv_nsec < 0)
        return false;

    *ticks =
        (uint64_t)time.tv_sec *
        CM_BENCHMARK_NANOSECONDS_PER_SECOND +
        (uint64_t)time.tv_nsec;

    return true;
}

/* ============================================================
 * Timer API
 * ============================================================ */

void CM_BenchmarkTimer_Init(CM_BenchmarkTimer* timer)
{
    if (timer == NULL)
        return;

    timer->start_ticks = 0;
    timer->end_ticks = 0;
    timer->ticks_per_second = 0;
    timer->is_running = false;
}

bool CM_BenchmarkTimer_Start(CM_BenchmarkTimer* timer)
{
    if (timer == NULL || timer->is_running)
        return false;

    uint64_t ticks;

    if (!CM_BenchmarkTimer_GetTicks(&ticks))
        return false;

    timer->start_ticks = ticks;
    timer->end_ticks = ticks;

    timer->ticks_per_second =
        CM_BENCHMARK_NANOSECONDS_PER_SECOND;

    timer->is_running = true;

    return true;
}

bool CM_BenchmarkTimer_Stop(CM_BenchmarkTimer* timer)
{
    if (timer == NULL || !timer->is_running)
        return false;

    uint64_t ticks;

    if (!CM_BenchmarkTimer_GetTicks(&ticks))
        return false;

    if (ticks < timer->start_ticks)
        return false;

    timer->end_ticks = ticks;
    timer->is_running = false;

    return true;
}

double CM_BenchmarkTimer_GetElapsedSeconds(
    const CM_BenchmarkTimer* timer)
{
    if (timer == NULL ||
        timer->is_running ||
        timer->ticks_per_second == 0 ||
        timer->end_ticks < timer->start_ticks)
    {
        return NAN;
    }

    uint64_t elapsed_ticks =
        timer->end_ticks - timer->start_ticks;

    return (double)elapsed_ticks /
           (double)timer->ticks_per_second;
}
