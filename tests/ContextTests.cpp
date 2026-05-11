#include <gtest/gtest.h>
#include <cstdlib>
#include <vector>
#include "Scheduler.h"


TEST(Context, Simple)
{
    static std::vector<int> seq;

    RunScheduler([&](){

        Spawn([&](){
            seq.push_back(2);
            Yield();
            seq.push_back(4);
        });

        seq.push_back(1);
        Yield();
        seq.push_back(3);
        Yield();
        seq.push_back(5);

    });
    
    ASSERT_EQ(seq[0], 1);
    ASSERT_EQ(seq[1], 2);
    ASSERT_EQ(seq[2], 3);
    ASSERT_EQ(seq[3], 4);
    ASSERT_EQ(seq[4], 5);
}