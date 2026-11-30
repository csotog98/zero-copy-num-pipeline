#pragma once

#include <cstddef>
#include <cstdint>

namespace sim {
    using int32_t = std::int32_t; // Alias for std::int32_t
    using int64_t = std::int64_t; // Alias for std::int64_t
    using size_t = std::size_t; // Alias for std::size_t

    inline constexpr double epsilon = 1e-12;
}

