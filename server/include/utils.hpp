#ifndef UTILS_HPP
#define UTILS_HPP

#include <stdio.h>
#include <stdlib.h>

// do-while(0) is the standard idiom that makes a statement-like macro safe to
// use in if/else; cppcoreguidelines-avoid-do-while is disabled in .clang-tidy.
#define ASSERT(condition)                                                                            \
    do                                                                                               \
    {                                                                                                \
        if (!(condition))                                                                            \
        {                                                                                            \
            (void)fprintf(stderr, "assertion failed: %s (%s:%d)\n", #condition, __FILE__, __LINE__); \
            abort();                                                                                 \
        }                                                                                            \
    } while (0)

#endif
