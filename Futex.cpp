#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>
#include "Futex.h"

static int futex(uint32_t *uaddr, int op, uint32_t val, 
    const struct timespec *timeout, uint32_t *uaddr2, uint32_t val3)
{
    return syscall(SYS_futex, uaddr, op, val, timeout, uaddr2, val3);
}

long FutexWait(std::atomic<uint32_t> &futex_word, uint32_t expected)
{
    return futex((uint32_t *)&futex_word, FUTEX_WAIT, expected, nullptr, nullptr, 0);
}

long FutexWake(std::atomic<uint32_t> &futex_word, uint32_t count)
{
        return futex((uint32_t *)&futex_word, FUTEX_WAKE, count, nullptr, nullptr, 0);

}
