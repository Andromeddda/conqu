#include <gtest/gtest.h>
#include <cstdlib>
#include <sys/mman.h>
#include <vector>
#include "Context.h"

static constexpr const size_t STACK_SIZE = 1024*1024;

void* allocate_stack(size_t size) 
{
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size == -1) 
        page_size = 4096;
    
    size_t aligned_size = (size + page_size - 1) & ~(page_size - 1);
    
    void* stack = mmap(NULL, aligned_size, 
                       PROT_READ | PROT_WRITE | PROT_EXEC,
                       MAP_PRIVATE | MAP_ANONYMOUS,
                       -1, 0);
    
    if (stack == MAP_FAILED) {
        return NULL;
    }

    mprotect(stack, page_size, PROT_NONE);
    
    return stack;
}

static void* task_context;
static void* main_context;

static std::vector<int> seq;

TEST(Context, Simple)
{
    uint8_t* stack = (uint8_t *)allocate_stack(STACK_SIZE * sizeof(uint8_t));
    uint8_t* stack_top = stack + STACK_SIZE - 1;

    void (*task)(void) = [](){

        seq.push_back(2);
        
        SwitchContext(&task_context, &main_context);

        seq.push_back(4);

        SwitchContext(&task_context, &main_context);
    };

    task_context = SetupContext((void*)stack_top, (void*)task);

    seq.push_back(1);

    SwitchContext(&main_context, &task_context);

    seq.push_back(3);

    SwitchContext(&main_context, &task_context);

    seq.push_back(5);

    ASSERT_EQ(seq[0], 1);
    ASSERT_EQ(seq[1], 2);
    ASSERT_EQ(seq[2], 3);
    ASSERT_EQ(seq[3], 4);
    ASSERT_EQ(seq[4], 5);
}