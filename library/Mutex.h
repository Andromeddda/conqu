#pragma once

#include <cinttypes>
#include <atomic>

class Mutex
{
public:
    void Lock();
    
    void Unlock();

    bool TryLock();

private:
    std::atomic<uint32_t> waiters_{0};
    std::atomic<uint32_t> futex_word_{0};
};