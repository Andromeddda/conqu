#include <gtest/gtest.h>
#include "Function.h"

TEST(Function, DefaultConstructor)
{
    Function<int(int)> empty_func;

    ASSERT_EQ(0, empty_func(1));
}

TEST(Function, Constructor)
{
    Function<int(int)> add_one = [](int a){ 
        return a + 1; 
    };

    ASSERT_EQ(2, add_one(1));
}

TEST(Function, Copy)
{
    Function<int(int)> add_one = [](int a){ 
        return a + 1; 
    };

    Function<int(int)> copy = add_one;

    ASSERT_EQ(2, add_one(1));
    ASSERT_EQ(2, copy(1));
}

TEST(Function, Move)
{
    Function<int(int)> add_one = [](int a){ 
        return a + 1; 
    };

    Function<int(int)> copy = std::move(add_one);

    ASSERT_NE(2, add_one(1));
    ASSERT_EQ(2, copy(1));
}

TEST(Function, Capture)
{
    int a = 1;

    Function<int(void)> add_one = [&](){ 
        return a + 1; 
    };

    ASSERT_EQ(2, add_one());
}
