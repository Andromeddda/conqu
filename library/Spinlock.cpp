#include "Spinlock.h"
#include "UserspaceTime.h"

void Spinlock::Lock()
{
    while (locked_.exchange(true))
    {
        /* Backoff */

        /* Do not load the processor */
        Pause();
    }
}

void Spinlock::Unlock()
{
    locked_.store(false);
}

bool Spinlock::TryLock()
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

    bool expected = false;
    return locked_.compare_exchange_strong(expected, true);
}
