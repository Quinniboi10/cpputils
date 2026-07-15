#pragma once

#include <cstddef>
#include <cstdint>

#ifdef _MSC_VER
    #include <__msvc_int128.hpp>
#endif

namespace cpputils {
    using u64 = std::uint64_t;
    using u32 = uint32_t;
    using u16 = uint16_t;
    using u8  = uint8_t;

    using i64 = int64_t;
    using i32 = int32_t;
    using i16 = int16_t;
    using i8  = int8_t;

    using usize = std::size_t;

#ifdef _MSC_VER
    using u128 = std::_Unsigned128;
#else
    using u128 = unsigned __int128;
#endif
}