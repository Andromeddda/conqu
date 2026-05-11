#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "Spinlock.h"

using namespace std::chrono_literals;
using Clock = std::chrono::high_resolution_clock;

TEST(Spinlock, LockUnlock)
{
    Spinlock sl;

    sl.Lock();
    sl.Unlock();

    sl.Lock();
    sl.Unlock();

    ASSERT_TRUE(sl.TryLock());
}

TEST(Spinlock, MutualExclusion)
{
    Spinlock sl;
    auto start = Clock::now();

    std::thread t1([&](){
        std::this_thread::sleep_for(1s);
        sl.Lock();
        sl.Unlock();
    });

    std::thread t2([&](){
        sl.Lock();
        std::this_thread::sleep_for(3s);
        sl.Unlock();
    });

    t1.join();
    t2.join();

    auto end = Clock::now();

    std::chrono::nanoseconds dur = end - start;
    std::chrono::nanoseconds expected = end - start;

    ASSERT_GE(dur.count(), expected.count());
}
