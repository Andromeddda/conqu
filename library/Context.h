#pragma once

extern "C"
{
    void*   SetupContext(void* stack, void* func);

    void    SwitchContext(void** from, void** to);
}

