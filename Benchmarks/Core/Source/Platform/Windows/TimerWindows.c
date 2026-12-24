
#include "CosmoMathBenchmark/Timer.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <math.h>

/* ============================================================
 * Internal Clock
 * ============================================================ */

static bool CM_BenchmarkTimer_GetTicks(uint64_t* ticks)
{
    if (ticks == NULL)
        return false;

    LARGE_INTEGER counter;

    if (!QueryPerformanceCounter(&counter))
        return false;

    if (counter.QuadPart < 0)
        return false;

    *ticks = (uint64_t)counter.QuadPart;

    return true;
}

static bool CM_BenchmarkTimer_GetFrequency(uint64_t* frequency)
{
    if (frequency == NULL)
        return false;

    LARGE_INTEGER value;

    if (!QueryPerformanceFrequency(&value))
        return false;

    if (value.QuadPart <= 0)
        return false;

    *frequency = (uint64_t)value.QuadPart;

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
    uint64_t frequency;

    if (!CM_BenchmarkTimer_GetFrequency(&frequency))
        return false;

    if (!CM_BenchmarkTimer_GetTicks(&ticks))
        return false;

    timer->start_ticks = ticks;
    timer->end_ticks = ticks;
    timer->ticks_per_second = frequency;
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
