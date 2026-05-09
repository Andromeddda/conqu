#pragma once

template <typename T>
struct Decay
{
    typedef T type;
};

template <typename T>
struct Decay<T&>
{
    typedef T type;
};

template <typename T>
struct Decay<T&&>
{
    typedef T type;
};

template <typename T>
struct Decay<const T>
{
    typedef T type;
};

template <typename T>
struct Decay<const T&>
{
    typedef T type;
};

template <typename T>
struct Decay<T[]>
{
    typedef T *type;
};


