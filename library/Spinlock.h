#pragma once

#include <atomic>

class Spinlock
{
public:
    void Lock();

    void Unlock();

    bool TryLock();
private:
    std::atomic<bool> locked_;
};