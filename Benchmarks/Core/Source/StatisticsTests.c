
#include "CosmoMathBenchmark/Statistics.h"

#include <math.h>
#include <stdio.h>
#include <float.h>

#define CHECK(condition, code) \
    do { if (!(condition)) return (code); } while (0)

static bool Near(double a, double b)
{
    return fabs(a - b) <= 1.0e-10;
}

int main(void)
{
    CM_BenchmarkStatistics result;

    /* Odd sample count */
    const double odd_samples[] = {
        5.0, 1.0, 9.0, 3.0, 7.0
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            odd_samples, 5, &result), 1);

    CHECK(Near(result.minimum, 1.0), 2);
    CHECK(Near(result.maximum, 9.0), 3);
    CHECK(Near(result.mean, 5.0), 4);
    CHECK(Near(result.median, 5.0), 5);
    CHECK(Near(result.standard_deviation, sqrt(8.0)), 6);

    /* Input must remain unchanged */
    CHECK(odd_samples[0] == 5.0, 7);
    CHECK(odd_samples[1] == 1.0, 8);

    /* Even sample count */
    const double even_samples[] = {
        10.0, 2.0, 8.0, 4.0
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            even_samples, 4, &result), 9);

    CHECK(Near(result.minimum, 2.0), 10);
    CHECK(Near(result.maximum, 10.0), 11);
    CHECK(Near(result.mean, 6.0), 12);
    CHECK(Near(result.median, 6.0), 13);
    CHECK(Near(result.standard_deviation, sqrt(10.0)), 14);

    /* Single sample */
    const double single_sample[] = { 42.0 };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            single_sample, 1, &result), 15);

    CHECK(Near(result.minimum, 42.0), 16);
    CHECK(Near(result.maximum, 42.0), 17);
    CHECK(Near(result.mean, 42.0), 18);
    CHECK(Near(result.median, 42.0), 19);
    CHECK(Near(result.standard_deviation, 0.0), 20);

    /* Negative samples */
    const double negative_samples[] = {
        -5.0, -1.0, -3.0
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            negative_samples, 3, &result), 21);

    CHECK(Near(result.minimum, -5.0), 22);
    CHECK(Near(result.maximum, -1.0), 23);
    CHECK(Near(result.mean, -3.0), 24);
    CHECK(Near(result.median, -3.0), 25);

    /* Large finite values must not overflow the mean */
    const double large_samples[] = {
        DBL_MAX, DBL_MAX
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            large_samples, 2, &result), 31);

    CHECK(result.minimum == DBL_MAX, 32);
    CHECK(result.maximum == DBL_MAX, 33);
    CHECK(result.mean == DBL_MAX, 34);
    CHECK(result.median == DBL_MAX, 35);
    CHECK(result.standard_deviation == 0.0, 36);

    /* Opposite-sign extreme values */
    const double opposite_extremes[] = {
        DBL_MAX, -DBL_MAX
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            opposite_extremes, 2, &result), 37);

    CHECK(result.minimum == -DBL_MAX, 38);
    CHECK(result.maximum == DBL_MAX, 39);
    CHECK(result.mean == 0.0, 40);
    CHECK(result.median == 0.0, 41);
    CHECK(result.standard_deviation == DBL_MAX, 42);

    /* Large values with a small representable difference */
    const double mixed_large_samples[] = {
        DBL_MAX, DBL_MAX * 0.5
    };

    CHECK(
        CM_BenchmarkStatistics_Calculate(
            mixed_large_samples, 2, &result), 43);

    CHECK(result.minimum == DBL_MAX * 0.5, 44);
    CHECK(result.maximum == DBL_MAX, 45);
    CHECK(result.mean > 0.0, 46);
    CHECK(isfinite(result.standard_deviation), 47);

    /* Invalid inputs */
    CHECK(
        !CM_BenchmarkStatistics_Calculate(
            NULL, 1, &result), 26);

    CHECK(
        !CM_BenchmarkStatistics_Calculate(
            odd_samples, 0, &result), 27);

    CHECK(
        !CM_BenchmarkStatistics_Calculate(
            odd_samples, 5, NULL), 28);

    const double nan_samples[] = {
        1.0, NAN, 3.0
    };

    CHECK(
        !CM_BenchmarkStatistics_Calculate(
            nan_samples, 3, &result), 29);

    const double infinity_samples[] = {
        1.0, INFINITY, 3.0
    };

    CHECK(
        !CM_BenchmarkStatistics_Calculate(
            infinity_samples, 3, &result), 30);

    printf("Benchmark statistics tests passed.\n");

    return 0;
}
