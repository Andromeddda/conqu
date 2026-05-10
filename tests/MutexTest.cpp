#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "UserspaceTime.h"
#include "Mutex.h"
#include "Futex.h"

using namespace std::chrono_literals;
using Clock = std::chrono::high_resolution_clock;

#if defined(__has_feature) && __has_feature(thread_sanitizer)
    #define TSAN_ENABLED 1
#elif defined(__SANITIZE_THREAD__)
    #define TSAN_ENABLED 1
#else
    #error "Mutex tests should be run with thread sanitizer"
#endif

extern "C" 
{
    void __tsan_on_report() 
    {
        FAIL() << "ThreadSanitizer found data race!";
    }
}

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

    auto end = Clock::now();

    t2.join();

    std::chrono::nanoseconds dur = end - start;
    std::chrono::nanoseconds expected = end - start;

    ASSERT_GE(dur.count(), expected.count());
}

TEST(Mutex, Blocking)
{
    Mutex mtx;

    size_t lock_real_start, lock_real_end;
    size_t lock_start, lock_end;

    std::thread t1([&](){
        std::this_thread::sleep_for(1s);

        lock_start = GetProcessTimeNanoseconds();
        lock_real_start = GetRealTimeNanoseconds();
        mtx.Lock();
        lock_real_end = GetRealTimeNanoseconds();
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

    ASSERT_GE(lock_real_start - lock_real_end, 3 * ONE_SECOND);
    ASSERT_LT(lock_end - lock_start, 200 * ONE_MILLISECOND);
}

TEST(Mutex, NoFutex)
{
    Mutex mtx;
    ResetFutexCount();

    mtx.Lock();
    mtx.Unlock();

    mtx.Lock();
    mtx.Unlock();

    ASSERT_EQ(0, FutexWaitCount());
    ASSERT_EQ(0, FutexWakeCount());
}

TEST(Mutex, Destructor)
{
    for (int i = 0; i < 10; i++)
    {
        Mutex* mtx = new Mutex();

        bool event = false;

        std::thread t1([mtx, &event](){
            std::this_thread::sleep_for(1ms);

            LockGuard<> lg{*mtx};
            event = true;
        });

        while (true)
        {
            std::this_thread::yield();

            LockGuard<> lg(*mtx);
            if (event)
            {
                delete mtx;
                break;
            }
        }

        t1.join();
    }
}