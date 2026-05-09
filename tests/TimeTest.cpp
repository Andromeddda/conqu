#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include <atomic>
#include "UserspaceTime.h"

using namespace std::chrono_literals;

TEST(TimeTest, ProcesVSKernel)
{
    size_t start = GetProcessTimeNanoseconds();

    std::this_thread::sleep_for(1s);

    size_t end = GetProcessTimeNanoseconds();

    ASSERT_LT(end - start, ONE_MILLISECOND);
}

TEST(TimeTest, ThreadVSKernel)
{
    size_t start = GetThreadTimeNanoseconds();

    std::this_thread::sleep_for(1s);

    size_t end = GetThreadTimeNanoseconds();

    ASSERT_LT(end - start, ONE_MILLISECOND);
}
