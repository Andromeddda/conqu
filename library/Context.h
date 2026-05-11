#pragma once

#include "Function.h"
#include <cstdint>

#include "StackView.h"

using ContextStackView = StackView<uint8_t>;

class Context
{
public:
    template <typename F>
    void Setup(ContextStackView stack, F *fiber);

    void SwitchTo(Context& other);
private:
    void* rsp_;
};

extern "C" 
{
    void * SetupContextWithABIWrapper(void * stack, void * abi_wrapper, void * func);
}

template <typename F>
void Context::Setup(ContextStackView stack, F *fiber)
{
    void (*abi_wrapper)(void *, void *, void *, void *, void *, void *, void *) 
        = [](void *, void *, void *, void *, void *, void *, void * arg7) 
    {
        F *f = (F *)arg7;
        f->Run();
    };

    rsp_ = SetupContextWithABIWrapper((void *)&stack.back(), (void *)abi_wrapper, (void *)fiber);
}

