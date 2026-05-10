#pragma once

#include <chrono>
#include <immintrin.h>


/*
    uint64_t max = 18 446 744 073 709 551 615.

    If we measure time in nanoseconds, we can fit maximum of 
    18 446 744 073 seconds.

    When converted in UTC timestamp (since 00:00:00 01.01.1970)
    it is July 21, 2554 at 11:34:33
    
*/

constexpr const size_t ONE_MICROSECOND  = 1000LLU;
constexpr const size_t ONE_MILLISECOND  = 1000LLU * ONE_MICROSECOND;
constexpr const size_t ONE_SECOND       = 1000LLU * ONE_MILLISECOND;
constexpr const size_t ONE_MINUTE       = 60LLU * ONE_SECOND;
constexpr const size_t ONE_HOUR         = 60LLU * ONE_MINUTE;
constexpr const size_t ONE_DAY          = 24LLU * ONE_HOUR;
constexpr const size_t ONE_WEEK         = 7LLU * ONE_DAY;
constexpr const size_t ONE_YEAR         = 365LLU * ONE_DAY;

__attribute__((always_inline)) inline void Pause()
{
    _mm_pause();
}

static inline size_t RDTSC();

size_t GetRealTimeNanoseconds();

size_t GetProcessTimeNanoseconds();

size_t GetThreadTimeNanoseconds();