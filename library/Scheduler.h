#pragma once

#include <list>
#include <vector>

#include "Context.h"
#include "Function.h"

/* forward declaration */
class Fiber; 

class Scheduler
{
public:
    void    Run(Function<void(void)> initial);
    Fiber*  Spawn(Function<void(void)> routine); 
    void    Yield();
    void    Terminate();

    static Scheduler* Current();
private:
    void    RunLoop();

    Context                 scheduler_context_;
    std::list<Fiber*>       task_queue_;
    Function<void(Fiber*)>  handler_;
    Fiber*                  running_ = nullptr;
};

void RunScheduler(Function<void(void)> initial);
void Spawn(Function<void(void)> routine); 
void Yield(); 
