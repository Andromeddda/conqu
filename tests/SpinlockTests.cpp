#include <gtest/gtest.h>
#include "Spinlock.h"

TEST(Spinlock, LockUnlock) 
{
  Spinlock sl;

  sl.Lock();
  sl.Unlock();

  sl.Lock();
  sl.Unlock();

  ASSERT_TRUE(sl.TryLock());
}