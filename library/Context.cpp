#include "Context.h"

extern "C"
{
    void*   SetupContext(void* stack, void* func);

    void    SwitchContext(void** from, void** to);
}

void Context::SwitchTo(Context &other)
{
    SwitchContext(&rsp_, &other.rsp_);
}
