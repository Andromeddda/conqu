#include "UserspaceTime.h"
#include <time.h>
#include <immintrin.h>
#include <x86intrin.h>
#include <cstddef>


static inline size_t RDTSC()
{
    return __rdtsc();
}

size_t GetRealTimeNanoseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec * ONE_SECOND + ts.tv_nsec;  
}

size_t GetProcessTimeNanoseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
    return ts.tv_sec * ONE_SECOND + ts.tv_nsec;  
}

size_t GetThreadTimeNanoseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    return ts.tv_sec * ONE_SECOND + ts.tv_nsec;  
}

