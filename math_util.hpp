
#pragma once
#include <type_traits>
#include <cmath>

namespace libbase {
class MathUtil {
public:
    template <typename T>
    requires std::is_floating_point_v<T>
    static constexpr T lerp(T t, T v0, T v1) {
        return (static_cast<T>(1) - t) * v0 + t * v1;
    }

    template <typename T>
    requires std::is_floating_point_v<T>
    static constexpr void norm(T& x, T& y) {
        T len = std::sqrt(x * x + y * y);
        if (len > 0) {
            x /= len;
            y /= len;
        }
    }

    template <typename T>
    requires std::is_floating_point_v<T>
    static constexpr T len(T x, T y) {
        return std::sqrt(x * x + y * y);
    }
};
}
