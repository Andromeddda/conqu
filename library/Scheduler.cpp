#include "Scheduler.h"
#include "Fiber.h"


static Scheduler* current_scheduler = nullptr;

void Scheduler::Run(Function<void(void)> initial)
{
    if (current_scheduler)
        return;

    current_scheduler = this;

    /* Enqueue task */
    Spawn(initial);

    /* Start loop */
    RunLoop();

    current_scheduler = nullptr;
}

Fiber *Scheduler::Spawn(Function<void(void)> routine)
{
    /* Allocate resources */

    Fiber* fiber = new Fiber();
    ContextStackView stack = ContextStackView::Allocate();
    fiber->Init(this, routine, stack);

    /* Enqueue */

    task_queue_.push_front(fiber);
    return fiber;
}

void Scheduler::Yield()
{
    handler_ = [this](Fiber* me){
        task_queue_.push_back(me);
    };

    running_->context.SwitchTo(scheduler_context_);
}

void Scheduler::Terminate()
{
    handler_ = [this](Fiber* me){
        delete me;
    };

    running_->context.SwitchTo(scheduler_context_);
}

Scheduler *Scheduler::Current()
{
    return current_scheduler;
}

void Scheduler::RunLoop()
{
    while (!task_queue_.empty())
    {
        Fiber* next = task_queue_.front();
        task_queue_.pop_front();
        
        running_ = next;
        scheduler_context_.SwitchTo(next->context);
        running_ = nullptr;

        handler_(next);
    }
}

void RunScheduler(Function<void(void)> initial)
{
    Scheduler scheduler;

    scheduler.Run(initial);
}

void Spawn(Function<void(void)> routine)
{
    Scheduler::Current()->Spawn(routine);
}

void Yield()
{
    Scheduler::Current()->Yield();

}
