#include <gtest/gtest.h>
#include "TypeTraits.h"

TEST(TypeTraits, IsSame)
{
    ASSERT_FALSE((IsSame<int *, int[]>{}.value));
    ASSERT_FALSE((IsSame<int[4][2], int (*)[2]>{}.value));
    ASSERT_FALSE((IsSame<int, float>{}.value));
    ASSERT_FALSE((IsSame<int, const int>{}.value));
    ASSERT_FALSE((IsSame<const int, int>{}.value));
    ASSERT_FALSE((IsSame<int, int &>{}.value));
    ASSERT_FALSE((IsSame<int, int &&>{}.value));
    ASSERT_FALSE((IsSame<int, const int &>{}.value));
    ASSERT_FALSE((IsSame<int, const volatile int>{}.value));

    ASSERT_TRUE((IsSame<int, int>{}.value));
}

TEST(TypeTraits, RemoveQualifiers)
{
    ASSERT_TRUE((IsSame<int, RemoveQualifiersType<const int>>{}.value));
    ASSERT_TRUE((IsSame<int, RemoveQualifiersType<volatile int>>{}.value));
    ASSERT_TRUE((IsSame<int, RemoveQualifiersType<const volatile int>>{}.value));

    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<const int *>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<volatile int *>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<const volatile int *>>{}.value));

    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<int * const>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<int * volatile>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<int * const volatile >>{}.value));

    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<const int * const>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<const int * volatile>>{}.value));
    ASSERT_TRUE((IsSame<int*, RemoveQualifiersType<const int * const volatile >>{}.value));

    ASSERT_TRUE((IsSame<int[], RemoveQualifiersType<const int []>>{}.value));
    ASSERT_TRUE((IsSame<int[], RemoveQualifiersType<volatile int []>>{}.value));
    ASSERT_TRUE((IsSame<int[], RemoveQualifiersType<const volatile int []>>{}.value));
}

TEST(TypeTraits, Decay)
{
    ASSERT_FALSE((IsSame<int, DecayType<float>>{}.value));

    // Pointers
    ASSERT_TRUE((IsSame<int *, DecayType<int[2]>>{}.value));
    ASSERT_TRUE((IsSame<int *, DecayType<int[]>>{}.value));
    ASSERT_TRUE((IsSame<int *, DecayType<int *const>>{}.value));
    ASSERT_TRUE((IsSame<int (*)[2], DecayType<int[4][2]>>{}.value));

    // Qualifiers
    ASSERT_TRUE((IsSame<int, DecayType<const int>>{}.value));
    ASSERT_TRUE((IsSame<int, DecayType<volatile int>>{}.value));
    ASSERT_TRUE((IsSame<int, DecayType<const volatile int>>{}.value));

    // References
    ASSERT_TRUE((IsSame<int, DecayType<int &>>{}.value));
    ASSERT_TRUE((IsSame<int, DecayType<int &&>>{}.value));
    ASSERT_TRUE((IsSame<int, DecayType<const int &>>{}.value));

    // Complex
    ASSERT_TRUE((IsSame<int *, DecayType<const int * const volatile >>{}.value));
    ASSERT_TRUE((IsSame<int, DecayType<const volatile int &>>{}.value));
    ASSERT_TRUE((IsSame<int *, DecayType<const volatile int[]>>{}.value));

    // Functions
    ASSERT_TRUE((IsSame< void(*)(int), DecayType<void(int)> >{}.value));
    ASSERT_TRUE((IsSame< void(*)(int, ...), DecayType<void(int, ...)> >{}.value));
}
