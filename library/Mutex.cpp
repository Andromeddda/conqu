#include "Mutex.h"
#include "Futex.h"

void Mutex::Lock()
{
    /* The fast way */
    if (TryLock())
        return;

    /* The long way */ 
    while (true)
    {
        waiters_++;

        if (futex_word_.load() == 1)
            FutexWait(futex_word_, 1);

        waiters_--;

        if (TryLock())
            return;
    }
}

void Mutex::Unlock()
{
    futex_word_.store(0);
    
    /* 
        Use waiters count to not waste a futex syscall in case no one is waiting 
    */
    if (waiters_.load())
        FutexWake(futex_word_, 1);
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

    uint32_t expected = 0;
    return futex_word_.compare_exchange_strong(expected, 1);
}
