#include "Mutex.h"
#include "Futex.h"

static constexpr const uint32_t state_unlocked = 0;
static constexpr const uint32_t state_locked = 1;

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
    futex_word_.store(state_unlocked);
    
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

    uint32_t expected = state_unlocked;
    return futex_word_.compare_exchange_strong(expected, state_locked);
}
