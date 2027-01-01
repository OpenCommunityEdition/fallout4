#pragma once
#include <math.h>

namespace Scaleform {
namespace Render {

template <class T>
class Point3 {
public:
    T x;
    T y;
    T z;

    Point3() { }
    Point3(T val) : x(val), y(val), z(val) { }
    Point3(T x2, T y2, T z2) : x(x2), y(y2), z(z2) { }
    Point3(const Point3<T> &pt) : x(pt.x), y(pt.y), z(pt.z) { }

    void SetPoint(T val) { x = y = z = val; }
    void SetPoint(T x2, T y2, T z2) { x = x2; y = y2; z = z2; }
    void SetPoint(const Point3<T> &pt) { x = pt.x; y = pt.y; z = pt.z; }
    void Clear() { x = y = z = 0; }

    Point3<T> &Offset(const Point3<T> &pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    Point3<T> &Offset(T val) { x += val; y += val; z += val; return *this; }
    Point3<T> &Offset(T ax, T ay, T az) { x += ax; y += ay; z += az; return *this; }
    Point3<T> &Mul(const Point3<T> &pt) { x *= pt.x; y *= pt.y; z *= pt.z; return *this; }
    Point3<T> &Mul(T val) { x *= val; y *= val; z *= val; return *this; }
    Point3<T> &Mul(T ax, T ay, T az) { x *= ax; y *= ay; z *= az; return *this; }
    Point3<T> &Div(const Point3<T> &pt) { x /= pt.x; y /= pt.y; z /= pt.z; return *this; }
    Point3<T> &Div(T val) { x /= val; y /= val; z /= val; return *this; }
    Point3<T> &Div(T dx, T dy, T dz) { x /= dx; y /= dy; z /= dz; return *this; }

    T DistanceSquared(T ax, T ay, T az) const { return (x - ax) * (x - ax) + (y - ay) * (y - ay) + (z - az) * (z - az); }
    T DistanceSquared(const Point3<T> &pt) const { return DistanceSquared(pt.x, pt.y, pt.z); }
    T DistanceSquared() const { return x * x + y * y + z * z; }
    T Distance(T ax, T ay, T az) const { return (T)sqrtf((float)DistanceSquared(ax, ay, az)); }
    T Distance(const Point3<T> &pt) const { return Distance(pt.x, pt.y, pt.z); }
    T Distance() const { return (T)sqrtf((float)DistanceSquared()); }

    T Magnitude() const { return (T)sqrtf((float)(x * x + y * y + z * z)); }
    void Normalize() {
        T mag = Magnitude();
        x /= mag;
        y /= mag;
        z /= mag;
    }

    T Dot(T ax, T ay, T az) const { return x * ax + y * ay + z * az; }
    T Dot(const Point3<T> &pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    // Makes this the cross product of two vectors.
    void Cross(const Point3<T> &a, const Point3<T> &b) {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    const Point3<T> &operator=(const Point3<T> &pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const Point3<T> &operator=(T val) { x = y = z = val; return *this; }

    const Point3<T> operator-() const { return Point3<T>(-x, -y, -z); }

    const Point3<T> &operator+=(const Point3<T> &pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    const Point3<T> &operator+=(T val) { x += val; y += val; z += val; return *this; }
    const Point3<T> &operator-=(const Point3<T> &pt) { return operator+=(-pt); }
    const Point3<T> &operator-=(T val) { return operator+=(-val); }
    const Point3<T> &operator*=(const Point3<T> &pt) { x *= pt.x; y *= pt.y; z *= pt.z; return *this; }
    const Point3<T> &operator*=(T val) { x *= val; y *= val; z *= val; return *this; }
    const Point3<T> &operator/=(const Point3<T> &pt) { x /= pt.x; y /= pt.y; z /= pt.z; return *this; }
    const Point3<T> &operator/=(T val) { x /= val; y /= val; z /= val; return *this; }

    bool operator==(const Point3<T> &pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    bool operator!=(const Point3<T> &pt) const { return x != pt.x || y != pt.y || z != pt.z; }

    const Point3<T> operator-(const Point3<T> &sz) const { return Point3<T>(x - sz.x, y - sz.y, z - sz.z); }
    const Point3<T> operator-(T sz) const { return Point3<T>(x - sz, y - sz, z - sz); }
    const Point3<T> operator+(const Point3<T> &sz) const { return Point3<T>(x + sz.x, y + sz.y, z + sz.z); }
    const Point3<T> operator+(T sz) const { return Point3<T>(x + sz, y + sz, z + sz); }
    const Point3<T> operator*(const Point3<T> &sz) const { return Point3<T>(x * sz.x, y * sz.y, z * sz.z); }
    const Point3<T> operator*(T sz) const { return Point3<T>(x * sz, y * sz, z * sz); }
    const Point3<T> operator/(const Point3<T> &sz) const { return Point3<T>(x / sz.x, y / sz.y, z / sz.z); }
    const Point3<T> operator/(T sz) const { return Point3<T>(x / sz, y / sz, z / sz); }
};

}  // namespace Render
}  // namespace Scaleform
