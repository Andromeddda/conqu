#include "StackView.h"
#include <sys/mman.h>
#include <unistd.h>

void* allocate_stack_mmap(size_t size) 
{
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size == -1) 
        page_size = 4096;
    
    size_t aligned_size = (size + page_size - 1) & ~(page_size - 1);
    
    void* stack = mmap(nullptr, aligned_size, 
                       PROT_READ | PROT_WRITE | PROT_EXEC,
                       MAP_PRIVATE | MAP_ANONYMOUS,
                       -1, 0);
    
    if (stack == MAP_FAILED) {
        return nullptr;
    }

    mprotect(stack, page_size, PROT_NONE);
    
    return stack;
}