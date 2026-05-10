#pragma once

#include <cinttypes>
#include <atomic>

long FutexWait(std::atomic<uint32_t> &futex_word, uint32_t expected);

long FutexWake(std::atomic<uint32_t> &futex_word, uint32_t count);

// Gather statistic about futex syscall

int FutexWaitCount();

int FutexWakeCount();

void ResetFutexCount();
