#include <stdio.h>

#include "CosmoMath/Core/Types.h"

#define CM_TEST_ASSERT(condition) \
    do { \
        if (!(condition)) { \
            printf("FAILED: %s (line %d)\n", \
                   #condition, __LINE__); \
            return 1; \
        } \
    } while (0)

int main(void)
{
    CM_TEST_ASSERT(sizeof(CM_Float32) == 4);
    CM_TEST_ASSERT(sizeof(CM_Float64) == 8);

    CM_TEST_ASSERT(sizeof(CM_Int8) == 1);
    CM_TEST_ASSERT(sizeof(CM_Int16) == 2);
    CM_TEST_ASSERT(sizeof(CM_Int32) == 4);
    CM_TEST_ASSERT(sizeof(CM_Int64) == 8);

    CM_TEST_ASSERT(sizeof(CM_UInt8) == 1);
    CM_TEST_ASSERT(sizeof(CM_UInt16) == 2);
    CM_TEST_ASSERT(sizeof(CM_UInt32) == 4);
    CM_TEST_ASSERT(sizeof(CM_UInt64) == 8);

    CM_TEST_ASSERT(sizeof(bool) == 1);

    printf("All Core type tests passed.\n");

    return 0;
}
