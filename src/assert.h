#pragma once

#include <stacktrace>
#include <iostream>

#ifdef CPPUTILS_USE_CASSERT
    #include <cassert>
#endif

namespace cpputils {
#ifndef NDEBUG
    #ifdef CPPUTILS_USE_CASSERT
        #define traced_assert(x) assert(x)
        #define traced_assert_msg(x, msg) assert(x&& msg)
    #else
        #define traced_assert(x) \
            if (!(x)) { \
                std::cout << std::endl << std::endl << std::stacktrace::current() << std::endl << "Assertion failed: " << #x << ", file " << __FILE__ << ", line " << __LINE__ << std::endl; \
                std::terminate(); \
            }
        #define traced_assert_msg(x, msg) \
            if (!(x)) { \
                std::cout << std::endl << std::endl << std::stacktrace::current() << std::endl << "Assertion failed: " << #x << ", file " << __FILE__ << ", line " << __LINE__ << std::endl; \
                std::cout << msg << std::endl; \
                std::terminate(); \
            }
    #endif
#else
    #define traced_assert(x) ;
    #define traced_assert_msg(x, msg) ;
#endif
}