#pragma once

#include <iostream>

/*
    Compares two types taking volatile/const qualifiers and references into account
*/

template <typename T, typename U>
struct IsSame
{
    const bool value = false;  
};

template <typename T>
struct IsSame<T, T>
{
    const bool value = true;  
};

template <typename T, typename U>
constexpr const bool is_same_v = IsSame<T, U>{}.value;

/*
    Remove const and volatile from type and its dereference if it's a pointer 
*/

template <typename T>
struct RemoveQualifiers
{
    typedef T type;
};

template <typename T>
struct RemoveQualifiers<const T> : RemoveQualifiers<T>
{
};

template <typename T>
struct RemoveQualifiers<volatile T> : RemoveQualifiers<T>
{
};

template <typename T>
struct RemoveQualifiers<const volatile T> : RemoveQualifiers<T>
{
};

template <typename T>
struct RemoveQualifiers<const T*> : RemoveQualifiers<T*>
{
};

template <typename T>
struct RemoveQualifiers<volatile T*> : RemoveQualifiers<T*>
{
};

template <typename T>
struct RemoveQualifiers<const volatile T*> : RemoveQualifiers<T*>
{
};

template <typename T>
using RemoveQualifiersType = typename RemoveQualifiers<T>::type;


/*
    Remove & and &&
*/

template <typename T>
struct RemoveReference
{
    typedef T type;
};

template <typename T>
struct RemoveReference<T&> : RemoveReference<T>
{
};

template <typename T>
struct RemoveReference<const T&> : RemoveReference<T>
{
};

template <typename T>
struct RemoveReference<T&&> : RemoveReference<T>
{
};

/*
    treats T as if it is passed by copy
*/

template <typename T>
struct Decay
{
    typedef typename RemoveQualifiers<typename RemoveReference<T>::type>::type type;
};

template <typename T>
struct Decay<T*>
{
    typedef typename RemoveQualifiers<T>::type* type;
};

template <typename T>
struct Decay<T[]> : Decay<T*>
{
};

template <typename T, size_t N>
struct Decay<T[N]> : Decay<T*>
{
};

template <typename T, typename... Args>
struct Decay<T(Args...)>
{
    typedef T(*type)(Args...);
};

template <typename T, typename... Args>
struct Decay<T(Args..., ...)>
{
    typedef T(*type)(Args..., ...);
};

template <typename T>
using DecayType = typename Decay<T>::type;


/*
    typedef if true
*/

template <bool B, typename T = void>
struct EnableIf;

template <typename T>
struct EnableIf<false, T>;

template <typename T>
struct EnableIf<true, T>
{
    typedef T type;
};

template <bool B, typename T = void>
using EnableIfType = typename EnableIf<B, T>::type;
