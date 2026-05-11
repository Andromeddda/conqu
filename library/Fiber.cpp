#include "Fiber.h"

#include "Scheduler.h"

void Fiber::Init(Scheduler *sch, Function<void(void)> r, ContextStackView st)
{
    scheduler = sch;
    routine = r;
    stack = st;
    context.Setup(st, this);
}

void Fiber::Run()
{
    routine();
    scheduler->Terminate();
}