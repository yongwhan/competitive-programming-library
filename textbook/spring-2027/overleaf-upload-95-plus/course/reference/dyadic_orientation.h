#pragma once

#include <boost/multiprecision/cpp_int.hpp>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

namespace course_ref {

// Finite binary64 inputs. Use round-to-nearest, without fast-math or contraction.
inline std::optional<int> orientation_filter(double ax, double ay, double bx,
                                             double by, double cx, double cy) {
    for (double coordinate : {ax, ay, bx, by, cx, cy}) {
        double magnitude = std::abs(coordinate);
        if (magnitude != 0 && (magnitude < 0x1p-200 || magnitude > 0x1p200))
            return std::nullopt;
    }
    const double left = (bx - ax) * (cy - ay);
    const double right = (by - ay) * (cx - ax);
    const double det = left - right;
    const double error = 0x1p-50 * (std::abs(left) + std::abs(right));
    if (det > error) return 1;
    if (det < -error) return -1;
    return std::nullopt;
}

inline int dyadic_orientation(double ax, double ay, double bx, double by,
                              double cx, double cy) {
    using boost::multiprecision::cpp_int;
    static_assert(std::numeric_limits<double>::is_iec559 &&
                  std::numeric_limits<double>::digits == 53 &&
                  std::numeric_limits<double>::max_exponent == 1024);
    if (auto sign = orientation_filter(ax, ay, bx, by, cx, cy)) return *sign;

    // Return x in units of the smallest positive subnormal, 2^-1074.
    auto integer = [](double x) -> cpp_int {
        if (x == 0) return 0;
        int exponent;
        double fraction = std::frexp(x, &exponent);
        auto significand = static_cast<std::int64_t>(std::ldexp(fraction, 53));
        const int shift = exponent + 1021;
        if (shift < 0)
            return cpp_int(significand / (std::int64_t{1} << -shift));
        cpp_int result = significand;
        return result << shift;
    };
    cpp_int x = integer(ax), y = integer(ay);
    cpp_int det = (integer(bx) - x) * (integer(cy) - y)
                - (integer(by) - y) * (integer(cx) - x);
    return (det > 0) - (det < 0);
}

}  // namespace course_ref
