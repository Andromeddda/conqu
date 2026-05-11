#include <gtest/gtest.h>

#if defined(__has_feature) && __has_feature(thread_sanitizer)
    #define TSAN_ENABLED 1
#elif defined(__SANITIZE_THREAD__)
    #define TSAN_ENABLED 1
#endif

#if defined(__has_feature) && __has_feature(address_sanitizer)
    #define ASAN_ENABLED 1
#elif defined(__SANITIZE_ADDRES__)
    #define ASAN_ENABLED 1
#endif

extern "C" 
{
    void __ubsan_on_report() 
    {
        FAIL() << "UB Sanitizer found error!";
    }

    void __asan_on_report() 
    {
        FAIL() << "Address sanitizer found error!";
    }

    void __tsan_on_report() 
    {
        FAIL() << "ThreadSanitizer found error!";
    }
}
