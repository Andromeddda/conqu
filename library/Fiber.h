#pragma once

#include "Function.h"
#include "Context.h"

/* Forward declaration */
class Scheduler;

struct Fiber
{
    Scheduler *             scheduler;
    Context                 context;
    ContextStackView        stack;
    Function<void(void)>    routine;

    void Init(Scheduler* scheduler, Function<void(void)> routine, ContextStackView stack);

    void Run();
};