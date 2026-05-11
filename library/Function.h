#pragma once

#include <TypeTraits.h>
#include <memory>

template <typename T>
class Function;

template <typename R, typename... Args>
class Function<R(Args...)>
{
public:
    Function() = default;

    Function(const Function& other) = default;
    Function& operator= (const Function& other) = default;

    Function(Function&& other) = default;
    Function& operator= (Function&& other) = default;

    template <typename F, typename = EnableIfType<!is_same_v<DecayType<F>, Function<R(Args...)>>>>
    Function(F&& functor);

    R operator() (Args... args) const;
private:
    R (*call_ptr_)(void *payload, Args...) = nullptr;
    void (*delete_ptr_)(void *payload) = nullptr;

    std::shared_ptr<void> storage_;
};

template <typename R, typename... Args>
template <typename F, typename>
Function<R(Args...)>::Function(F&& functor)
{
    using DecayedF = DecayType<F>;

    call_ptr_ = [](void* payload, Args... args) {
        return (*(DecayedF*)(payload))(std::forward<Args>(args)...);
    };

    delete_ptr_ = [](void* payload) {
        delete (DecayedF*)(payload);
    };

    storage_ = std::shared_ptr<void>(new DecayedF(std::forward<F>(functor)), delete_ptr_);
}

template <typename R, typename... Args>
inline R Function<R(Args...)>::operator()(Args... args) const
{
    if (storage_)
        return call_ptr_(storage_.get(), std::forward<Args>(args)...);
    
    return R();
}
