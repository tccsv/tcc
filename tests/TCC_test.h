#ifndef TCC__TEST_H
#define TCC__TEST_H

#include <stdio.h>

// Проверка условия. Вместо assert: в Release он отключён (NDEBUG)
#define TCC_TEST_CHECK(condition) \
    do \
    { \
        if (!(condition)) \
        { \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            return 1; \
        } \
    } while (0)

#endif
