#include "UserspaceTime.h"
#include <time.h>
#include <immintrin.h>
#include <x86intrin.h>
#include <cstddef>


static inline size_t RDTSC()
{
    return __rdtsc();
}

size_t GetProcessTimeNanoseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
    auto dur = std::chrono::seconds(ts.tv_sec) + std::chrono::nanoseconds(ts.tv_nsec);

    return dur.count(); 
}

size_t GetThreadTimeNanoseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    auto dur = std::chrono::seconds(ts.tv_sec) + std::chrono::nanoseconds(ts.tv_nsec);

    return dur.count(); 
}

