
#include "CosmoMathBenchmark/Timer.h"

#include <math.h>
#include <stdio.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

int main(void)
{
    CM_BenchmarkTimer timer;

    /* Initialization */
    CM_BenchmarkTimer_Init(&timer);

    CHECK(!timer.is_running, 1);
    CHECK(timer.start_ticks == 0, 2);
    CHECK(timer.end_ticks == 0, 3);
    CHECK(timer.ticks_per_second == 0, 4);

    /* Invalid operations */
    CHECK(!CM_BenchmarkTimer_Stop(&timer), 5);
    CHECK(isnan(
        CM_BenchmarkTimer_GetElapsedSeconds(&timer)), 6);

    /* Start */
    CHECK(CM_BenchmarkTimer_Start(&timer), 7);
    CHECK(timer.is_running, 8);

    /* Starting twice must fail */
    CHECK(!CM_BenchmarkTimer_Start(&timer), 9);

    /* Stop */
    CHECK(CM_BenchmarkTimer_Stop(&timer), 10);
    CHECK(!timer.is_running, 11);

    /* Elapsed time must be valid */
    double elapsed =
        CM_BenchmarkTimer_GetElapsedSeconds(&timer);

    CHECK(isfinite(elapsed), 12);
    CHECK(elapsed >= 0.0, 13);

    /* Restart after stopping */
    CHECK(CM_BenchmarkTimer_Start(&timer), 14);
    CHECK(CM_BenchmarkTimer_Stop(&timer), 15);

    /* Null pointer handling */
    CM_BenchmarkTimer_Init(NULL);
    CHECK(!CM_BenchmarkTimer_Start(NULL), 16);
    CHECK(!CM_BenchmarkTimer_Stop(NULL), 17);
    CHECK(isnan(
        CM_BenchmarkTimer_GetElapsedSeconds(NULL)), 18);

    printf("Benchmark timer tests passed.\\n");

    return 0;
}
