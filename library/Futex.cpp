#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>
#include "Futex.h"


static int futex_wake_count = 0;
static int futex_wait_count = 0;


static int futex(uint32_t *uaddr, int op, uint32_t val, 
    const struct timespec *timeout, uint32_t *uaddr2, uint32_t val3)
{
    return syscall(SYS_futex, uaddr, op, val, timeout, uaddr2, val3);
}

long FutexWait(std::atomic<uint32_t> &futex_word, uint32_t expected)
{
    ++futex_wait_count;
    return futex((uint32_t *)&futex_word, FUTEX_WAIT, expected, nullptr, nullptr, 0);
}

long FutexWake(std::atomic<uint32_t> &futex_word, uint32_t count)
{
    futex_wake_count += count;
    return futex((uint32_t *)&futex_word, FUTEX_WAKE, count, nullptr, nullptr, 0);
}


int FutexWaitCount()
{
    return futex_wait_count;
}

int FutexWakeCount()
{
    return futex_wake_count;
}

void ResetFutexCount()
{
    futex_wait_count = 0;
    futex_wake_count = 0;
}
