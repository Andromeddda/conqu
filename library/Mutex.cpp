#include "Mutex.h"
#include "Futex.h"
#include "UserspaceTime.h"

static constexpr const uint32_t state_unlocked = 0;
static constexpr const uint32_t state_locked = 1;

Mutex::~Mutex()
{
    while (wakers_.load())
    {
        /* Do not delete until every unlock finished. */
        Pause();
    }
}

void Mutex::Lock()
{
    while (!TryLock())
    {
        waiters_++;

        if (futex_word_.load() == state_locked)
            FutexWait(futex_word_, state_locked);

        waiters_--;
    }
}

void Mutex::Unlock()
{
    /*
     *  Use wakers count to prevent Unlock() and ~Mutex() from data racing.
     *
     *  Scenario:
     *      T1:                  T2:
     *  
     *      call Lock
     *      call Unlock:
     *        store(unlocked)
     *                           call Lock
     *                           call Unlock
     *                           call ~Mutex
     *        waiters_.load() <- READS DELETED DATA
    */

    wakers_++;

    futex_word_.store(state_unlocked);
    
    /* 
        Use waiters count to not waste a futex syscall in case no one is waiting 
    */
   
    if (waiters_.load())
        FutexWake(futex_word_, 1);


    wakers_--;
}

bool Mutex::TryLock()
{
    /*
        The logic here:

        if state == UNLOCKED
            state:= LOCKED
            return true
        else
            return false

        which is exactly what Compare & Exchange do atomically
    */

    uint32_t expected = state_unlocked;
    return futex_word_.compare_exchange_strong(expected, state_locked);
}

void Mutex::lock() 
{
    Lock();
}

void Mutex::unlock()
{
    Unlock();
}

