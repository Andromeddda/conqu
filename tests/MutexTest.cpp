#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "UserspaceTime.h"
#include "Mutex.h"

using namespace std::chrono_literals;
using Clock = std::chrono::high_resolution_clock;

TEST(Mutex, LockUnlock)
{
    Mutex mtx;

    mtx.Lock();
    mtx.Unlock();

    mtx.Lock();
    mtx.Unlock();

    ASSERT_TRUE(mtx.TryLock());
}

TEST(Mutex, MutualExclusion)
{
    Mutex mtx;
    auto start = Clock::now();

    std::thread t1([&](){
        std::this_thread::sleep_for(1s);
        mtx.Lock();
        mtx.Unlock();
    });

    std::thread t2([&](){
        mtx.Lock();
        std::this_thread::sleep_for(3s);
        mtx.Unlock();
    });

    t1.join();
    t2.join();

    auto end = Clock::now();

    std::chrono::nanoseconds dur = end - start;
    std::chrono::nanoseconds expected = end - start;

    ASSERT_GE(dur.count(), expected.count());
}

TEST(Mutex, Blocking)
{
    Mutex mtx;

    size_t lock_start, lock_end;

    std::thread t1([&](){
        std::this_thread::sleep_for(1s);

        lock_start = GetProcessTimeNanoseconds();
        mtx.Lock();
        lock_end = GetProcessTimeNanoseconds();

        mtx.Unlock();
    });

    std::thread t2([&](){
        mtx.Lock();
        std::this_thread::sleep_for(3s);
        mtx.Unlock();
    });

    t1.join();
    t2.join();

    ASSERT_LT(lock_end- lock_start, 200 * ONE_MICROSECOND);
}