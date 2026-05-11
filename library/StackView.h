#pragma once

#include <cstdlib>
#include <memory>

static constexpr const size_t DEFAULT_STACK_SIZE = 1024*1024;

template<typename T>
class StackView
{
public:
    StackView() = default;

    StackView(const StackView& other) = default;
    StackView& operator= (const StackView& other) = default;

    T& operator[] (size_t index) const;

    T& front() const;

    T& back() const;

    static StackView Allocate(size_t count = DEFAULT_STACK_SIZE);

private:
    StackView(T * data, size_t count);

    T* data_ = nullptr; 
    size_t size_ = 0;
};

template <typename T>
inline StackView<T>::StackView(T *data, size_t count)
    : data_(data), size_(count)
{
}

template <typename T>
inline T &StackView<T>::operator[](size_t index) const
{
    return data_[index];
}

template <typename T>
inline T &StackView<T>::front() const
{
    return data_[0];
}

template <typename T>
inline T &StackView<T>::back() const
{
    return data_[size_ - 1];
}

void* allocate_stack_mmap(size_t size);

template <typename T>
StackView<T> StackView<T>::Allocate(size_t count)
{
    void* new_stack = allocate_stack_mmap(count * sizeof(T));

    if (new_stack)
        return StackView((T*)new_stack, count);

    return StackView();
}
