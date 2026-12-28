#pragma once
// 3D point primitives: dot, cross, scalar triple product.
// Template over the coordinate type (long long for exact work, double for
// hulls). C++17, header-only, no I/O.
#include <cmath>

namespace cplib {

template <class T>
struct P3 {
    T x = 0, y = 0, z = 0;
    P3() = default;
    P3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}
    P3 operator+(const P3& o) const { return P3(x + o.x, y + o.y, z + o.z); }
    P3 operator-(const P3& o) const { return P3(x - o.x, y - o.y, z - o.z); }
    P3 operator*(T k) const { return P3(x * k, y * k, z * k); }
    bool operator==(const P3& o) const { return x == o.x && y == o.y && z == o.z; }
};

template <class T>
inline T dot(const P3<T>& a, const P3<T>& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

template <class T>
inline P3<T> cross(const P3<T>& a, const P3<T>& b) {
    return P3<T>(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Scalar triple product a . (b x c) = signed volume of the parallelepiped.
template <class T>
inline T triple(const P3<T>& a, const P3<T>& b, const P3<T>& c) { return dot(a, cross(b, c)); }

template <class T>
inline T norm2(const P3<T>& a) { return dot(a, a); }

inline double norm(const P3<double>& a) { return std::sqrt(dot(a, a)); }

}  // namespace cplib
