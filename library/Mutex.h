#pragma once

#include <cinttypes>
#include <atomic>

class Mutex
{
public:
    Mutex() = default;

    ~Mutex();

    // Not copyable
    Mutex(const Mutex& other) = delete;
    Mutex& operator= (const Mutex& other) = delete;

    void Lock();
    void Unlock();
    bool TryLock();

    void lock();
    void unlock();

private:
    std::atomic<uint32_t> wakers_{0};
    std::atomic<uint32_t> waiters_{0};
    std::atomic<uint32_t> futex_word_{0};
};


template <typename Mtx = Mutex>
class LockGuard
{
public:
    LockGuard() = delete;

    LockGuard(Mtx& mutex);
    ~LockGuard();

    // Not copyable
    LockGuard(const LockGuard& other) = delete;
    LockGuard& operator= (const LockGuard& other) = delete;
private:
    Mtx& mutex_;
};

template <typename Mtx>
inline LockGuard<Mtx>::LockGuard(Mtx &mutex)
    : mutex_(mutex)
{
    mutex_.lock();
}

template <typename Mtx>
inline LockGuard<Mtx>::~LockGuard()
{
    mutex_.unlock();
}


template <typename Mtx = Mutex>
class UniqueLock
{
public:
    UniqueLock() = delete;

    UniqueLock(Mtx& mutex);
    ~UniqueLock();

    // Not copyable
    UniqueLock(const UniqueLock& other) = delete;
    UniqueLock& operator= (const UniqueLock& other) = delete;

    void Lock();
    void Unlock();

    void lock();
    void unlock();
private:
    Mtx& mutex_;
    bool locked = false;
};


template <typename Mtx>
inline UniqueLock<Mtx>::UniqueLock(Mtx &mutex)
    : mutex_(mutex)
{
    mutex_.lock();
    locked = true;
}

template <typename Mtx>
UniqueLock<Mtx>::~UniqueLock()
{
    if (locked)
    {
        mutex_.unlock();
        locked = false;
    }       
}

template <typename Mtx>
void UniqueLock<Mtx>::Lock()
{
    mutex_.lock();
    locked = true;
}

template <typename Mtx>
void UniqueLock<Mtx>::Unlock()
{
    mutex_.unlock();
    locked = false;
}

template <typename Mtx>
inline void UniqueLock<Mtx>::lock()
{
    mutex_.lock();
}

template <typename Mtx>
inline void UniqueLock<Mtx>::unlock()
{
    mutex_.unlock();
}

